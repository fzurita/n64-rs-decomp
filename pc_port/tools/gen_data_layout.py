#!/usr/bin/env python3
"""gen_data_layout.py — generate typed endianness spans for RS64 static data/rodata.

Produces pc_port/src/loader/pc_data_layout_table.c covering EVERY byte of:
  - main (-1): .main.rodata1, .main.data1, .main.data2
  - ovl0 ( 0): .ovl0.rodata,  .ovl0.data
  - ovl1 ( 1): .ovl1.rodata,  .ovl1.data
  - ovl2 ( 2): .ovl2.rodata,  .ovl2.data

Each span has (va, size, width in {1,2,4,8}, ovl_id in {-1,0,1,2}):
  1 = raw bytes / ASCII strings / u8 / s8 / char / ucode data blobs (no swap)
  2 = u16 / s16 (bswap16)
  4 = u32 / s32 / f32 / pointers / fnptrs (bswap32)
  8 = u64 / s64 / f64 / double (bswap64)

Sources combined in priority order:
  1. Raw binary blobs (RSP ucodes, msx_hw_ucode_data, palette/bitmaps) -> width 1
  2. Explicit mixed-field RS64 struct layouts (OSViMode, __OSViContext, OSDevMgr,
     BootCfg, etc.) -> exact per-field widths
  3. C extern declarations across decomp/src/matching/**/*.c (char/u8/s8 -> 1,
     u16/s16 -> 2, u32/s32/f32/F5_PTR_CELL -> 4, u64/s64/f64 -> 8)
  4. Compiled .rodata string literals (from build/matching/**/*.o .rodata strings
     & NUL-terminated printable ASCII detection in .rodata/.data) -> width 1
  5. Fallback for remaining 4-byte aligned data -> width 4 (and trailing <4B -> 1).
"""
import argparse
import glob
import json
import os
import re
import struct
import sys

SEC_SPECS = [
    ("main_rodata1", ".main.rodata1", -1),
    ("main_data1",   ".main.data1",   -1),
    ("main_data2",   ".main.data2",   -1),
    ("ovl0_rodata",  ".ovl0.rodata",   0),
    ("ovl0_data",    ".ovl0.data",     0),
    ("ovl1_rodata",  ".ovl1.rodata",   1),
    ("ovl1_data",    ".ovl1.data",     1),
    ("ovl2_rodata",  ".ovl2.rodata",   2),
    ("ovl2_data",    ".ovl2.data",     2),
]

SYM_RE = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;")
EXT_RE = re.compile(
    r"^\s*extern\s+(?:const\s+)?(?:volatile\s+)?([A-Za-z0-9_\s\*]+?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*(\[[^\]]*\])?\s*;",
    re.M,
)

# Exact per-byte width patterns for known mixed-field N64 / RS64 structs
def pat_os_vi_mode():
    # OSViMode (0x50 = 80 bytes): u8 type, pad[3], 9*u32 comRegs, 2*5*u32 fldRegs
    return [1, 1, 1, 1] + [4] * 76

def pat_os_vi_context():
    # __OSViContext (0x38 = 56 bytes): u16 state, u16 retraceCount, 13*u32
    return [2, 2, 2, 2] + [4] * 52

def pat_boot_cfg():
    # BootCfg (mode_launch.c):
    # +00 s32 f0, +04 fnptr entry, +08 s32 timer_cb, +0c s32 timer_ms
    # +10 Cfg0: u16 f00, s16 w, s16 h, s16 bpp, u8 f08, u8 triple_buf, u16 pad1A
    # +1c Cfg2: u32 f00, u8 f04, u8 f05, u8 f06, u8 f07, u16 f08, u16 f0A, u32 f0C
    # +2c Cfg1: 4*u32, 4*u16, u32 flags
    p = [4] * 16
    p += [2] * 8 + [1, 1] + [2, 2]      # Cfg0 + pad1A (12B)
    p += [4] * 4 + [1] * 4 + [2] * 4 + [4] * 4  # Cfg2 (16B)
    p += [4] * 16 + [2] * 8 + [4] * 4   # Cfg1 (28B)
    return p

