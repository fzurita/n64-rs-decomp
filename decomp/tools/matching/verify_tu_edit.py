#!/usr/bin/env python3
"""Verify a single edited matching TU in an isolated scratch directory.

Checks:
  1. Compiles with the TU's exact profile/section from decomp/config/tu_map.json
     into --scratch-dir (never touching decomp/build/matching/).
  2. Compares compiled .text and .rodata bytes (plus reloc target names)
     against the currently-verified reference .o in decomp/build/matching/
     and reports exact match or byte/word diff count.
  3. Runs asm_hygiene_check.py --strict on the single file.
  4. Reports decomp_audit.py pattern counts on the single file.
"""
import argparse
import json
import os
import pathlib
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parents[2]
DECOMP = REPO / "decomp"
BINUTILS = REPO / ".toolchain/binutils/usr/bin"
LD_LIB = str(REPO / ".toolchain/binutils/usr/lib/x86_64-linux-gnu")

INC_FLAGS = [
    "-I", "include",
    "-I", "include/ultralib",
    "-I", "include/ultralib/compiler/gcc",
    "-I", "include/ultralib/PR",
    "-I", "include/ultralib/PRinternal",
    "-I", "include/ultralib/internal",
    "-I", ".",
]


def env_with_binutils():
    e = os.environ.copy()
    e["LD_LIBRARY_PATH"] = LD_LIB + (":" + e["LD_LIBRARY_PATH"] if e.get("LD_LIBRARY_PATH") else "")
    return e


def extract_section(obj_path: pathlib.Path, sec: str, out_bin: pathlib.Path) -> bytes:
    if out_bin.exists():
        out_bin.unlink()
    r = subprocess.run(
        [str(BINUTILS / "mips-linux-gnu-objcopy"), "-O", "binary", "-j", sec, str(obj_path), str(out_bin)],
        env=env_with_binutils(), capture_output=True, text=True,
    )
    if r.returncode != 0 or not out_bin.exists():
        return b""
    return out_bin.read_bytes()


