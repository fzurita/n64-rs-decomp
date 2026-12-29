#!/usr/bin/env python3
"""rs_micro_permuter.py — Guided C Source Micro-Permuter + decomp-permuter driver for RS64.

Ported from BFN's `bfn_micro_permuter.py` and adapted to RS64's 7 code segments,
`gcc281_o2_nofix4300_asn64` (plus `kmc_o2_r4k_g32_asn64`), and disk-backed scratch dirs.

Modes:
  1. Batch mode (reads `<out_dir>/near_misses.json` from `rs_m2c_batch.py --harvest`):
       .venv/bin/python3 decomp/tools/rs_micro_permuter.py \\
         --out-dir decomp/build/m2c2_ovl0 --group ovl0 --max-dw 12 --decomp-permuter -j 3
  2. Single-function mode (for subagents / HARD-function cracking):
       .venv/bin/python3 decomp/tools/rs_micro_permuter.py \\
         --single <cand.c> --vma 0x800XXXXX --size <BYTES> --sec .ovl0.text \\
         --group ovl0 --name ovl0_func_800xxxxx --asm <func.s> \\
         --profile gcc281_o2_nofix4300_asn64 --decomp-permuter --perm-timeout 45
"""
import argparse
import concurrent.futures
import json
import os
import re
import stat
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
RS_DECOMP = os.path.dirname(HERE)
if HERE not in sys.path:
    sys.path.insert(0, HERE)

from rs_symdb import GROUPS, RS_ROM, seg_bounds, vma_to_foff
import port_from_ijim as p
import sn64_cc_wrap as wrap

os.environ.setdefault("IJIM_TOOLCHAIN_DIR", os.path.join(os.path.dirname(RS_DECOMP), ".toolchain"))

_EXT_FN_RE = re.compile(
    r"^([ \t]*extern\s+)(void\s*\*|void|s32|u32|int|uint|f32|f64|s16|u16|s8|u8|s64|u64)"
    r"(\s*\*?\s*)([A-Za-z_][A-Za-z0-9_]*)(\s*\([^;\n]*\)\s*;[ \t]*)$",
    flags=re.M,
)
_DECL_RE = re.compile(r"^\s*(?:[A-Za-z_][A-Za-z0-9_]*\s+)+\**\s*([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;$")


def _split_tu(code: str):
    lines = code.splitlines()
    fn_start = -1
    for i, ln in enumerate(lines):
        s = ln.strip()
        if not s or s.startswith(("typedef ", "extern ", "#", "/*", "//", "*")) or (s.endswith(";") and "{" not in s):
            continue
        fn_start = i
        break
    if fn_start == -1:
        return None
    hdr = "\n".join(lines[:fn_start]) + "\n"
    fn_txt = "\n".join(lines[fn_start:])
    bo = fn_txt.find("{")
    bc = fn_txt.rfind("}")
    if bo == -1 or bc <= bo:
        return None
    sig = fn_txt[: bo + 1]
    inner = fn_txt[bo + 1 : bc].splitlines()
    decls, stmts = [], []
    in_d = True
    for ln in inner:
        if not ln.strip():
            if not in_d:
                stmts.append(ln)
            continue
        if in_d and _DECL_RE.match(ln):
            decls.append(ln)
        else:
            in_d = False
            stmts.append(ln)
    return hdr, sig, decls, stmts


def _reasm(hdr: str, sig: str, decls: list, stmts: list) -> str:
    parts = list(decls)
    if decls:
        parts.append("")
    parts.extend(stmts)
    return hdr + sig + "\n" + "\n".join(parts) + "\n}\n"


def _rewrite_ext_ret(hdr: str, fnm: str, new_ret: str) -> str:
    ret_sp = new_ret if new_ret.endswith("*") else f"{new_ret} "
    return _EXT_FN_RE.sub(
        lambda m: f"{m.group(1)}{ret_sp}{m.group(4)}{m.group(5)}" if m.group(4) == fnm else m.group(0),
        hdr,
    )


