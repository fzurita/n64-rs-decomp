#!/usr/bin/env python3
"""gen_data_symbols.py — emit host function aliases and guest mirror data binds for RS64.

Reads:
  1. decomp/linker/symbol_addrs.ld  (all symbol -> guest VA/constant rows)
  2. decomp/build/rs_game.elf       (ELF32-BE symbols)
  3. --host-objs DIR (or .o/.a)     (actually defined host symbols)

Key RS64 rule: ovl1/ovl2 .data/.bss overlap ovl0 .text in KSEG0
(0x800960E0..0x800FB230), and linker-size symbols like g_main_bss_size /
g_ovl0_segment_size / boot_bss_clear_len are absolute constants (< 0x100000).
Therefore, any undefined symbol present in symbol_addrs.ld that is NOT a
defined host function (and not aliasing a defined host function at the same
main/overlay VMA) is emitted directly as `.globl NAME; .set NAME, 0xVA`!
"""
import argparse
import glob
import os
import re
import subprocess
import sys

ROW_RE = re.compile(r"(?:PROVIDE\()?\s*([A-Za-z_][\w]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*\)?\s*;")

RS_MMIO_BINDS = {
    "OS_AI_DRAM_ADDR_REG": 0xA4500000,
    "OS_AI_LEN_REG": 0xA4500004,
    "OS_PI_STATUS_REG": 0xA4600010,
    "OS_SI_DRAM_ADDR_REG": 0xA4800000,
    "OS_SI_PIF_ADDR_RD64B_REG": 0xA4800004,
    "OS_SI_PIF_ADDR_WR64B_REG": 0xA4800010,
    "OS_SP_DRAM_ADDR_REG": 0xA4040004,
    "OS_SP_MEM_ADDR_REG": 0xA4040000,
    "OS_SP_RD_LEN_REG": 0xA4040008,
    "OS_SP_STATUS_REG": 0xA4040010,
    "OS_SP_WR_LEN_REG": 0xA404000C,
    "OS_VI_CURRENT_REG": 0xA4400010,
}

HOST_STDLIB_FUNCS = {
    "memcpy", "memmove", "memset", "memcmp",
    "bcopy", "bzero", "bcmp",
    "strchr", "strlen", "strcmp", "strncmp", "strcpy", "strncpy", "strcat",
    "sprintf", "snprintf", "vsprintf", "vsnprintf",
    "ldiv", "lldiv", "div", "abs", "labs",
    "cosf", "sinf", "sqrtf", "fabsf", "sqrt", "cos", "sin", "powf", "lrintf",
    "malloc", "calloc", "realloc", "free", "abort", "exit", "printf", "fprintf",
    "__divdi3", "__udivdi3", "__umoddi3", "__moddi3",
}