def reloc_dump(obj_path: pathlib.Path, sec: str) -> str:
    r = subprocess.run(
        [str(BINUTILS / "mips-linux-gnu-objdump"), "-r", "-j", sec, str(obj_path)],
        env=env_with_binutils(), capture_output=True, text=True,
    )
    lines = []
    for l in r.stdout.splitlines():
        l = l.strip()
        if not l or l.startswith("RELOCATION") or l.startswith("OFFSET") or "file format" in l:
            continue
        lines.append(l)
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", help="Path to C file (repo-relative or decomp-relative or absolute)")
    ap.add_argument("--scratch-dir", required=True, help="Isolated scratch directory for this worker")
    args = ap.parse_args()

    p = pathlib.Path(args.src)
    if not p.is_absolute():
        p = (REPO / p).resolve() if (REPO / p).exists() else (DECOMP / p).resolve()
    rel_src = str(p.relative_to(DECOMP))

    tu_map = json.loads((DECOMP / "config/tu_map.json").read_text())
    tu = next((t for t in tu_map["tus"] if t["src"] == rel_src), None)
    if tu is None:
        print(f"ERROR: {rel_src} not found in decomp/config/tu_map.json", file=sys.stderr)
        sys.exit(2)

    scratch = pathlib.Path(args.scratch_dir)
    if not scratch.is_absolute():
        scratch = (REPO / scratch).resolve()
    scratch.mkdir(parents=True, exist_ok=True)

    safe_name = tu["id"].replace("/", "__")
    out_o = scratch / f"{safe_name}.o"
    ref_o = DECOMP / "build/matching" / f"{tu['id']}.o"
    if not ref_o.exists():
        print(f"ERROR: reference object missing: {ref_o}", file=sys.stderr)
        sys.exit(2)

    # 1. Compile
    cmd = [
        sys.executable, "tools/sn64_cc_wrap.py",
        f"--profile={tu['profile']}",
        f"--section={tu['section']}",
        *INC_FLAGS,
        rel_src,
        "-o", str(out_o),
    ]
    r = subprocess.run(cmd, cwd=DECOMP, capture_output=True, text=True)
    if r.returncode != 0:
        print("COMPILE: FAIL")
        print(r.stdout)
        print(r.stderr)
        sys.exit(1)

    # 2. Byte-exact comparison of text & rodata + relocs vs verified ref .o
    sec = tu["section"]
    ref_text = extract_section(ref_o, sec, scratch / f"{safe_name}.ref.text")
    new_text = extract_section(out_o, sec, scratch / f"{safe_name}.new.text")

    ok = True
    if ref_text != new_text:
        ok = False
        n_words = min(len(ref_text), len(new_text)) // 4
        dw = sum(1 for i in range(n_words) if ref_text[i*4:i*4+4] != new_text[i*4:i*4+4])
        dw += abs(len(ref_text) - len(new_text)) // 4
        print(f"TEXT_DIFF: FAIL len_ref={len(ref_text)} len_new={len(new_text)} dw={dw}")
    else:
        ref_rel = reloc_dump(ref_o, sec)
        new_rel = reloc_dump(out_o, sec)
        if ref_rel != new_rel:
            ok = False
            print("RELOC_DIFF: FAIL (.text bytes match, relocations differ)")
        else:
            print(f"TEXT_MATCH: EXACT_MATCH (dw=0, {len(new_text)} B)")

    ro_sec = ".rodata"
    ref_ro = extract_section(ref_o, ro_sec, scratch / f"{safe_name}.ref.ro")
    new_ro = extract_section(out_o, ro_sec, scratch / f"{safe_name}.new.ro")
    if ref_ro != new_ro:
        ok = False
        print(f"RODATA_DIFF: FAIL len_ref={len(ref_ro)} len_new={len(new_ro)}")

    # 3. Hygiene check (single file)
    sys.path.insert(0, str(DECOMP / "tools"))
    import asm_hygiene_check as ahc
    violations = ahc.scan(str(p))
    if violations:
        ok = False
        print(f"HYGIENE: FAIL ({len(violations)} violations)")
        for v in violations[:10]:
            print(" ", v)
    else:
        print("HYGIENE: PASS")

    # 4. Audit counts
    sys.path.insert(0, str(DECOMP / "tools/matching_kit"))
    import re
    import naming_status as ns
    import decomp_audit as da
    txt = p.read_text(errors="ignore")
    counts = {k: len(rx.findall(txt)) for k, rx in da.PATTERNS.items()}
    tds = set(re.findall(r'\}\s*([A-Za-z_][A-Za-z0-9_]*)\s*;', txt))
    tds |= set(re.findall(r'typedef\s+struct\s+([A-Za-z_][A-Za-z0-9_]*)\s*\{', txt))
    n_unk_td = sum(1 for tn in tds if ns.UNK_TYPEDEF_RE.search(tn) or da.GENERIC_TYPEDEF_RE.fullmatch(tn))
    n_u_td = sum(1 for tn in tds if re.search(r'_u\d+$', tn))
    n_unk_fld = len(ns.UNK_FIELD_RE.findall(txt))
    toks = set(re.findall(r'\b[A-Za-z_][A-Za-z0-9_]*\b', txt))
    n_addr = sum(1 for t in toks if (da.ADDR_GLOBAL_RE.fullmatch(t) or da.ADDR_LEGACY_RE.fullmatch(t) or
        da.ADDR_HELPER_RE.fullmatch(t) or da.ADDR_LABEL_RE.fullmatch(t) or da.ADDR_TYPE_RE.fullmatch(t)))
    crows = da._case_rows(p, str(p), txt)
    n_raw_sw = sum(1 for r in crows if r.get("category") == "raw_int")
    # LP64 checks: raw pointer extern globals, raw pointer struct fields, raw *(T**) casts
    n_gptr = 0
    n_sptr = 0
    n_pp = 0
    deref_pp_re = re.compile(r'\*\s*\(\s*[A-Za-z_][A-Za-z0-9_\s]*\*\s*\*\s*\)|\(\s*[A-Za-z_][A-Za-z0-9_\s]*\*\s*\*\s*\)')
    var_ext_re = re.compile(r'^extern\s+(?!__inline__)(.+?)\b([A-Za-z_][A-Za-z0-9_]*)\s*(\[[^\]]*\])?\s*;\s*$')
    in_st = 0
    for line in txt.splitlines():
        s = line.strip()
        code = re.sub(r'//.*', '', re.sub(r'/\*.*?\*/', '', line))
        if re.match(r'^(?:typedef\s+)?(?:struct|union)\b', s) and '{' in code:
            in_st += code.count('{') - code.count('}')
            continue
        if in_st > 0:
            if '*' in code and 'F5_PTR_CELL' not in code and 'F5_FPTR_CELL' not in code:
                if re.search(r'[A-Za-z0-9_]\s*\*\s*[A-Za-z_]', code) or '(*' in code:
                    n_sptr += 1
            in_st = max(0, in_st + code.count('{') - code.count('}'))
            continue
        if s.startswith("extern ") and '(' not in s and s.endswith(';'):
            m = var_ext_re.match(s)
            if m and '*' in m.group(1) and 'F5_PTR_CELL' not in m.group(1) and 'F5_FPTR_CELL' not in m.group(1):
                n_gptr += 1
        elif not s.startswith(("extern ", "typedef ")) and not (not line.startswith((' ', '\t')) and '(' in s and '{' in s):
            if deref_pp_re.search(line):
                n_pp += 1
    print(f"AUDIT: ptr={counts['untyped_ptr_index']} tbaa={counts['tbaa_field_cast']} pad={counts['pad_field_access']} goto={counts['goto_block_n']} unk_td={n_unk_td} _uN={n_u_td} addr_id={n_addr} unk_fld={n_unk_fld} raw_sw={n_raw_sw} mid_ext={counts['midfile_externs']} | LP64: gptr={n_gptr} sptr={n_sptr} pp={n_pp}")

    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
