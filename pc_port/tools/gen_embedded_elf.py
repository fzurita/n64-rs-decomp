#!/usr/bin/env python3
"""gen_embedded_elf.py — build-time metadata-only table for RS64 ROM-only runtime.

Extracts ONLY structural metadata from decomp/build/rs_game.elf +
decomp/config/segments.json — ZERO retail code or data bytes are embedded:
  * section descriptors (guest VA, size, exact ROM file offset, kind, ovl_id)
    for all main and ovl0/ovl1/ovl2 sections plus main & overlay BSS spans;
  * overlay-tagged guest-VA -> symbol-name fnptr rows for every text symbol
    (using tu_map.json + build/src/*.o membership so overlapping ovl0/ovl1/ovl2
    VAs are tagged with their exact ovl_id in {-1, 0, 1, 2}).

Usage: gen_embedded_elf.py <rs_game.elf> <segments.json> <out.c>
"""
import glob
import hashlib
import json
import os
import re
import struct
import subprocess
import sys


def section_ovl_id(name: str) -> int:
    if name.startswith(".ovl0."):
        return 0
    if name.startswith(".ovl1."):
        return 1
    if name.startswith(".ovl2."):
        return 2
    return -1


def section_kind(name: str, seg_kind: str) -> int:
    # 0=text/ucode, 1=data/rodata, 2=bss
    if ".bss" in name:
        return 2
    if ".data" in name or ".rodata" in name or seg_kind == "data":
        return 1
    return 0


def collect_matching_sym_ovl(decomp_dir: str) -> dict:
    """Map every defined C text symbol name -> ovl_id (-1, 0, 1, 2) from
    config/tu_map.json + decomp/build/src/**/*.o."""
    sym_ovl = {}
    nm_bin = os.path.join(decomp_dir, "../.toolchain/binutils/usr/bin/mips-linux-gnu-nm")
    env = os.environ.copy()
    env["LD_LIBRARY_PATH"] = os.path.join(
        decomp_dir, "../.toolchain/binutils/usr/lib/x86_64-linux-gnu"
    )
    if not os.path.exists(nm_bin):
        nm_bin = "nm"
        env = os.environ.copy()

    objs_by_ovl = {-1: [], 0: [], 1: [], 2: []}
    tu_map_path = os.path.join(decomp_dir, "config/tu_map.json")
    for tu in json.load(open(tu_map_path)).get("tus", []):
        oid = section_ovl_id(tu.get("section", ""))
        obj = os.path.join(decomp_dir, "build/src", tu["id"] + ".o")
        if os.path.exists(obj):
            objs_by_ovl[oid].append(obj)

    for oid in (-1, 0, 1, 2):
        objs = sorted(objs_by_ovl[oid])
        if not objs:
            continue
        for i in range(0, len(objs), 100):
            r = subprocess.run(
                [nm_bin, "--defined-only", "-g"] + objs[i:i + 100],
                capture_output=True, text=True, env=env, check=False
            )
            for line in r.stdout.splitlines():
                parts = line.split()
                if len(parts) == 3 and parts[1] in ("T", "W"):
                    sym_ovl[parts[2]] = oid
    return sym_ovl


