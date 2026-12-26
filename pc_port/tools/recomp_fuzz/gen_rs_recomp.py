#!/usr/bin/env python3
"""Generate rs_flat.bin, rs_symbols.toml, rs_recomp.toml, recomp_runtime.c, and librecomp_rs.a
from decomp/build/rs_game.elf using N64Recomp (MIPS-to-C codegen only, no N64ModernRuntime/RT64).

Every Pure-C function in main + ovl0 (gameplay) is recompiled as `recomp_<name>(rdram, ctx)`
so our standalone differential fuzzer can execute both MIPS-faithful N64Recomp C (BE RDRAM)
and native libmatched_game.a C (LE guest RAM) side-by-side at >50,000 calls/sec.
"""
import argparse
import concurrent.futures
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.abspath(os.path.join(SCRIPT_DIR, "..", "..", ".."))

BASE_VMA = 0x80000000

MAIN_AND_OVL0_SECTIONS = [
    ("main_boot",    ".main.boot"),
    ("main_rodata1", ".main.rodata1"),
    ("main_text1",   ".main.text1"),
    ("main_rsp_gfx", ".main.rsp_gfx_ucode"),
    ("main_textlib", ".main.text_lib"),
    ("main_data1",   ".main.data1"),
    ("main_text2",   ".main.text2"),
    ("main_rsp_asp", ".main.rsp_asp_ucode"),
    ("main_text3",   ".main.text3"),
    ("main_data2",   ".main.data2"),
    ("ovl0_rodata",  ".ovl0.rodata"),
    ("ovl0_text",    ".ovl0.text"),
    ("ovl0_data",    ".ovl0.data"),
]

CODE_SECTIONS = {"main_text1", "main_textlib", "main_text2", "main_text3", "ovl0_text"}


