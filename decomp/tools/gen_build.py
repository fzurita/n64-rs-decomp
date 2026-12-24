#!/usr/bin/env python3
"""gen_build.py — Generate rom_extract_manifest.json, linker/rs_rom.ld, and Makefile
from config/segments.json and config/tu_map.json for RS64 (NRSE Rev A).
"""
import json
import os

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
TU_PATH = os.path.join(DECOMP_DIR, "config", "tu_map.json")
MANIFEST_PATH = os.path.join(DECOMP_DIR, "config", "rom_extract_manifest.json")
LD_PATH = os.path.join(DECOMP_DIR, "linker", "rs_rom.ld")
MK_PATH = os.path.join(DECOMP_DIR, "Makefile")

SEG_ORDER = [
    "main_boot",
    "main_rodata1",
    "main_text1",
    "rsp_gfx_ucode",
    "main_text_lib",
    "main_data1",
    "main_text2",
    "rsp_asp_ucode",
    "main_text3",
    "main_data2",
    "ovl0_rodata",
    "ovl0_text",
    "ovl0_data",
    "ovl1_rodata",
    "ovl1_text",
    "ovl1_data",
    "ovl2_rodata",
    "ovl2_text",
    "ovl2_data",
]

SECTION_TO_SEG = {
    ".main.boot": "main_boot",
    ".main.rodata1": "main_rodata1",
    ".main.text1": "main_text1",
    ".main.rsp_gfx_ucode": "rsp_gfx_ucode",
    ".main.text_lib": "main_text_lib",
    ".main.data1": "main_data1",
    ".main.text2": "main_text2",
    ".main.rsp_asp_ucode": "rsp_asp_ucode",
    ".main.text3": "main_text3",
    ".main.data2": "main_data2",
    ".ovl0.rodata": "ovl0_rodata",
    ".ovl0.text": "ovl0_text",
    ".ovl0.data": "ovl0_data",
    ".ovl1.rodata": "ovl1_rodata",
    ".ovl1.text": "ovl1_text",
    ".ovl1.data": "ovl1_data",
    ".ovl2.rodata": "ovl2_rodata",
    ".ovl2.text": "ovl2_text",
    ".ovl2.data": "ovl2_data",
}

SEG_PREFIX = {
    "main_boot": "main/main_boot",
    "main_rodata1": "main/main_rodata1",
    "main_text1": "main/main_text1",
    "rsp_gfx_ucode": "main/rsp_gfx_ucode",
    "main_text_lib": "main/main_text_lib",
    "main_data1": "main/main_data1",
    "main_text2": "main/main_text2",
    "rsp_asp_ucode": "main/rsp_asp_ucode",
    "main_text3": "main/main_text3",
    "main_data2": "main/main_data2",
    "ovl0_rodata": "ovl0/ovl0_rodata",
    "ovl0_text": "ovl0/ovl0_text",
    "ovl0_data": "ovl0/ovl0_data",
    "ovl1_rodata": "ovl1/ovl1_rodata",
    "ovl1_text": "ovl1/ovl1_text",
    "ovl1_data": "ovl1/ovl1_data",
    "ovl2_rodata": "ovl2/ovl2_rodata",
    "ovl2_text": "ovl2/ovl2_text",
    "ovl2_data": "ovl2/ovl2_data",
}


def _parse_int(v):
    return int(v, 0) if isinstance(v, str) else int(v)


def _carve_segment(seg_name, seg_cfg, claims):
    base_vma = _parse_int(seg_cfg["vma"])
    base_rom = _parse_int(seg_cfg["rom_off"])
    seg_size = _parse_int(seg_cfg["size"])
    end_vma = base_vma + seg_size
    kind = seg_cfg["kind"]
    section = seg_cfg["section"]
    prefix = SEG_PREFIX[seg_name]

    claims = sorted(claims, key=lambda c: c[0])
    prev_end = base_vma
    for cs, ce, obj, _ in claims:
        if cs < base_vma or ce > end_vma or cs >= ce:
            raise SystemExit(
                f"Claim {obj} [{cs:#x}..{ce:#x}) out of bounds for {seg_name} [{base_vma:#x}..{end_vma:#x})"
            )
        if cs < prev_end:
            raise SystemExit(
                f"Overlapping claim {obj} at {cs:#x} < prev_end {prev_end:#x} in {seg_name}"
            )
        prev_end = ce

    entries = []
    residuals = []
    cur = base_vma
    idx = 0

    def add_residual(s, e):
        nonlocal idx
        if s >= e:
            return
        mod_id = f"{prefix}_{idx:03d}"
        idx += 1
        syms = []
        if seg_name == "main_boot" and s == base_vma:
            syms.append([0, "EntryPoint", "FUNC", 64])
        elif seg_name == "rsp_gfx_ucode" and s == base_vma:
            syms.append([0, "gspF5RogueTextStart", "OBJECT", seg_size])
        elif seg_name == "rsp_asp_ucode" and s == base_vma:
            syms.append([0, "aspF5MusyxTextStart", "OBJECT", seg_size])
        residuals.append({
            "id": mod_id,
            "kind": kind,
            "section": section,
            "vma": f"0x{s:08x}",
            "rom_off": base_rom + (s - base_vma),
            "size": e - s,
            "symbols": syms,
            "relocs": [],
        })
        entries.append(("residual", f"build/{mod_id}.o", section, mod_id, kind))

    for idx_c, (cs, ce, obj, in_sec) in enumerate(claims):
        if cs > cur:
            add_residual(cur, cs)
        entries.append(("matched", obj, in_sec, None, None))
        cur = ce
        if kind == "data" and (cur & 3) != 0:
            aligned = (cur + 3) & ~3
            nxt_cs = claims[idx_c + 1][0] if (idx_c + 1) < len(claims) else end_vma
            if aligned <= nxt_cs:
                cur = aligned

    if cur < end_vma:
        add_residual(cur, end_vma)

    return entries, residuals