def scan_nm_objs(paths):
    defined = {}
    undefined = set()
    files = []
    for p in paths:
        if os.path.isdir(p):
            files.extend(sorted(glob.glob(os.path.join(p, "**/*.o"), recursive=True)))
            files.extend(sorted(glob.glob(os.path.join(p, "**/*.a"), recursive=True)))
        elif os.path.isfile(p):
            files.append(p)
    if not files:
        return defined, undefined
    chunk = 200
    for i in range(0, len(files), chunk):
        r = subprocess.run(["nm", "-g"] + files[i:i + chunk],
                           capture_output=True, text=True, check=False)
        for line in r.stdout.splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                undefined.add(parts[1])
            elif len(parts) == 3 and parts[1] in ("T", "W", "D", "B", "R", "C", "G", "S", "V"):
                defined[parts[2]] = parts[1]
    return defined, undefined


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--ld", default=os.path.normpath(os.path.join(
        here, "../../decomp/linker/symbol_addrs.ld")))
    ap.add_argument("--elf", default=os.path.normpath(os.path.join(
        here, "../../decomp/build/rs_game.elf")))
    ap.add_argument("--host-objs", nargs="*", default=[],
                    help="directories or .o/.a files of compiled host objects")
    ap.add_argument("--out", default=os.path.normpath(os.path.join(
        here, "../src/data_symbols.S")))
    ap.add_argument("--aliases-ld", default=os.path.normpath(os.path.join(
        here, "../src/fn_aliases.ld")))
    a = ap.parse_args()

    syms = dict(RS_MMIO_BINDS)
    vma_to_names = {}
    for nm, va in RS_MMIO_BINDS.items():
        vma_to_names.setdefault(va, []).append(nm)

    for line in open(a.ld, errors="ignore"):
        m = ROW_RE.search(line)
        if m:
            nm, va = m.group(1), int(m.group(2), 16)
            syms[nm] = va
            vma_to_names.setdefault(va, []).append(nm)

    if os.path.exists(a.elf):
        nm_bin = os.path.normpath(os.path.join(here, "../../.toolchain/binutils/usr/bin/mips-linux-gnu-nm"))
        env = os.environ.copy()
        env["LD_LIBRARY_PATH"] = os.path.normpath(os.path.join(
            here, "../../.toolchain/binutils/usr/lib/x86_64-linux-gnu"))
        if not os.path.exists(nm_bin):
            nm_bin = "nm"
            env = os.environ.copy()
        r = subprocess.run([nm_bin, a.elf], capture_output=True, text=True, env=env, check=False)
        for line in r.stdout.splitlines():
            parts = line.split()
            if len(parts) == 3:
                va = int(parts[0], 16)
                st, nm = parts[1], parts[2]
                if nm.startswith(".") or nm.startswith("__sn64"):
                    continue
                syms.setdefault(nm, va)
                if nm not in vma_to_names.get(va, ()):
                    vma_to_names.setdefault(va, []).append(nm)

    host_defined, auto_undef = scan_nm_objs(a.host_objs)
    host_funcs = {nm for nm, st in host_defined.items() if st in ("T", "W")} | HOST_STDLIB_FUNCS

    # Build VMA -> host function map ONLY for main segment (< 0x800960E0) so
    # overlay data symbols colliding in VMA with another overlay's text never
    # get mistakenly aliased to a function!
    main_vma_to_host_fn = {}
    for nm in sorted(host_funcs):
        va = syms.get(nm)
        if va is not None and 0x80000400 <= va < 0x800960E0:
            main_vma_to_host_fn.setdefault(va, nm)

    # Determine which symbols to emit
    if a.host_objs:
        need = sorted(auto_undef - set(host_defined.keys()) - HOST_STDLIB_FUNCS)
    else:
        # Full mode: emit every symbol in symbol_addrs.ld not already a host func
        need = sorted(set(syms.keys()) - host_funcs)

    fn_aliases = []
    data_binds = []
    unresolved = []

    for nm in need:
        if nm.startswith("__real_") or nm.startswith("__wrap_"):
            continue
        va = syms.get(nm)
        if va is None:
            unresolved.append(nm)
            continue
        # Check if this is an alias to an already-defined main host function
        if va in main_vma_to_host_fn and nm not in ("EntryPoint", "gspF5Rogue_ucode_start", "aspF5MusyxTextStart", "g_default_display_cfg"):
            target = main_vma_to_host_fn[va]
            if target != nm:
                fn_aliases.append((nm, target, va))
                continue
        data_binds.append((nm, va))

    # Always emit RS_MMIO_BINDS if not defined on host
    emitted_names = {nm for nm, _ in data_binds}
    for nm, va in sorted(RS_MMIO_BINDS.items()):
        if nm not in emitted_names and nm not in host_defined:
            data_binds.append((nm, va))
            emitted_names.add(nm)

    # Ensure key OS symbols referenced by pc_hle_os / pc_hle_thread are always bound
    for req_nm in ("os_run_queue", "os_running_thread", "__OSGlobalIntMask",
                   "msgq_ptr_slot", "__osPiDevMgr", "__osViDevMgr",
                   "__osTimerList", "__osEventStateTab", "__osCurrentTime",
                   "piEventQueue", "osMemSize", "osTvType", "osResetType",
                   "g_current_overlay_id", "g_main_bss_start", "g_main_bss_size"):
        if req_nm in syms and req_nm not in emitted_names and req_nm not in host_defined:
            data_binds.append((req_nm, syms[req_nm]))
            emitted_names.add(req_nm)

    data_binds.sort(key=lambda x: (x[1], x[0]))

    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with open(a.out, "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_data_symbols.py — DO NOT EDIT.\n")
        f.write(f" * RS64 guest VA mirror absolute symbol bindings ({len(data_binds)} symbols). */\n")
        f.write("#ifndef _WIN32\n")
        f.write(".section .note.GNU-stack,\"\",@progbits\n")
        f.write("#endif\n\n")
        for nm, va in data_binds:
            f.write(f".globl {nm}\n.set {nm}, 0x{va:08x}\n")

    with open(a.aliases_ld, "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_data_symbols.py — RS64 fn aliases */\n")
        for nm, target, va in sorted(fn_aliases):
            f.write(f"PROVIDE({nm} = {target}); /* 0x{va:08x} */\n")

    print(f"gen_data_symbols (RS64): data_binds={len(data_binds)}, fn_aliases={len(fn_aliases)}, unresolved={len(unresolved)}")
    if unresolved:
        print("  Unresolved symbols (first 40):", unresolved[:40])
    return 0


if __name__ == "__main__":
    sys.exit(main())