def _generate_mutations(base_c: str) -> list:
    parsed = _split_tu(base_c)
    if not parsed:
        return []
    hdr, sig, decls, stmts = parsed
    stmt_txt = "\n".join(stmts)
    out = []
    seen = {base_c}

    def _add(tag: str, code: str):
        if code not in seen:
            seen.add(code)
            out.append((tag, code))

    # 1. Extern return type mutations (void <-> s32 / void* / f32)
    void_callees, int_callees = [], []
    for m in _EXT_FN_RE.finditer(hdr):
        bret = m.group(2).replace(" ", "")
        star = ("*" in m.group(2)) or ("*" in m.group(3))
        fnm = m.group(4)
        if not re.search(rf"\b{re.escape(fnm)}\s*\(", stmt_txt):
            continue
        if bret == "void" and not star and fnm not in void_callees:
            void_callees.append(fnm)
        elif not star and bret in ("s32", "u32", "int", "uint") and fnm not in int_callees:
            int_callees.append(fnm)

    for fnm in void_callees[:8]:
        _add(f"v2s32_{fnm}", _reasm(_rewrite_ext_ret(hdr, fnm, "s32"), sig, decls, stmts))
        _add(f"v2vptr_{fnm}", _reasm(_rewrite_ext_ret(hdr, fnm, "void *"), sig, decls, stmts))
    if len(void_callees) >= 2:
        hs = hdr
        for fnm in void_callees:
            hs = _rewrite_ext_ret(hs, fnm, "s32")
        _add("allv_s32", _reasm(hs, sig, decls, stmts))
    for fnm in int_callees[:6]:
        _add(f"s32_2_void_{fnm}", _reasm(_rewrite_ext_ret(hdr, fnm, "void"), sig, decls, stmts))
        _add(f"s32_2_vptr_{fnm}", _reasm(_rewrite_ext_ret(hdr, fnm, "void *"), sig, decls, stmts))

    # 2. Local declaration ordering (move-to-front + type-grouped)
    if 2 <= len(decls) <= 40:
        scalar_idxs = [i for i, d in enumerate(decls) if "[" not in d]
        for k, di in enumerate(scalar_idxs[:8]):
            if di >= 1:
                reord = [decls[di]] + decls[:di] + decls[di + 1 :]
                _add(f"dfront_{k}", _reasm(hdr, sig, reord, stmts))
        fp_d = [d for d in decls if "[" not in d and re.match(r"^\s*(?:f32|f64|float|double)\b", d)]
        ptr_d = [d for d in decls if "[" not in d and "*" in d and d not in fp_d]
        int_d = [d for d in decls if "[" not in d and d not in fp_d and d not in ptr_d]
        buf_d = [d for d in decls if "[" in d]
        for gtag, ord_d in (("grp_fp", fp_d + ptr_d + int_d + buf_d), ("grp_ptr", ptr_d + int_d + fp_d + buf_d), ("grp_int", int_d + fp_d + ptr_d + buf_d)):
            if ord_d != decls:
                _add(gtag, _reasm(hdr, sig, ord_d, stmts))

    # 3. Signedness / type width flips on locals
    for idx, d in enumerate(decls[:12]):
        for a, b in (("s32", "u32"), ("u32", "s32"), ("s16", "u16"), ("u16", "s16"), ("s8", "u8"), ("u8", "s8")):
            if re.match(rf"^\s*{a}\s+", d):
                nd = list(decls)
                nd[idx] = re.sub(rf"^(\s*){a}(\s+)", rf"\1{b}\2", d, count=1)
                _add(f"flip_{idx}_{b}", _reasm(hdr, sig, nd, stmts))
                break

    # 4. Function return type flip (void <-> s32) if no return expr
    if sig.lstrip().startswith("void ") and "return " not in stmt_txt:
        _add("fn_ret_s32", _reasm(hdr, re.sub(r"^(\s*)void\b", r"\1s32", sig, count=1), decls, stmts))
    elif sig.lstrip().startswith("s32 ") and "return " not in stmt_txt:
        _add("fn_ret_void", _reasm(hdr, re.sub(r"^(\s*)s32\b", r"\1void", sig, count=1), decls, stmts))

    # 5. Simple if/else <-> ternary conversion
    sl_ret = re.compile(r"^([ \t]*)if\s*\(([^;\n{}]+)\)\s*\{\s*return\s+([^;\n{}]+);\s*\}\s*else\s*\{\s*return\s+([^;\n{}]+);\s*\}\s*$")
    for si, ln in enumerate(stmts):
        mr = sl_ret.match(ln)
        if mr:
            ns = list(stmts)
            ns[si] = f"{mr.group(1)}return ({mr.group(2).strip()}) ? ({mr.group(3).strip()}) : ({mr.group(4).strip()});"
            _add(f"tern_{si}", _reasm(hdr, sig, decls, ns))
            break

    # 6. Split reassigned locals
    loc_decls = {}
    for d in decls:
        ms = re.match(r"^\s*(s32|u32|f32|f64|s16|u16|s8|u8)\s+([A-Za-z_]\w*)\s*;\s*$", d)
        if ms and not re.search(rf"&\s*{re.escape(ms.group(2))}\b", stmt_txt):
            loc_decls[ms.group(2)] = ms.group(1)
    if loc_decls and "goto " not in stmt_txt:
        top_assigns = {}
        depth = 0
        for si, ln in enumerate(stmts):
            if depth == 0:
                ma = re.match(r"^\s*([A-Za-z_]\w*)\s*=\s*([^=].*);$", ln)
                if ma and ma.group(1) in loc_decls:
                    top_assigns.setdefault(ma.group(1), []).append((si, ma.group(2)))
            depth += ln.count("{") - ln.count("}")
        scnt = 0
        for vnm, writes in top_assigns.items():
            if len(writes) < 2:
                continue
            si2, rhs2 = writes[1]
            if re.search(rf"(?<!\.)(?<!->)\b{re.escape(vnm)}\b", rhs2):
                continue
            new_nm = f"val_s{scnt}"
            scnt += 1
            nd = list(decls) + [f"    {loc_decls[vnm]} {new_nm};"]
            pat = re.compile(rf"(?<!\.)(?<!->)\b{re.escape(vnm)}\b")
            ns = list(stmts[:si2]) + [pat.sub(new_nm, s) for s in stmts[si2:]]
            _add(f"split_{vnm}", _reasm(hdr, sig, nd, ns))
            if scnt >= 4:
                break

    # 6b. Global variable declaration shape (`extern T sym;` <-> `extern T sym[];` and type flips)
    ext_var_re = re.compile(r"^([ \t]*extern\s+)(s32|u32|f32|f64|s16|u16|s8|u8|void\s*\*)\s+([A-Za-z_]\w*)\s*;\s*$", flags=re.M)
    for m_ev in list(ext_var_re.finditer(hdr))[:12]:
        vtype, vnm = m_ev.group(2), m_ev.group(3)
        if re.search(rf"&\s*{re.escape(vnm)}\b", stmt_txt):
            nh = hdr[:m_ev.start()] + f"{m_ev.group(1)}{vtype} {vnm}[];" + hdr[m_ev.end():]
            ns = [re.sub(rf"&\s*\b{re.escape(vnm)}\b", vnm, s) for s in stmts]
            _add(f"arr_{vnm}", _reasm(nh, sig, decls, ns))
            _add(f"arr_keepamp_{vnm}", _reasm(nh, sig, decls, stmts))
        for nt in ("u32", "s32", "u16", "s16", "u8", "s8", "void *"):
            if nt != vtype:
                nh3 = hdr[:m_ev.start()] + f"{m_ev.group(1)}{nt} {vnm};" + hdr[m_ev.end():]
                _add(f"gtype_{vnm}_{nt.replace(' *','p')}", _reasm(nh3, sig, decls, stmts))

    # 6c. Cast width flips on `(*(s32 *)...)`
    if "(*(s32 *)" in stmt_txt:
        for wt in ("u32", "u16", "s16", "u8", "s8"):
            ns_w = [s.replace("(*(s32 *)", f"(*({wt} *)") for s in stmts]
            _add(f"castw_{wt}", _reasm(hdr, sig, decls, ns_w))

    # 6d. Adjacent independent top-level assignment swap
    assign_ln = re.compile(r"^[ \t]*([A-Za-z_]\w*)\s*=\s*([^;{}\n]+);\s*$")
    for si in range(len(stmts) - 1):
        m1, m2 = assign_ln.match(stmts[si]), assign_ln.match(stmts[si + 1])
        if m1 and m2 and m1.group(1) != m2.group(1):
            lhs1, rhs1 = m1.group(1), m1.group(2)
            lhs2, rhs2 = m2.group(1), m2.group(2)
            if not re.search(rf"\b{re.escape(lhs1)}\b", rhs2) and not re.search(rf"\b{re.escape(lhs2)}\b", rhs1) and "(" not in rhs1 and "(" not in rhs2:
                ns = list(stmts)
                ns[si], ns[si + 1] = stmts[si + 1], stmts[si]
                _add(f"swap_{si}", _reasm(hdr, sig, decls, ns))

    # 6e. RS-2 integer-cast commutative addu swap on `(unsigned char *)(A) + (B)`
    pat_padd = re.compile(r"\(unsigned char \*\)\(([^()]+)\)\s*\+\s*(\([^;,\n]+\))")
    for k, m in enumerate(list(pat_padd.finditer(stmt_txt))[:4]):
        ns_txt = stmt_txt[:m.start()] + f"(void *)((u32){m.group(2)} + (u32)({m.group(1)}))" + stmt_txt[m.end():]
        _add(f"comm_u32_{k}", _reasm(hdr, sig, decls, ns_txt.splitlines()))

    return out