def main():
    segs = json.load(open(SEG_PATH))
    tu_cfg = json.load(open(TU_PATH))
    tus = tu_cfg.get("tus", [])

    claims = {k: [] for k in SEG_ORDER}
    for tu in tus:
        obj = f"build/matching/{tu['id']}.o"
        sec = tu["section"]
        if sec not in SECTION_TO_SEG:
            raise SystemExit(f"Unsupported text section {sec} in {tu['id']}")
        seg_name = SECTION_TO_SEG[sec]
        tvma = _parse_int(tu["text_vma"])
        tsz = _parse_int(tu["text_size"])
        claims[seg_name].append((tvma, tvma + tsz, obj, sec))

        if tu.get("rodata_size", 0):
            rvma = _parse_int(tu["rodata_vma"])
            rsz = _parse_int(tu["rodata_size"])
            rseg = tu["rodata_seg"]
            claims[rseg].append((rvma, rvma + rsz, obj, ".rdata* .rodata*"))

        if tu.get("data_size", 0):
            dvma = _parse_int(tu["data_vma"])
            dsz = _parse_int(tu["data_size"])
            dseg = tu["data_seg"]
            claims[dseg].append((dvma, dvma + dsz, obj, ".data* .sdata*"))

    s = segs["segments"]
    all_entries = {}
    all_residuals = []
    for seg_name in SEG_ORDER:
        ent, res = _carve_segment(seg_name, s[seg_name], claims[seg_name])
        all_entries[seg_name] = ent
        all_residuals.extend(res)

    manifest = {
        "retail_rom_md5": segs["retail_rom_md5"],
        "retail_rom_size": segs["retail_rom_size"],
        "ipl3": segs["ipl3"],
        "modules": all_residuals,
    }
    with open(MANIFEST_PATH, "w") as f:
        json.dump(manifest, f, indent=1)

    game_rom_start = segs["game_rom_start"]
    ld_lines = [
        "/* Unified Factor 5 N64 Linker Script — RS64 (NRSE Rev A, USA) */",
        "/* Auto-generated by tools/gen_build.py from config/segments.json + config/tu_map.json */",
        "OUTPUT_ARCH(mips)",
        "ENTRY(EntryPoint)",
        'INCLUDE "linker/symbol_addrs.ld"',
        "",
        "SECTIONS",
        "{",
    ]
    for seg_name in SEG_ORDER:
        sc = s[seg_name]
        vma = _parse_int(sc["vma"])
        at_off = _parse_int(sc["rom_off"]) - game_rom_start
        sec = sc["section"]
        ld_lines.append(f"  {sec} 0x{vma:08X} : AT(0x{at_off:08X}) SUBALIGN(4)")
        ld_lines.append("  {")
        for _, obj, in_sec, _, _ in all_entries[seg_name]:
            ld_lines.append(f"    {obj}({in_sec})")
        ld_lines.append("  }")
        ld_lines.append("")

    for tu in sorted([t for t in tus if t.get("bss_vma")], key=lambda t: _parse_int(t["bss_vma"])):
        bvma = _parse_int(tu["bss_vma"])
        obj = f"build/matching/{tu['id']}.o"
        ld_lines += [
            f"  .bss_{bvma:08x} 0x{bvma:08X} (NOLOAD) : SUBALIGN(4)",
            "  {",
            f"    {obj}(.bss* .sbss* COMMON)",
            "  }",
            "",
        ]

    ld_lines += [
        "  /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.comment) *(.note*) *(.eh_frame*) *(.pdr) *(.mdebug*) }",
        "}",
    ]
    with open(LD_PATH, "w") as f:
        f.write("\n".join(ld_lines) + "\n")

    all_objs = []
    seen = set()
    for seg_name in SEG_ORDER:
        for _, obj, _, _, _ in all_entries[seg_name]:
            if obj not in seen:
                seen.add(obj)
                all_objs.append(obj)

    mk = [
        "# Auto-generated by tools/gen_build.py — RS64 (NRSE Rev A, USA) Matching ROM Build",
        "SHELL := /bin/bash",
        "BUILD := build",
        "EXTRACTED := extracted",
        "ASSETS_DIR ?= $(EXTRACTED)/assets",
        'ROM ?= ../Star Wars - Rogue Squadron (USA) (Rev A).z64',
        "PYTHON ?= $(if $(wildcard ../.venv/bin/python3),../.venv/bin/python3,python3)",
        "",
        "TOOLCHAIN_DIR ?= $(firstword $(wildcard $(RS_TOOLCHAIN_DIR) $(BFN_TOOLCHAIN_DIR) $(IJIM_TOOLCHAIN_DIR) $(abspath ../.toolchain) $(abspath .toolchain)))",
        "export RS_TOOLCHAIN_DIR := $(TOOLCHAIN_DIR)",
        "export BFN_TOOLCHAIN_DIR := $(TOOLCHAIN_DIR)",
        "export IJIM_TOOLCHAIN_DIR := $(TOOLCHAIN_DIR)",
        "",
        "ifneq ($(wildcard $(TOOLCHAIN_DIR)/binutils/usr/bin/mips-linux-gnu-as),)",
        "  BINUTILS := $(TOOLCHAIN_DIR)/binutils/usr/bin",
        "  LIBDIR := $(TOOLCHAIN_DIR)/binutils/usr/lib/x86_64-linux-gnu",
        "  AS := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-as",
        "  LD := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-ld",
        "  OBJCOPY := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-objcopy",
        "else",
        "  AS := mips-linux-gnu-as",
        "  LD := mips-linux-gnu-ld",
        "  OBJCOPY := mips-linux-gnu-objcopy",
        "endif",
        "CC_WRAP := $(PYTHON) tools/sn64_cc_wrap.py",
        "ROM_OUT := $(BUILD)/rs.z64",
        "PACK_JOBS ?= 3",
        "",
        ".PHONY: all gen extract extract-code disasm verify hygiene clean distclean",
        "",
        "all: $(ROM_OUT)",
        "",
        "gen:",
        "\t$(PYTHON) tools/gen_build.py",
        "",
        "extract:",
        '\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED)',
        "",
        "extract-code:",
        '\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED) --skip-assets',
        "",
        "disasm:",
        '\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED) --disasm-only',
        "",
        "hygiene:",
        "\t$(PYTHON) tools/asm_hygiene_check.py --strict",
        "",
        "GAME_OBJS := " + " ".join(all_objs),
        "",
        "$(BUILD)/rs_game.elf: $(GAME_OBJS) linker/rs_rom.ld linker/symbol_addrs.ld",
        "\t@mkdir -p $(dir $@)",
        "\t$(LD) -EB --no-check-sections -T linker/rs_rom.ld -Map $(BUILD)/rs_game.map -o $@",
        "",
        "$(BUILD)/game_segments.bin: $(BUILD)/rs_game.elf",
        "\t$(OBJCOPY) -O binary $< $@",
        "",
        "$(ROM_OUT): $(BUILD)/game_segments.bin $(EXTRACTED)/boot/ipl3.bin $(ASSETS_DIR)/archive_recipe.json",
        "\t$(PYTHON) tools/pack_rom.py --ipl3-bin $(EXTRACTED)/boot/ipl3.bin --game-bin $(BUILD)/game_segments.bin --assets-dir $(ASSETS_DIR) --out $@ -j $(PACK_JOBS)",
        "",
        'verify: $(ROM_OUT)',
        '\tbash verify_rom.sh "$(ROM_OUT)" "$(ROM)"',
        "",
        "clean:",
        "\trm -rf $(BUILD)",
        "",
        "distclean: clean",
        "\trm -rf $(EXTRACTED)",
        "",
        "# Residual Tier-2 extracted ASM/data objects",
    ]
    for mod in all_residuals:
        sub = "data" if mod["kind"] == "data" else "asm"
        src = f"$(EXTRACTED)/{sub}/{mod['id']}.s"
        obj = f"$(BUILD)/{mod['id']}.o"
        mk.append(f"{obj}: {src}")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append("\t$(AS) -EB -march=vr4300 -mtune=vr4300 -mips3 -32 -no-pad-sections -o $@ $<")

    mk.append("")
    mk.append("# Tier-1 Matched Pure-C Translation Units")
    for tu in tus:
        obj = f"$(BUILD)/matching/{tu['id']}.o"
        src = tu["src"]
        prof = tu["profile"]
        sec = tu["section"]
        mk.append(f"{obj}: {src}")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append(f"\t$(CC_WRAP) --profile={prof} --section={sec} -I include -I include/ultralib -I include/ultralib/compiler/gcc -I include/ultralib/PR -I include/ultralib/PRinternal -I include/ultralib/internal -I . $< -o $@")

    with open(MK_PATH, "w") as f:
        f.write("\n".join(mk) + "\n")

    print(f"gen_build: {len(tus)} matched TUs, {len(all_residuals)} residual modules -> manifest, rs_rom.ld, Makefile")


if __name__ == "__main__":
    main()