def main() -> int:
    if len(sys.argv) != 4:
        print("usage: gen_embedded_elf.py <rs_game.elf> <segments.json> <out.c>", file=sys.stderr)
        return 2
    elf_path, seg_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
    data = open(elf_path, "rb").read()
    if data[:6] != b"\x7fELF\x01\x02":
        print(f"{elf_path}: not ELF32-BE", file=sys.stderr)
        return 1
    sha = hashlib.sha256(data).hexdigest()

    seg_cfg = json.load(open(seg_path))
    decomp_dir = os.path.normpath(os.path.join(os.path.dirname(seg_path), ".."))
    sym_ovl = collect_matching_sym_ovl(decomp_dir)

    # Parse symbol_addrs.ld for BSS spans + absolute ASM text symbols
    sym_ld = {}
    ld_path = os.path.join(decomp_dir, "linker/symbol_addrs.ld")
    for line in open(ld_path):
        m = re.match(r"\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
        if m:
            sym_ld[m.group(1)] = int(m.group(2), 16)

    secs = []
    text_ranges_by_ovl = {-1: [], 0: [], 1: [], 2: []}
    progbits_len = 0
    for seg_name, info in seg_cfg["segments"].items():
        sec_name = info["section"]
        va = int(info["vma"], 16)
        size = int(info["size"])
        rom_off = int(info["rom_off"])
        oid = section_ovl_id(sec_name)
        kind = section_kind(sec_name, info.get("kind", ""))
        secs.append((sec_name, va, size, rom_off, kind, oid))
        progbits_len = max(progbits_len, rom_off + size - 0x1000)
        if kind == 0:
            text_ranges_by_ovl[oid].append((va, size))

    # Append BSS spans (main + ovl0/ovl1/ovl2) from symbol_addrs.ld
    bss_specs = [
        (".main.bss", "g_main_bss_start", "g_main_bss_size", -1),
        (".ovl0.bss", "g_ovl0_bss_start", "g_ovl0_bss_size", 0),
        (".ovl1.bss", "g_ovl1_bss_start", "g_ovl1_bss_size", 1),
        (".ovl2.bss", "g_ovl2_bss_start", "g_ovl2_bss_size", 2),
    ]
    for bname, start_sym, size_sym, oid in bss_specs:
        if start_sym in sym_ld and size_sym in sym_ld:
            secs.append((bname, sym_ld[start_sym], sym_ld[size_sym], 0, 2, oid))

    # Extract all text symbols from ELF symtab, tagged with exact ovl_id
    (entry,) = struct.unpack_from(">I", data, 24)
    (shoff,) = struct.unpack_from(">I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 46)
    sh = []
    for i in range(shnum):
        vals = struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize)
        sh.append(dict(zip(
            ["name_off", "type", "flags", "addr", "offset", "size",
             "link", "info", "addralign", "entsize"], vals)))
    shstr = data[sh[shstrndx]["offset"]:]

    def sname(off: int) -> str:
        end = shstr.index(b"\0", off)
        return shstr[off:end].decode("ascii", "replace")

    # Map ELF section index -> ovl_id & is_text
    sh_ovl = {}
    sh_is_text = {}
    for idx, s in enumerate(sh):
        nm = sname(s["name_off"])
        sh_ovl[idx] = section_ovl_id(nm)
        sh_is_text[idx] = (".text" in nm or ".boot" in nm)

    fns_seen = set()
    fns = []
    for s in sh:
        if s["type"] != 2:  # SHT_SYMTAB
            continue
        strtab = data[sh[s["link"]]["offset"]:]
        for k in range(s["size"] // 16):
            noff, val, sz, info, other, shndx = struct.unpack_from(
                ">IIIBBH", data, s["offset"] + k * 16
            )
            if noff == 0 or val == 0:
                continue
            end = strtab.index(b"\0", noff)
            nm = strtab[noff:end].decode("ascii", "replace")
            if not nm or nm.startswith(".") or nm.startswith("__sn64"):
                continue
            oid = None
            if nm in sym_ovl:
                oid = sym_ovl[nm]
            elif shndx < shnum and sh_is_text.get(shndx, False):
                oid = sh_ovl[shndx]
            elif shndx == 0xFFF1:  # SHN_ABS (from symbol_addrs.ld)
                # Only include main-range ASM/text symbols; overlay SHN_ABS
                # entries in symbol_addrs.ld are mostly data/rodata aliases.
                if any(lo <= val < lo + szr for lo, szr in text_ranges_by_ovl[-1]):
                    oid = -1
            if oid is None:
                continue
            # Ensure VA falls in a text range of that overlay
            if not any(lo <= val < lo + szr for lo, szr in text_ranges_by_ovl[oid]):
                continue
            key = (oid, val, nm)
            if key not in fns_seen:
                fns_seen.add(key)
                fns.append((oid, val, nm))
        break
    fns.sort()

    with open(out_path, "w") as f:
        f.write("/* GENERATED by tools/gen_embedded_elf.py — do not edit.\n"
                " * Metadata-only (ZERO retail ROM code/data bytes embedded).\n"
                f" * Source ELF sha256={sha} entry=0x{entry:08x} "
                f"rom_span={progbits_len}B sections={len(secs)} fns={len(fns)}. */\n")
        f.write('#include "pc_loader.h"\n\n')
        f.write(f"const unsigned int pc_embedded_blob_len = {progbits_len}u;\n")
        f.write(f'const char pc_embedded_elf_sha256[] = "{sha}";\n\n')
        f.write("const pc_embedded_section_t pc_embedded_sections[] = {\n")
        for nm, va, size, rom_off, kind, oid in secs:
            f.write(f'  {{0x{va:08x}u, 0x{size:08x}u, 0x{rom_off:08x}u, '
                    f'{kind}u, {oid}, "{nm}"}},\n')
        f.write("};\n")
        f.write(f"const unsigned int pc_embedded_sections_count = {len(secs)}u;\n\n")
        f.write("const pc_embedded_fn_t pc_embedded_fns[] = {\n")
        for oid, va, nm in fns:
            esc = nm.replace("\\", "\\\\").replace('"', '\\"')
            f.write(f'  {{0x{va:08x}u, {oid}, "{esc}"}},\n')
        f.write("};\n")
        f.write(f"const unsigned int pc_embedded_fns_count = {len(fns)}u;\n")
    print(f"gen_embedded_elf (RS64 metadata-only): sha256={sha} "
          f"sections={len(secs)} fns={len(fns)} -> {out_path}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