_P_ROM = None
_P_TMP = None


def _init_perm_worker():
    global _P_ROM, _P_TMP
    _P_ROM = open(RS_ROM, "rb").read()
    _P_TMP = os.path.join(RS_DECOMP, "build", "perm_tmp")
    os.makedirs(_P_TMP, exist_ok=True)


def _check_candidate(tu_c: str, vma: int, sz: int, group: str, sec_name: str, prof: str, tmpd: str, idx: int):
    f0 = vma_to_foff(vma, group)
    retail_bytes = _P_ROM[f0 : f0 + sz]
    cp = os.path.join(tmpd, f"p_{idx}.c")
    op = os.path.join(tmpd, f"p_{idx}.o")
    open(cp, "w").write(tu_c)
    ok, _ = wrap.compile_c_with_profile(
        cp, op, prof,
        include_dirs=(os.path.join(RS_DECOMP, "include"), RS_DECOMP),
        section_name=sec_name,
    )
    if not ok or not os.path.exists(op):
        return None
    tb, extras, rel_words = wrap.inspect_obj_text_fast(op, allowed_section=sec_name, need_relocs=True)
    if not tb or any(k not in (".rodata", ".rdata") for k in extras):
        return None
    if len(tb) <= len(retail_bytes) and retail_bytes[len(tb):] == b"\x00" * (len(retail_bytes) - len(tb)):
        cmp_retail = retail_bytes[: len(tb)]
    else:
        cmp_retail = retail_bytes
    dw = wrap.count_unreloc_diff_words(tb, cmp_retail, rel_words)
    len_diff = len(tb) - len(cmp_retail)
    ro_ok = True
    ro_vma = None
    ro_sz = 0
    if dw == 0 and len_diff == 0:
        shdrs, by_name, _, rels = p.parse_elf32_obj(op)
        ro_segs = GROUPS[group]["data_segs"] if group != "main" else ["main_rodata1", "main_data1", "main_data2"]
        for rn in (".rodata", ".rdata"):
            if rn in by_name and len(by_name[rn]["data"]) > 0:
                rb = by_name[rn]["data"]
                ro_sz = len(rb)
                rmasks = p.build_reloc_mask(len(rb), rels.get(rn, []))
                rhit = None
                for rs in ro_segs:
                    v0, v1, r0, _ = seg_bounds(rs)
                    hs = p.find_text_match(_P_ROM, r0, v1 - v0, rb, rmasks)
                    if hs:
                        rhit = v0 + hs[0]
                        break
                if rhit is None:
                    ro_ok = False
                else:
                    ro_vma = f"0x{rhit:08x}"
                break
    return (dw, abs(len_diff), ro_ok, ro_vma, ro_sz, len_diff)