def pat_screen_modes(count=11):
    # ScreenMode (main_frontend.c, 26 B each):
    # +00 4*u16, +08 4*u8, +0C 6*u16, +18 2*u8
    one = [2] * 8 + [1] * 4 + [2] * 12 + [1] * 2
    return one * count

def pat_font_struct():
    # Font (fonts.c, 0x104 = 260 B):
    # +00..+0B: 6*u16 (12B)
    # +0C..+13: 2*ptr (8B)
    # +14..+17: u8 monospace, pad[3] (4B)
    # +18..+1B: ptr widthTable (4B)
    # +1C..+1F: s8 spaceExtra, u8 numMips, hasAlpha, hasSolid (4B)
    # +20..+2B: 3*ptr (12B)
    # +2C..+2F: u16 maxLayers, pad (4B)
    # +30..+83: u32 visibleMask + 20*ptr layers (84B)
    # +84..+97: u8 solidState[20] (20B)
    # +98..+E7: s16 layerOrigin[20][2] (80B)
    # +E8..+EB: u16 maxChars, pad (4B)
    # +EC..+F7: 3*ptr (12B)
    # +F8..+FB: u8 idChar, pad[3] (4B)
    # +FC..+FF: ptr tabStops (4B)
    # +100..+103: s16 numTabStops, u8 useSolid, pad (4B)
    return (
        [2] * 12 + [4] * 8 + [1] * 4 + [4] * 4 + [1] * 4 + [4] * 12 +
        [2] * 4 + [4] * 84 + [1] * 20 + [2] * 80 + [2] * 4 + [4] * 12 +
        [1] * 4 + [4] * 4 + [2, 2, 1, 1]
    )


def is_printable_ascii(b: int) -> bool:
    return (0x20 <= b <= 0x7E) or b in (0x09, 0x0A, 0x0D)


def detect_ascii_strings(raw: bytes, widths: list, is_rodata: bool):
    """Mark NUL-terminated printable ASCII C strings as width=1."""
    n = len(raw)
    i = 0
    min_len = 3 if is_rodata else 4
    while i < n:
        if is_printable_ascii(raw[i]):
            j = i
            while j < n and is_printable_ascii(raw[j]):
                j += 1
            if j < n and raw[j] == 0 and (j - i) >= min_len:
                # Avoid false positives on IEEE-754 floats (like 0x42480000 = "BH\0\0")
                # Check if at least one letter or space/punct and not 4-byte float pattern
                s = raw[i:j]
                has_alpha = any((0x41 <= c <= 0x5A) or (0x61 <= c <= 0x7A) or c == 0x25 for c in s)
                # Pad up to next 4-byte boundary of NULs
                end = j + 1
                while end < n and (end & 3) != 0 and raw[end] == 0:
                    end += 1
                if has_alpha and all(widths[k] == 0 for k in range(i, end)):
                    for k in range(i, end):
                        widths[k] = 1
                i = end
                continue
            i = j + 1
        else:
            i += 1


def classify_c_type_width(ty: str):
    t = " ".join(ty.split())
    if "F5_PTR_CELL" in t or "F5_FPTR_CELL" in t or "*" in t:
        return 4
    if t in ("char", "unsigned char", "signed char", "u8", "s8", "vu8", "vs8", "bool8",
             "Rgba", "Color4", "ColorRGBA", "RgbaBytes"):
        return 1
    if t in ("short", "unsigned short", "signed short", "u16", "s16", "vu16", "vs16"):
        return 2
    if t in ("int", "unsigned int", "signed int", "long", "unsigned long", "u32", "s32", "vu32", "vs32", "f32", "float", "F5Ptr32"):
        return 4
    if t in ("double", "f64", "u64", "s64", "long long", "unsigned long long", "OSTime"):
        return 8
    return None