def find_tool(cli_val, env_var, candidates):
    if cli_val:
        return cli_val
    ev = os.environ.get(env_var)
    if ev and os.path.exists(ev):
        return ev
    for c in candidates:
        if os.path.exists(c):
            return c
        w = shutil.which(c)
        if w:
            return w
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--elf", default=os.path.join(REPO_ROOT, "decomp", "build", "rs_game.elf"))
    ap.add_argument("--tu-map", default=os.path.join(REPO_ROOT, "decomp", "config", "tu_map.json"))
    ap.add_argument("--out-dir", default=os.path.join(REPO_ROOT, "pc_port", "build_recomp_fuzz"))
    ap.add_argument("--n64recomp", default=None)
    ap.add_argument("--readelf", default=None)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--skip-compile", action="store_true")
    args = ap.parse_args()

    n64recomp = find_tool(args.n64recomp, "N64RECOMP", [
        "N64Recomp",
        os.path.expanduser("~/.ijim_runs/bfn_oracle/n64recomp_build/N64Recomp"),
    ])
    if not n64recomp:
        sys.exit("ERROR: N64Recomp binary not found; pass --n64recomp or set N64RECOMP")

    readelf = find_tool(args.readelf, "READELF", [
        "readelf",
        "mips-linux-gnu-readelf",
        os.path.join(REPO_ROOT, ".toolchain/binutils/usr/bin/mips-linux-gnu-readelf"),
    ])
    if not readelf:
        sys.exit("ERROR: readelf not found; pass --readelf")

    out_dir = os.path.abspath(args.out_dir)
    funcs_dir = os.path.join(out_dir, "funcs")
    obj_dir = os.path.join(out_dir, "objs")
    os.makedirs(funcs_dir, exist_ok=True)
    os.makedirs(obj_dir, exist_ok=True)

    shutil.copy2(os.path.join(SCRIPT_DIR, "recomp_rs.h"), os.path.join(out_dir, "recomp_rs.h"))

    # Parse pure-C TU ranges from tu_map.json (main + ovl0 only)
    tu_map = json.loads(open(args.tu_map).read())
    c_ranges = []
    for tu in tu_map["tus"]:
        sec = tu.get("section", "")
        if sec.startswith(".ovl1") or sec.startswith(".ovl2"):
            continue
        vma = int(tu["text_vma"], 16)
        sz = int(tu["text_size"])
        c_ranges.append((vma, vma + sz, tu["id"]))

    def is_pure_c(vma):
        for s, e, _ in c_ranges:
            if s <= vma < e:
                return True
        return False

    with open(args.elf, "rb") as f:
        elf_bytes = f.read()

    sec_out = subprocess.check_output([readelf, "-S", "-W", args.elf], text=True)
    sections = {}
    for line in sec_out.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)", line)
        if m:
            sections[m.group(2)] = (
                int(m.group(1)),
                int(m.group(4), 16),
                int(m.group(5), 16),
                int(m.group(6), 16),
            )

    sec_specs = []
    for label, sname in MAIN_AND_OVL0_SECTIONS:
        if sname not in sections:
            sys.exit(f"ERROR: missing section {sname} in {args.elf}")
        idx, vram, elf_off, size = sections[sname]
        rom_off = vram - BASE_VMA
        sec_specs.append((label, sname, idx, vram, elf_off, size, rom_off))

    flat_size = max(ro + sz for _, _, _, _, _, sz, ro in sec_specs)
    flat_size = (flat_size + 0xFFFF) & ~0xFFFF
    flat = bytearray(flat_size)
    for label, sname, idx, vram, elf_off, size, rom_off in sec_specs:
        flat[rom_off : rom_off + size] = elf_bytes[elf_off : elf_off + size]

    flat_path = os.path.join(out_dir, "rs_flat.bin")
    with open(flat_path, "wb") as f:
        f.write(flat)

    # Map ELF section index -> label (avoid ovl1/ovl2 symbols colliding with ovl0 VRAM!)
    idx_to_sec = {idx: (label, vram, vram + size) for label, _, idx, vram, _, size, _ in sec_specs}

    def find_code_sec_for_vram(v):
        for label, _, _, vram, _, size, _ in sec_specs:
            if label in CODE_SECTIONS and vram <= v < vram + size:
                return label, vram, vram + size
        return None

    sym_out = subprocess.check_output([readelf, "-s", "-W", args.elf], text=True)
    funcs_by_sec = {label: {} for label, *_ in sec_specs}
    notype_by_vram = {}

    for line in sym_out.splitlines():
        m = re.match(r"\s*\d+:\s+([0-9a-f]+)\s+(\d+|0x[0-9a-f]+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)", line)
        if not m:
            continue
        val = int(m.group(1), 16)
        sz = int(m.group(2), 0)
        typ = m.group(3)
        bind = m.group(4)
        ndx_s = m.group(6)
        name = m.group(7)
        if not ndx_s.isdigit():
            if ndx_s == "ABS" and typ == "NOTYPE" and not name.startswith("$"):
                si = find_code_sec_for_vram(val)
                if si and (val & 3) == 0:
                    if val not in notype_by_vram or bind == "GLOBAL":
                        notype_by_vram[val] = name
            continue
        ndx = int(ndx_s)
        if ndx not in idx_to_sec:
            continue
        label, vstart, vend = idx_to_sec[ndx]
        if label not in CODE_SECTIONS or (val & 3) != 0:
            continue
        if typ == "FUNC" and sz > 0 and (sz & 3) == 0 and val + sz <= vend:
            prev = funcs_by_sec[label].get(val)
            if prev is not None:
                pbind, pname, psz = prev
                if pbind == "GLOBAL" and bind != "GLOBAL":
                    continue
                if pbind == bind and not pname.startswith("func_") and name.startswith("func_"):
                    continue
            funcs_by_sec[label][val] = (bind, name, sz)
        elif typ == "NOTYPE" and not name.startswith("$"):
            if val not in notype_by_vram or bind == "GLOBAL":
                notype_by_vram[val] = name

    # Scan all MIPS JAL targets in main + ovl0 code sections so every callee exists
    jal_targets = set()
    for label, _, _, vram, _, size, rom_off in sec_specs:
        if label not in CODE_SECTIONS:
            continue
        for off in range(0, size, 4):
            w = struct.unpack_from(">I", flat, rom_off + off)[0]
            if ((w >> 26) & 0x3F) == 3:  # JAL
                pc = vram + off
                tgt = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                jal_targets.add(tgt)

    # Include hand-written MIPS ASM math functions so N64Recomp compiles the actual retail MIPS!
    asm_math_funcs = [
        (0x800139E8, "hal_SplineEval",        0x22C),
        (0x80013C14, "hal_MtxMul",            0x224),
        (0x80013E38, "hal_MtxTransformPoint", 0x0BC),
        (0x80013EF4, "hal_MtxRotateVector",   0x0A4),
        (0x80013F98, "hal_VecCross",          0x04C),
    ]
    for avram, aname, asz in asm_math_funcs:
        si = find_code_sec_for_vram(avram)
        if si:
            funcs_by_sec[si[0]][avram] = ("ASM_RECOMP", aname, asz)

    added_stubs = 0
    for tgt in sorted(jal_targets):
        si = find_code_sec_for_vram(tgt)
        if not si:
            continue
        label, _, _ = si
        if tgt not in funcs_by_sec[label]:
            sname = notype_by_vram.get(tgt, f"asm_{tgt:08x}")
            funcs_by_sec[label][tgt] = ("STUB", sname, 4)
            added_stubs += 1
    print(f"[gen_rs_recomp] Added {added_stubs} JAL-targeted ASM/NOTYPE stubs")

    # Exclude libultra OS/HW functions & boot stubs from recompilation (keep Pure-C game/engine/math/ovl0)
    used_names = set()
    ignored_names = []
    func_vma_map = {}
    toml_lines = []
    total_funcs = 0
    c_funcs = 0

    for label, sname, _, vram, _, size, rom_off in sec_specs:
        toml_lines.append("[[section]]")
        toml_lines.append(f'name = "{label}"')
        toml_lines.append(f"rom = 0x{rom_off:08X}")
        toml_lines.append(f"vram = 0x{vram:08X}")
        toml_lines.append(f"size = 0x{size:08X}")
        toml_lines.append("functions = [")
        items = sorted(funcs_by_sec[label].items())
        for i, (fvram, (bind, name, sz)) in enumerate(items):
            if i + 1 < len(items):
                next_vram = items[i + 1][0]
                if fvram + sz > next_vram:
                    sz = next_vram - fvram
            if sz <= 0 or (sz & 3) != 0:
                continue
            cname = "recomp_" + re.sub(r"[^A-Za-z0-9_]", "_", name)
            if cname in used_names:
                cname = f"{cname}_{fvram:08X}"
            used_names.add(cname)
            toml_lines.append(f'    {{ name = "{cname}", vram = 0x{fvram:08X}, size = 0x{sz:X} }},')
            # Recompile Pure-C game code + hand-written MIPS ASM math functions
            # (skip .main.text_lib OS/libultra except pure math helpers, plus 2 jump-table tail-jump funcs)
            is_c = (bind == "ASM_RECOMP") or ((bind != "STUB") and is_pure_c(fvram))
            if label == "main_textlib" and name.startswith(("os", "__os", "gu", "al", "sp", "vi", "pi", "si", "ai")):
                is_c = False
            if name in ("craft_rumble_effects_init", "ProbeDroid_Handler"):
                is_c = False
            func_vma_map[cname] = (fvram, sz, name, is_c)
            total_funcs += 1
            if is_c:
                c_funcs += 1
            else:
                ignored_names.append(cname)
        toml_lines.append("]")
        toml_lines.append("")

    syms_path = os.path.join(out_dir, "rs_symbols.toml")
    with open(syms_path, "w") as f:
        f.write("\n".join(toml_lines))
    print(f"[gen_rs_recomp] Wrote {syms_path}: {total_funcs} total ({c_funcs} Pure-C, {len(ignored_names)} ignored)")

    # Clean stale funcs_*.c before regenerating
    for stale in glob.glob(os.path.join(funcs_dir, "*.c")) + glob.glob(os.path.join(funcs_dir, "*.h")):
        os.remove(stale)

    extra_ignored = []
    for attempt in range(250):
        all_ignored = ignored_names + extra_ignored
        cfg_path = os.path.join(out_dir, "rs_recomp.toml")
        ign_toml = ",\n    ".join(f'"{n}"' for n in all_ignored)
        with open(cfg_path, "w") as f:
            f.write(f"""[input]
symbols_file_path = "rs_symbols.toml"
rom_file_path = "rs_flat.bin"
output_func_path = "funcs"
single_file_output = false
functions_per_output_file = 50
recomp_include = '#include "recomp_rs.h"'

[patches]
ignored = [
    {ign_toml}
]
""")
        res = subprocess.run([n64recomp, cfg_path], cwd=out_dir, capture_output=True, text=True)
        if res.returncode == 0:
            print(f"[gen_rs_recomp] N64Recomp SUCCEEDED: {c_funcs - len(extra_ignored)} / {c_funcs} Pure-C functions recompiled! (extra_ignored={len(extra_ignored)})")
            break
        bads = re.findall(r"Error recompiling (\S+)", res.stderr)
        new_bads = [b for b in bads if b not in all_ignored]
        if new_bads:
            for b in new_bads:
                extra_ignored.append(b)
            if attempt < 10 or attempt % 15 == 0:
                print(f"  [attempt {attempt+1}] +{len(new_bads)} ignored (total extra={len(extra_ignored)}): {new_bads[0]}")
        else:
            print("N64Recomp FAILED:\n", res.stderr[-1500:])
            sys.exit(res.returncode)
    else:
        sys.exit(f"ERROR: hit extra_ignored cap ({len(extra_ignored)})")

    extra_set = set(extra_ignored)
    for cname in extra_set:
        if cname in func_vma_map:
            v, s, orig, _ = func_vma_map[cname]
            func_vma_map[cname] = (v, s, orig, False)

    with open(os.path.join(out_dir, "func_vma_map.json"), "w") as f:
        json.dump(
            {k: {"vram": f"0x{v[0]:08x}", "size": v[1], "orig": v[2], "is_c": v[3]}
             for k, v in func_vma_map.items()},
            f, indent=1,
        )

    # Emit recomp_stubs.h + recomp_runtime.c
    stub_hdr = ["#ifndef __RECOMP_STUBS_H__", "#define __RECOMP_STUBS_H__"]
    for cname, info in sorted(func_vma_map.items()):
        if not info[3]:
            stub_hdr.append(f"void {cname}(uint8_t* rdram, recomp_context* ctx);")
    stub_hdr.append("#endif")
    with open(os.path.join(out_dir, "recomp_stubs.h"), "w") as f:
        f.write("\n".join(stub_hdr) + "\n")

    # Map well-known libultra/ASM helper names to exact BE-RDRAM implementations
    rt_lines = [
        '#include "recomp_rs.h"',
        '#include "funcs/funcs.h"',
        '',
        'uint32_t g_rs_recomp_unmapped_hits = 0;',
        'uint32_t g_rs_recomp_last_unmapped_va = 0;',
        'int32_t* section_addresses = NULL;',
        '',
        'void cop0_status_write(recomp_context* ctx, gpr value) { ctx->status_reg = (uint32_t)value; }',
        'gpr cop0_status_read(recomp_context* ctx) { return ctx->status_reg; }',
        'void switch_error(const char* func, uint32_t vram, uint32_t jtbl) {',
        '    fprintf(stderr, "[rs_recomp] switch_error in %s vram=0x%08x jtbl=0x%08x\\n", func, vram, jtbl);',
        '    abort();',
        '}',
        'void do_break(uint32_t vram) { fprintf(stderr, "[rs_recomp] break at 0x%08x\\n", vram); abort(); }',
        'void recomp_syscall_handler(uint8_t* rdram, recomp_context* ctx, int32_t vram) { (void)rdram; (void)ctx; fprintf(stderr, "[rs_recomp] syscall at 0x%08x\\n", (uint32_t)vram); }',
        'void pause_self(uint8_t* rdram) { (void)rdram; }',
        '',
        'static void be_memcpy(uint8_t* rdram, uint32_t dst, uint32_t src, uint32_t n) {',
        '    for (uint32_t i = 0; i < n; i++) MEM_BU(i, (gpr)dst) = MEM_BU(i, (gpr)src);',
        '}',
        'static void be_bzero(uint8_t* rdram, uint32_t dst, uint32_t n) {',
        '    for (uint32_t i = 0; i < n; i++) MEM_BU(i, (gpr)dst) = 0;',
        '}',
        'static float be_rd_f32(uint8_t* rdram, uint32_t va) { uint32_t w = (uint32_t)MEM_W(0, (gpr)va); float f; memcpy(&f, &w, 4); return f; }',
        'static void  be_wr_f32(uint8_t* rdram, uint32_t va, float f) { uint32_t w; memcpy(&w, &f, 4); MEM_W(0, (gpr)va) = (int32_t)w; }',
        '',
    ]

    # Implement known ignored ASM/libultra stubs dynamically if present in func_vma_map
    stub_impls = {
        "bcopy": "be_memcpy(rdram, (uint32_t)ctx->r5, (uint32_t)ctx->r4, (uint32_t)ctx->r6);",
        "_bcopy": "be_memcpy(rdram, (uint32_t)ctx->r5, (uint32_t)ctx->r4, (uint32_t)ctx->r6);",
        "bzero": "be_bzero(rdram, (uint32_t)ctx->r4, (uint32_t)ctx->r5);",
        "_bzero": "be_bzero(rdram, (uint32_t)ctx->r4, (uint32_t)ctx->r5);",
        "c_memcpy": "be_memcpy(rdram, (uint32_t)ctx->r4, (uint32_t)ctx->r5, (uint32_t)ctx->r6); ctx->r2 = ctx->r4;",
        "memcpy": "be_memcpy(rdram, (uint32_t)ctx->r4, (uint32_t)ctx->r5, (uint32_t)ctx->r6); ctx->r2 = ctx->r4;",
        "memset": "uint32_t d=(uint32_t)ctx->r4,n=(uint32_t)ctx->r6; uint8_t b=(uint8_t)ctx->r5; for(uint32_t i=0;i<n;i++) MEM_BU(i,(gpr)d)=b; ctx->r2=ctx->r4;",
        "sinf": "ctx->f0.fl = sinf(ctx->f12.fl);",
        "cosf": "ctx->f0.fl = cosf(ctx->f12.fl);",
        "sqrtf": "ctx->f0.fl = sqrtf(ctx->f12.fl);",
        "atan2f": "ctx->f0.fl = atan2f(ctx->f12.fl, ctx->f14.fl);",
        "asinf": "ctx->f0.fl = asinf(ctx->f12.fl);",
        "acosf": "ctx->f0.fl = acosf(ctx->f12.fl);",
        "__osDisableInt": "ctx->r2 = 0;",
        "__osRestoreInt": "(void)rdram; (void)ctx;",
        "osGetCount": "ctx->r2 = 0;",
        "osWritebackDCache": "(void)rdram; (void)ctx;",
        "osWritebackDCacheAll": "(void)rdram; (void)ctx;",
        "osInvalDCache": "(void)rdram; (void)ctx;",
        "osInvalICache": "(void)rdram; (void)ctx;",
    }

    for cname, (fvram, sz, orig, is_c) in sorted(func_vma_map.items()):
        if not is_c:
            body = stub_impls.get(orig, "(void)rdram; (void)ctx;")
            rt_lines.append(f"void {cname}(uint8_t* rdram, recomp_context* ctx) {{ {body} }}")

    entries = sorted((info[0], cname) for cname, info in func_vma_map.items())
    rt_lines.append("")
    rt_lines.append("typedef struct { uint32_t vram; recomp_func_t* fn; } RecompDispatchEnt;")
    rt_lines.append("static const RecompDispatchEnt g_rs_recomp_dispatch[] = {")
    for vram, cname in entries:
        rt_lines.append(f"    {{ 0x{vram:08X}u, {cname} }},")
    rt_lines.append("};")
    rt_lines.append("""
recomp_func_t* get_function(int32_t vram_s) {
    uint32_t vram = (uint32_t)vram_s;
    size_t lo = 0, hi = sizeof(g_rs_recomp_dispatch) / sizeof(g_rs_recomp_dispatch[0]);
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (g_rs_recomp_dispatch[mid].vram < vram) lo = mid + 1;
        else hi = mid;
    }
    if (lo < sizeof(g_rs_recomp_dispatch) / sizeof(g_rs_recomp_dispatch[0]) &&
        g_rs_recomp_dispatch[lo].vram == vram) {
        return g_rs_recomp_dispatch[lo].fn;
    }
    fprintf(stderr, "[rs_recomp] get_function MISS for vram=0x%08x\\n", vram);
    return NULL;
}
""")
    rt_path = os.path.join(out_dir, "recomp_runtime.c")
    with open(rt_path, "w") as f:
        f.write("\n".join(rt_lines))
    print(f"[gen_rs_recomp] Wrote {rt_path} ({len(entries)} dispatch entries)")

    if args.skip_compile:
        return

    c_files = sorted(glob.glob(os.path.join(funcs_dir, "funcs_*.c"))) + [rt_path]
    jobs = max(1, min(3, args.jobs))
    print(f"[gen_rs_recomp] Compiling {len(c_files)} C files with JOBS={jobs}...")

    def compile_one(src):
        base = os.path.basename(src).replace(".c", ".o")
        obj = os.path.join(obj_dir, base)
        cmd = ["gcc", "-O2", "-w", "-I", out_dir, "-I", funcs_dir, "-c", src, "-o", obj]
        res = subprocess.run(cmd, capture_output=True, text=True)
        if res.returncode != 0:
            return (src, res.returncode, res.stderr[:1000])
        return (obj, 0, "")

    objs = []
    errors = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        for res in ex.map(compile_one, c_files):
            if res[1] != 0:
                errors.append(res)
            else:
                objs.append(res[0])

    if errors:
        print(f"FAILED {len(errors)} files:")
        for src, rc, err in errors[:5]:
            print("  ", src, "->", err)
        sys.exit(1)

    lib_path = os.path.join(out_dir, "librecomp_rs.a")
    if os.path.exists(lib_path):
        os.remove(lib_path)
    subprocess.check_call(["ar", "rcs", lib_path] + objs)
    print(f"[gen_rs_recomp] SUCCESS: built {lib_path} ({os.path.getsize(lib_path) // 1024} KiB, {len(objs)} objs)")


if __name__ == "__main__":
    main()