def _run_decomp_permuter(best_c: str, fn_name: str, s_path: str, vma: int, sz: int, group: str, sec_name: str, prof: str, tmpd: str, perm_timeout: int):
    perm_py = os.environ.get(
        "DECOMP_PERMUTER_PY",
        os.path.join(os.path.dirname(RS_DECOMP), "tools", "permuter", "src", "permuter.py"),
    )
    m2c_py = os.environ.get("M2C_PYTHON", sys.executable)
    if not os.path.exists(m2c_py):
        m2c_py = sys.executable
    gas = os.path.join(os.path.dirname(RS_DECOMP), ".toolchain", "binutils", "usr", "bin", "mips-linux-gnu-as")
    libdir = os.path.join(os.path.dirname(RS_DECOMP), ".toolchain", "binutils", "usr", "lib", "x86_64-linux-gnu")
    if not (s_path and os.path.exists(s_path) and os.path.exists(perm_py)):
        return None

    pdir = os.path.join(tmpd, "perm")
    os.makedirs(pdir, exist_ok=True)
    open(os.path.join(pdir, "base.c"), "w").write(best_c)
    s_txt = (
        ".macro glabel label\n    .global \\label\n    \\label:\n.endm\n"
        f'.set noat\n.set noreorder\n.section {sec_name}, "ax", @progbits\n'
        + open(s_path).read()
    )
    open(os.path.join(pdir, "target.s"), "w").write(s_txt)
    bindir = os.path.join(os.path.dirname(RS_DECOMP), ".toolchain", "binutils", "usr", "bin")
    env = dict(os.environ, PATH=f"{bindir}:{os.environ.get('PATH', '')}", LD_LIBRARY_PATH=libdir)
    r_as = subprocess.run(
        [gas, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0", "-o", os.path.join(pdir, "target.o"), os.path.join(pdir, "target.s")],
        env=env, capture_output=True,
    )
    if r_as.returncode != 0:
        return None
    csh = os.path.join(pdir, "compile.sh")
    open(csh, "w").write(
        f'#!/usr/bin/env bash\nset -euo pipefail\n'
        f'exec "{sys.executable}" "{os.path.join(HERE, "sn64_cc_wrap.py")}" '
        f'--profile={prof} -I "{os.path.join(RS_DECOMP, "include")}" -I "{RS_DECOMP}" --section={sec_name} "$1" -o "$3"\n'
    )
    os.chmod(csh, os.stat(csh).st_mode | stat.S_IXUSR)
    open(os.path.join(pdir, "settings.toml"), "w").write(f'func_name = "{fn_name}"\ncompiler_type = "gcc"\n')
    try:
        subprocess.run(
            ["timeout", str(perm_timeout), m2c_py, perm_py, "-j", "1", "--stop-on-zero", pdir],
            env=env, capture_output=True, text=True,
        )
        for d_cand in sorted(os.listdir(pdir)):
            if d_cand.startswith("output-"):
                cand_c_p = os.path.join(pdir, d_cand, "source.c")
                if os.path.exists(cand_c_p):
                    cand_c = open(cand_c_p).read()
                    res = _check_candidate(cand_c, vma, sz, group, sec_name, prof, tmpd, 999)
                    if res and res[0] == 0 and res[1] == 0 and res[2]:
                        return (cand_c, res[3], res[4])
    except Exception:
        pass
    return None


def _permute_one(task):
    nm_item, group, asm_dir, use_decomp_permuter, perm_timeout, prof_override = task
    vma = int(nm_item["vma"], 16)
    sz = int(nm_item["size"])
    seg = nm_item["seg"]
    sec_name = nm_item["section"]
    prof = prof_override or nm_item.get("profile", "gcc281_o2_nofix4300_asn64")
    base_c = nm_item["standalone_c"]
    best_dw = nm_item["dw"]
    best_apen = abs(nm_item.get("len_diff", 0))
    best_c = base_c
    best_tag = nm_item.get("tag", "base")

    muts = _generate_mutations(base_c)
    with tempfile.TemporaryDirectory(dir=_P_TMP) as tmpd:
        # First check base under prof (in case prof_override already wins)
        r0 = _check_candidate(base_c, vma, sz, group, sec_name, prof, tmpd, 0)
        if r0 is not None:
            dw, apen, ro_ok, ro_vma, ro_sz, _ = r0
            if (dw, apen) < (best_dw, best_apen):
                best_dw, best_apen = dw, apen
            if dw == 0 and apen == 0 and ro_ok:
                return {"status": "match", "vma": nm_item["vma"], "name": nm_item["name"], "size": sz, "seg": seg, "section": sec_name, "profile": prof, "tag": "prof_base", "dw": 0, "ro_ok": True, "ro_vma": ro_vma, "ro_sz": ro_sz, "standalone_c": base_c}

        for idx, (mtag, mc) in enumerate(muts, 1):
            res = _check_candidate(mc, vma, sz, group, sec_name, prof, tmpd, idx)
            if res is None:
                continue
            dw, apen, ro_ok, ro_vma, ro_sz, _ = res
            if (dw, apen) < (best_dw, best_apen) or (dw == 0 and apen == 0 and ro_ok):
                best_dw, best_apen = dw, apen
                best_c = mc
                best_tag = f"micro:{mtag}"
                if dw == 0 and apen == 0 and ro_ok:
                    return {"status": "match", "vma": nm_item["vma"], "name": nm_item["name"], "size": sz, "seg": seg, "section": sec_name, "profile": prof, "tag": best_tag, "dw": 0, "ro_ok": True, "ro_vma": ro_vma, "ro_sz": ro_sz, "standalone_c": best_c}

        if use_decomp_permuter and best_dw <= 10 and sz >= 16:
            s_path = os.path.join(asm_dir, f"{nm_item['name']}.s") if asm_dir else ""
            dp = _run_decomp_permuter(best_c, nm_item["name"], s_path, vma, sz, group, sec_name, prof, tmpd, perm_timeout)
            if dp is not None:
                cand_c, ro_vma, ro_sz = dp
                return {"status": "match", "vma": nm_item["vma"], "name": nm_item["name"], "size": sz, "seg": seg, "section": sec_name, "profile": prof, "tag": "decomp-permuter", "dw": 0, "ro_ok": True, "ro_vma": ro_vma, "ro_sz": ro_sz, "standalone_c": cand_c}

    if best_dw < nm_item["dw"]:
        return {"status": "improved", "vma": nm_item["vma"], "name": nm_item["name"], "size": sz, "seg": seg, "section": sec_name, "profile": prof, "tag": best_tag, "dw": best_dw, "old_dw": nm_item["dw"], "standalone_c": best_c}
    return {"status": "unchanged", "vma": nm_item["vma"], "name": nm_item["name"], "size": sz, "dw": best_dw}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out-dir", default="")
    ap.add_argument("--group", default="ovl0", choices=("main", "ovl0", "ovl1", "ovl2"))
    ap.add_argument("--profile", default="", help="Optional profile override")
    ap.add_argument("--min-dw", type=int, default=1)
    ap.add_argument("--max-dw", type=int, default=12)
    ap.add_argument("--decomp-permuter", action="store_true")
    ap.add_argument("--perm-timeout", type=int, default=30)
    ap.add_argument("-j", "--workers", type=int, default=3)
    # Single-function CLI mode
    ap.add_argument("--single", default="", help="Path to a single candidate .c file")
    ap.add_argument("--vma", default="")
    ap.add_argument("--size", type=int, default=0)
    ap.add_argument("--sec", default=".ovl0.text")
    ap.add_argument("--name", default="")
    ap.add_argument("--asm", default="", help="Path to target function .s file for decomp-permuter")
    ap.add_argument("--out-c", default="", help="Where to save matched/improved .c in --single mode")
    args = ap.parse_args()

    _init_perm_worker()

    if args.single:
        base_c = open(args.single).read()
        item = {
            "vma": args.vma,
            "name": args.name or os.path.splitext(os.path.basename(args.single))[0],
            "size": args.size,
            "seg": args.group,
            "section": args.sec,
            "profile": args.profile or "gcc281_o2_nofix4300_asn64",
            "dw": 9999,
            "len_diff": 9999,
            "standalone_c": base_c,
        }
        asm_dir = os.path.dirname(args.asm) if args.asm else ""
        if args.asm:
            item["name"] = os.path.splitext(os.path.basename(args.asm))[0]
        res = _permute_one((item, args.group, asm_dir, args.decomp_permuter, args.perm_timeout, args.profile))
        print(f"[single] status={res['status']} dw={res['dw']} tag={res.get('tag', '-')}")
        if res["status"] in ("match", "improved") and args.out_c:
            open(args.out_c, "w").write(res["standalone_c"])
            print(f"  wrote -> {args.out_c}")
        sys.exit(0 if res["status"] == "match" else 1)

    nears_p = os.path.join(args.out_dir, "near_misses.json")
    nears = [n for n in json.load(open(nears_p)) if args.min_dw <= n["dw"] <= args.max_dw]
    asm_dir = os.path.join(args.out_dir, "m2c_asm")
    matches_dir = os.path.join(args.out_dir, "perm_matched")
    os.makedirs(matches_dir, exist_ok=True)

    tasks = [(n, args.group, asm_dir, args.decomp_permuter, args.perm_timeout, args.profile) for n in nears]
    cracked, improved = [], []
    with concurrent.futures.ProcessPoolExecutor(
        max_workers=min(args.workers, 3),
        initializer=_init_perm_worker,
    ) as ex:
        for i, res in enumerate(ex.map(_permute_one, tasks, chunksize=4), 1):
            if res["status"] == "match":
                cracked.append(res)
                open(os.path.join(matches_dir, f"{res['vma']}_{res['name']}.c"), "w").write(res["standalone_c"])
            elif res["status"] == "improved":
                improved.append(res)
            if i % 25 == 0 or i == len(tasks):
                print(f"[perm:{args.group}] {i}/{len(tasks)}  cracked={len(cracked)} ({sum(x['size'] for x in cracked):,} B)  improved={len(improved)}", flush=True)

    json.dump(cracked, open(os.path.join(args.out_dir, "permuter_matches.json"), "w"), indent=1)
    json.dump(improved, open(os.path.join(args.out_dir, "permuter_improved.json"), "w"), indent=1)
    print(f"\n=== PERMUTER SUMMARY ({args.group}) ===\n  Targets (dw<={args.max_dw}): {len(tasks)}\n  Cracked dw=0: {len(cracked)} fns ({sum(x['size'] for x in cracked):,} B)\n  Improved    : {len(improved)} fns")


if __name__ == "__main__":
    main()