def main() -> int:
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--rom", default=os.path.normpath(os.path.join(
        here, "../../Star Wars - Rogue Squadron (USA) (Rev A).z64")))
    ap.add_argument("--segments", default=os.path.normpath(os.path.join(
        here, "../../decomp/config/segments.json")))
    ap.add_argument("--ld", default=os.path.normpath(os.path.join(
        here, "../../decomp/linker/symbol_addrs.ld")))
    ap.add_argument("--src-dir", default=os.path.normpath(os.path.join(
        here, "../../decomp/src/matching")))
    ap.add_argument("--out", default=os.path.normpath(os.path.join(
        here, "../src/loader/pc_data_layout_table.c")))
    a = ap.parse_args()

    rom = open(a.rom, "rb").read()
    segs = json.load(open(a.segments))["segments"]

    # 1. Load symbol_addrs.ld
    sym_va = {}
    va_syms = {}
    for line in open(a.ld):
        m = SYM_RE.match(line)
        if m:
            nm, va = m.group(1), int(m.group(2), 16)
            sym_va[nm] = va
            va_syms.setdefault(va, []).append(nm)

    # 2. Scan extern scalar/array types across all matched C files
    sym_width_votes = {}
    for cpath in sorted(glob.glob(os.path.join(a.src_dir, "**/*.c"), recursive=True)):
        txt = open(cpath, errors="ignore").read()
        for m in EXT_RE.finditer(txt):
            ty, nm, arr = m.group(1), m.group(2), m.group(3)
            w = classify_c_type_width(ty)
            if w is not None:
                sym_width_votes.setdefault(nm, set()).add(w)

    # Consensus scalar widths (only trust unambiguous scalar width votes, or char/u8 arrays)
    sym_width = {}
    for nm, ws in sym_width_votes.items():
        if len(ws) == 1:
            sym_width[nm] = next(iter(ws))
        elif 1 in ws and (nm.startswith("k_str_") or "str" in nm.lower() or "name" in nm.lower()):
            sym_width[nm] = 1

    # Also treat k_str_* / *_str* / *_name* symbols as width=1
    for nm in sym_va:
        if nm.startswith("k_str_") or nm.endswith("_str") or nm.endswith("_name"):
            sym_width[nm] = 1

    # Explicit known RS64 raw blobs & mixed structs (by symbol name -> (size, pattern_or_width))
    explicit_blobs = {
        "msx_hw_ucode": (0xEA0, 1),          # RSP audio microcode text/data blob (raw BE bytes!)
        "msx_hw_ucode_data": (0x1000, 1),    # RSP audio microcode data
        "vi_display_mode_tables": (80, pat_os_vi_mode()),
        "g_vi_boot_blank_mode_pal": (80, pat_os_vi_mode()),
        "g_vi_boot_blank_mode_mpal": (80, pat_os_vi_mode()),
        "g_default_display_cfg": (len(pat_boot_cfg()), pat_boot_cfg()),
        "g_FrontendScreenModes": (len(pat_screen_modes(11)), pat_screen_modes(11)),
        "k_CsMemCfgTable": (3 * 20 * 8, 2),
    }
    # Dynamically add all 12 Font structs referenced by g_Fonts (0x80094FF0)
    # plus their u8 charList and widthTable arrays in .main.data2
    font_va_pats = []  # (va, pat_or_width, length)
    if "g_Fonts" in sym_va:
        m2 = segs["main_data2"]
        m2_va = int(m2["vma"], 16)
        m2_sz = int(m2["size"])
        m2_ro = int(m2["rom_off"])
        gf_off = sym_va["g_Fonts"] - m2_va
        if 0 <= gf_off and gf_off + 48 <= m2_sz:
            fptrs = struct.unpack(">12I", rom[m2_ro + gf_off : m2_ro + gf_off + 48])
            fpat = pat_font_struct()
            for fp in fptrs:
                if m2_va <= fp < m2_va + m2_sz:
                    font_va_pats.append((fp, fpat, len(fpat)))
                    fo = m2_ro + (fp - m2_va)
                    ng = struct.unpack(">H", rom[fo:fo+2])[0]
                    cl_va = struct.unpack(">I", rom[fo+0x0C:fo+0x10])[0]
                    fn_va = struct.unpack(">I", rom[fo+0x10:fo+0x14])[0]
                    wt_va = struct.unpack(">I", rom[fo+0x18:fo+0x1C])[0]
                    if m2_va <= cl_va < m2_va + m2_sz:
                        font_va_pats.append((cl_va, 1, (ng + 3) & ~3))
                    if m2_va <= wt_va < m2_va + m2_sz:
                        font_va_pats.append((wt_va, 1, (ng + 3) & ~3))
                    if m2_va <= fn_va < m2_va + m2_sz:
                        # NUL-terminated string
                        k = m2_ro + (fn_va - m2_va)
                        e = k
                        while e < m2_ro + m2_sz and rom[e] != 0:
                            e += 1
                        font_va_pats.append((fn_va, 1, ((e - k + 1) + 3) & ~3))
    # Check __osViContexts / viModeTable if named in symbol_addrs.ld
    for nm in sym_va:
        if nm.startswith("osViMode") and ("Lan" in nm or "Haf" in nm or "Fpn" in nm or "Ntsc" in nm or "Pal" in nm or "Mpal" in nm):
            explicit_blobs[nm] = (80, pat_os_vi_mode())

    all_spans = []  # (ovl_id, va, size, width)
    totals = {1: 0, 2: 0, 4: 0, 8: 0}

    for seg_key, sec_name, ovl_id in SEC_SPECS:
        info = segs[seg_key]
        sec_va = int(info["vma"], 16)
        sec_sz = int(info["size"])
        rom_off = int(info["rom_off"])
        raw = rom[rom_off:rom_off + sec_sz]
        is_rodata = ".rodata" in sec_name
        widths = [0] * sec_sz

        # A. Collect sorted symbol offsets inside this section
        sec_syms = []
        for nm, va in sym_va.items():
            if sec_va <= va < sec_va + sec_sz:
                # Filter out symbols belonging to a DIFFERENT overlay when ovl_id >= 0
                if ovl_id >= 0 and nm.startswith("ovl") and not nm.startswith(f"ovl{ovl_id}_"):
                    continue
                sec_syms.append((va - sec_va, nm))
        sec_syms.sort()

        # B. Apply explicit blobs & mixed-field structs first (highest priority)
        # Note: g_default_display_cfg starts at 0x8002E4D0 (last 16B of .main.text_lib)
        # and continues at 0x8002E4E0 (start of .main.data1) for 56 bytes!
        if sec_name == ".main.data1":
            tail = pat_boot_cfg()[16:]
            for i, w in enumerate(tail):
                if i < sec_sz:
                    widths[i] = w
            # gspF5Rogue RSP ucode data @ 0x8002FC90 (0x100 B, before zlib border @ 0x8002FD90)
            ucd_off = 0x8002FC90 - sec_va
            for k in range(ucd_off, min(sec_sz, ucd_off + 0x100)):
                widths[k] = 1
        if sec_name == ".main.data2":
            for fva, pat, flen in font_va_pats:
                off = fva - sec_va
                if 0 <= off < sec_sz:
                    if isinstance(pat, int):
                        for k in range(off, min(sec_sz, off + flen)):
                            widths[k] = pat
                    else:
                        for i, w in enumerate(pat):
                            if off + i < sec_sz:
                                widths[off + i] = w
        for off, nm in sec_syms:
            if nm in explicit_blobs:
                sz, pat = explicit_blobs[nm]
                if isinstance(pat, int):
                    for k in range(off, min(sec_sz, off + sz)):
                        widths[k] = pat
                else:
                    for i, w in enumerate(pat):
                        if off + i < sec_sz:
                            widths[off + i] = w

        # C. Apply unambiguous C extern symbol widths across each symbol's span
        for idx, (off, nm) in enumerate(sec_syms):
            w = sym_width.get(nm)
            if w is None:
                continue
            next_off = sec_sz
            for j in range(idx + 1, len(sec_syms)):
                if sec_syms[j][0] > off:
                    next_off = sec_syms[j][0]
                    break
            span_len = next_off - off
            # Clamp huge gaps so a single scalar before an unnamed table doesn't clobber the table
            if w == 1 and not (nm.startswith("k_str_") or "buf" in nm.lower() or "table" in nm.lower() or "lut" in nm.lower()):
                # Check if raw bytes look like ASCII or small scalar
                if span_len > 64:
                    span_len = 4
            if w == 2 and span_len > 4096:
                span_len = 2
            if w == 8 and (off & 7) != 0:
                continue
            if w == 4 and (off & 3) != 0:
                continue
            if w == 2 and (off & 1) != 0:
                continue
            # Fill only unassigned bytes (don't overwrite explicit blobs)
            aligned_end = off + (span_len // w) * w
            if all(widths[k] == 0 for k in range(off, aligned_end)):
                for k in range(off, aligned_end):
                    widths[k] = w

        # D. Detect printable NUL-terminated ASCII strings in unassigned bytes
        detect_ascii_strings(raw, widths, is_rodata)

        # E. Fill remaining unassigned bytes: 4-byte aligned runs -> width 4, remainder -> width 1
        i = 0
        while i < sec_sz:
            if widths[i] != 0:
                i += 1
                continue
            if (i & 3) == 0 and i + 4 <= sec_sz and all(widths[i + k] == 0 for k in range(4)):
                for k in range(4):
                    widths[i + k] = 4
                i += 4
            else:
                widths[i] = 1
                i += 1

        # F. Coalesce adjacent identical widths into compact spans
        i = 0
        while i < sec_sz:
            w = widths[i]
            j = i + 1
            while j < sec_sz and widths[j] == w:
                j += 1
            # Ensure span length is a multiple of w
            ln = j - i
            rem = ln % w
            if rem != 0:
                if ln - rem > 0:
                    all_spans.append((ovl_id, sec_va + i, ln - rem, w))
                    totals[w] += ln - rem
                all_spans.append((ovl_id, sec_va + j - rem, rem, 1))
                totals[1] += rem
            else:
                all_spans.append((ovl_id, sec_va + i, ln, w))
                totals[w] += ln
            i = j

    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    with open(a.out, "w") as f:
        f.write("/* GENERATED by pc_port/tools/gen_data_layout.py — DO NOT EDIT.\n")
        f.write(f" * RS64 static data/rodata typed endian spans: {len(all_spans)} spans\n")
        f.write(f" * Bytes: 1B={totals[1]} 2B={totals[2]} 4B={totals[4]} 8B={totals[8]} */\n")
        f.write("#include <stddef.h>\n#include <stdint.h>\n\n")
        f.write("typedef struct {\n"
                "    uint32_t va;\n"
                "    uint32_t size;\n"
                "    uint8_t  width;\n"
                "    int8_t   ovl_id;\n"
                "} pc_data_span_t;\n\n")
        f.write("const pc_data_span_t g_pc_data_layout[] = {\n")
        for oid, va, sz, w in all_spans:
            f.write(f"    {{ 0x{va:08x}u, 0x{sz:x}u, {w}u, {oid} }},\n")
        f.write("};\n")
        f.write(f"const size_t g_pc_data_layout_count = sizeof(g_pc_data_layout) / sizeof(g_pc_data_layout[0]);\n")
    print(f"gen_data_layout (RS64): {len(all_spans)} spans (1B={totals[1]} 2B={totals[2]} 4B={totals[4]} 8B={totals[8]}) -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
