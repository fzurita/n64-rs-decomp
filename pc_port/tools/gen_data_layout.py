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
  3. C extern declarations across decomp/src/**/*.c (char/u8/s8 -> 1,
     u16/s16 -> 2, u32/s32/f32/F5_PTR_CELL -> 4, u64/s64/f64 -> 8)
  4. Compiled .rodata string literals (from build/src/**/*.o .rodata strings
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
    r"^\s*extern\s+(?:const\s+)?(?:volatile\s+)?([A-Za-z0-9_\s\*\(\)]+?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*((?:\[[^\]]*\])*)\s*;",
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


def pat_craft_cam_table(count: int):
    # CraftCamEntry (0x3C = 60 B): 4*u16 (8B) + 13*u32/f32 (52B)
    return ([2] * 8 + [4] * 52) * count


def pat_level_configs(count: int):
    # LevelConfig (0x30 = 48 B): u32 (4B) + 4*u16 (8B) + 6*u32 (24B) + 8*u8 (8B) + 2*u16 (4B)
    return ([4] * 4 + [2] * 8 + [4] * 24 + [1] * 8 + [2] * 4) * count


def pat_loop_event_table(count: int):
    # LoopEventEntry (8 B): 4*u8 (4B) + u32/f32 (4B)
    return ([1] * 4 + [4] * 4) * count


def pat_cs_craft_table(count: int):
    # CsCraftInfo (92 B): u8 package[32], u8 name[16], f32 lodDist[3], u8 animFile[24], f32 scale, u32 flags
    return ([1] * 48 + [4] * 12 + [1] * 24 + [4] * 8) * count


def pat_cs_shadow_table(count: int):
    # CsShadowInfo (20 B): u16 pad0, u16 material, f32 width, length, offsetX, offsetZ
    return ([2] * 4 + [4] * 16) * count


def pat_quad_face(count: int):
    # QuadFace (40 B = 0x28): u32 flags, u32 offsets, u32 mat, u16 vtx[4], s16 uv[8], u8 rgba[4]
    return ([4] * 12 + [2] * 24 + [1] * 4) * count


def pat_gallery_entries(count: int):
    # GalleryEntry (36 B): u16 textId, pad[2], ptr picture, 14*u16
    return ([2] * 2 + [1] * 2 + [4] * 4 + [2] * 28) * count


def pat_opt_defs(count: int):
    # OptDef (12 B): u16 offText, u16 onText, u8 global, u8 pad, u16 bit, u16 page, u8 pad, u8 slotMode
    return ([2] * 4 + [1] * 2 + [2] * 4 + [1] * 2) * count


def pat_key_maps(count: int):
    # KeyMap (8 B): u16 f00, u16 idx, s32 key
    return ([2] * 4 + [4] * 4) * count


def pat_engine_defs(count: int):
    # EngineDef (24 B): u16 fx_id, u8 prio, u8 vol, 4*f32, u16 speed_bend, u16 pitch_bend
    return ([2] * 2 + [1] * 2 + [4] * 16 + [2] * 4) * count


def pat_shadow_info(count: int):
    # Convoy/Train/AttackCraft/Vehicle ShadowInfo (28 B): 6*f32, u16 pad18, u16 type
    return ([4] * 24 + [2] * 4) * count


def pat_song_table(count: int):
    # SongTableEntry (6 B): u16 groupId, u16 songId, u8 volume, u8 priority
    return ([2] * 4 + [1] * 2) * count


def pat_trail_defs(count: int):
    # TrailDef (16 B): ptr node, u8 sub, u8 flags, u16 pad6, f32 width, f32 life
    return ([4] * 4 + [1] * 4 + [4] * 8) * count


def pat_trail_params():
    # TrailParams (8 B): u8 count, u8 pad[3], ptr defs
    return [1] * 4 + [4] * 4


def is_printable_ascii(b: int) -> bool:
    return (0x20 <= b <= 0x7E) or b in (0x09, 0x0A, 0x0D)


def is_ieee_float_or_double_prefix(raw: bytes, i: int, j: int) -> bool:
    """Reject 3- or 4-byte NUL-terminated sequences that are actually BE f32/f64 constants
    (e.g. 0x40733333 = 3.8f -> '@s33', 0x3f666666 = 0.9f -> '?fff')."""
    ln = j - i
    if ln not in (3, 4):
        return False
    b0 = raw[i]
    # Common IEEE-754 f32 exponents in game data: ~0.01..10000 -> b0 in 0x3C..0x48 or 0xBC..0xC8
    # Common IEEE-754 f64 exponents: 0x3F..0x41 or 0xBF..0xC1 followed by 4 zero bytes
    if (0x3C <= b0 <= 0x48) or (0xBC <= b0 <= 0xC8):
        # Genuine 3- or 4-char strings are almost always all-alpha/digit/underscore
        s = raw[i:j]
        if not all((0x41 <= c <= 0x5A) or (0x61 <= c <= 0x7A) or (0x30 <= c <= 0x39) or c == 0x5F for c in s):
            return True
    return False


def looks_like_rodata_cstr(raw: bytes, off: int, max_len: int = 256):
    """If raw[off:] is a valid NUL-terminated C string (including Latin-1/format/newlines),
    return its 4-byte-padded byte length; else 0."""
    n = len(raw)
    if off >= n or (off & 3) != 0:
        return 0
    j = off
    ascii_ok = 0
    has_alpha = False
    while j < n and (j - off) < max_len:
        b = raw[j]
        if b == 0:
            break
        if 0x20 <= b <= 0x7E:
            ascii_ok += 1
            if (0x41 <= b <= 0x5A) or (0x61 <= b <= 0x7A) or b == 0x25:
                has_alpha = True
            j += 1
        elif b in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x09, 0x0A, 0x0D, 0x99, 0xA9, 0xAE) or (0xC0 <= b <= 0xFF):
            j += 1
        else:
            return 0
    ln = j - off
    if j >= n or raw[j] != 0 or ln < 3:
        return 0
    if not has_alpha or ascii_ok * 10 < ln * 7:
        return 0
    if is_ieee_float_or_double_prefix(raw, off, j):
        return 0
    end = j + 1
    while end < n and (end & 3) != 0 and raw[end] == 0:
        end += 1
    return end - off


def detect_ascii_strings(raw: bytes, widths: list, is_rodata: bool):
    """Mark 4-byte-aligned NUL-terminated printable ASCII C strings as width=1."""
    n = len(raw)
    i = 0
    min_len = 3 if is_rodata else 4
    while i < n:
        if (i & 3) == 0 and widths[i] == 0 and is_printable_ascii(raw[i]):
            j = i
            while j < n and is_printable_ascii(raw[j]):
                j += 1
            ln = j - i
            # Also detect 3-char all-lowercase/digit/underscore strings (e.g. "sky", "t16", "tpt", "a_b")
            # in .data/.rodata since they can never collide with IEEE-754 floats (0x3C..0x48 / 0xBC..0xC8).
            is_short_ident = (
                ln == 3
                and all((0x61 <= c <= 0x7A) or (0x30 <= c <= 0x39) or c == 0x5F for c in raw[i:j])
            )
            if j < n and raw[j] == 0 and (ln >= min_len or is_short_ident) and not is_ieee_float_or_double_prefix(raw, i, j):
                s = raw[i:j]
                has_alpha = any((0x41 <= c <= 0x5A) or (0x61 <= c <= 0x7A) or c == 0x25 for c in s)
                end = j + 1
                while end < n and (end & 3) != 0 and raw[end] == 0:
                    end += 1
                if has_alpha and all(widths[k] == 0 for k in range(i, end)):
                    for k in range(i, end):
                        widths[k] = 1
                i = (end + 3) & ~3
                continue
        i += 4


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
        here, "../../decomp/src")))
    ap.add_argument("--tu-map", default=os.path.normpath(os.path.join(
        here, "../../decomp/config/tu_map.json")))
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

    # 1b. Load guest function VAs from pc_embedded_meta.c (or build_stub/pc_embedded_elf.c)
    #     for fnptr locking & build-time assertion.
    fn_vas_by_ovl = {-1: set(), 0: set(), 1: set(), 2: set()}
    meta_cands = [
        os.path.normpath(os.path.join(here, "../src/loader/pc_embedded_meta.c")),
        os.path.normpath(os.path.join(here, "../build_stub/pc_embedded_elf.c")),
    ]
    for mp in meta_cands:
        if os.path.isfile(mp):
            mtxt = open(mp, errors="ignore").read()
            for fm in re.finditer(r'\{\s*0x([0-9a-fA-F]+)u,\s*(-?\d+),\s*"[^"]+"\s*\}', mtxt):
                fn_vas_by_ovl[int(fm.group(2))].add(int(fm.group(1), 16))
            break
    all_sym_vas = {va for va in sym_va.values() if 0x80000400 <= va < 0x80400000}

    # 2. Scan extern scalar/array types per overlay domain (main=-1, ovl0=0, ovl1=1, ovl2=2)
    #    so overlay symbols sharing the 0x80096190+ VRAM window never pollute each other.
    src_ovl_map = {}
    if os.path.isfile(a.tu_map):
        for tu in json.load(open(a.tu_map)).get("tus", []):
            sec = tu.get("section", "")
            oid = 0 if sec.startswith(".ovl0.") else (1 if sec.startswith(".ovl1.") else (2 if sec.startswith(".ovl2.") else -1))
            src_rel = tu.get("src", "")
            if src_rel.startswith("src/"):
                src_rel = src_rel[len("src/"):]
            src_ovl_map[src_rel] = oid
    sym_width_votes_by_ovl = {-1: {}, 0: {}, 1: {}, 2: {}}
    sym_is_ptr_by_ovl = {-1: set(), 0: set(), 1: set(), 2: set()}
    sym_owner_ovls = {}
    for cpath in sorted(
        glob.glob(os.path.join(a.src_dir, "**/*.c"), recursive=True)
        + glob.glob(os.path.join(os.path.dirname(a.src_dir), "include/*.h"))
    ):
        rel = os.path.relpath(cpath, a.src_dir).replace("\\", "/")
        c_ovl = src_ovl_map.get(rel, -1)
        txt = open(cpath, errors="ignore").read()
        for m in EXT_RE.finditer(txt):
            ty, nm, arr = m.group(1), m.group(2), m.group(3)
            sym_owner_ovls.setdefault(nm, set()).add(c_ovl)
            if "F5_PTR_CELL" in ty or "F5_FPTR_CELL" in ty or "*" in ty:
                sym_is_ptr_by_ovl[c_ovl].add(nm)
            w = classify_c_type_width(ty)
            if w is not None:
                sym_width_votes_by_ovl[c_ovl].setdefault(nm, set()).add(w)

    def resolve_sym_width(nm: str, ovl_id: int):
        # Explicit pointer variables (F5_PTR_CELL / T *) are ALWAYS 4-byte pointers,
        # even if named *_name (e.g. cut_scene_camera_name).
        if ovl_id == -1:
            if any(nm in s for s in sym_is_ptr_by_ovl.values()):
                return 4
        else:
            if nm in sym_is_ptr_by_ovl[ovl_id] or nm in sym_is_ptr_by_ovl[-1]:
                return 4
        if nm.startswith("k_str_") or nm.endswith("_str") or nm.endswith("_name"):
            return 1
        votes = set()
        if ovl_id == -1:
            for d in sym_width_votes_by_ovl.values():
                votes |= d.get(nm, set())
        else:
            votes |= sym_width_votes_by_ovl[ovl_id].get(nm, set())
            if not votes:
                votes |= sym_width_votes_by_ovl[-1].get(nm, set())
        if len(votes) == 1:
            return next(iter(votes))
        if 1 in votes and ("str" in nm.lower() or "name" in nm.lower()):
            return 1
        return None

    # Explicit known RS64 raw blobs & mixed structs (by symbol name -> (size, pattern_or_width))
    explicit_blobs = {
        "msx_hw_ucode": (0x20, 1),           # 6-insn MIPS dcache helper @ 0x80095030 (before snd_pitch_float_table @ 0x80095050)
        "msx_hw_ucode_data": (0x230, 1),     # RSP audio microcode data @ 0x80095EA0..0x800960D0 (raw BE bytes!)
        "snd_pitch_float_table": (0x200, 4),       # 128x f32 upward semitone pitch ratios @ 0x80095050
        "snd_pitch_float_table_first": (0x200, 4), # 128x f32 downward semitone pitch ratios @ 0x80095250
        "msx_hw_pitch_tab": (0x204, 4),            # 129x f32 volume attenuation curve @ 0x80095450
        "audio_pan_gain_lookup_table": (0x0C, 4),  # 3x f32 pan gain curve (0.0, 0.7079, 1.0) @ 0x80095654
        "last_rnd": (4, 4),                        # s32 MusyX RNG state @ 0x80095670
        "sndSintab": (0x800, 2),                   # 1024x s16 MusyX sine lookup table @ 0x80095674
        "msx_kf": (0x1A, 2),                       # 13x u16 MusyX key-fraction detune table @ 0x80095E80
        "vi_display_mode_tables": (80, pat_os_vi_mode()),
        "g_vi_boot_blank_mode_pal": (80, pat_os_vi_mode()),
        "g_vi_boot_blank_mode_mpal": (80, pat_os_vi_mode()),
        "g_default_display_cfg": (len(pat_boot_cfg()), pat_boot_cfg()),
        "g_FrontendScreenModes": (len(pat_screen_modes(11)), pat_screen_modes(11)),
        "k_CsMemCfgTable": (3 * 20 * 8, 2),
        "g_craft_cam_table_xwing": (len(pat_craft_cam_table(24)), pat_craft_cam_table(24)),
        "k_level_configs": (len(pat_level_configs(21)), pat_level_configs(21)),
        "g_HudSecLvColour": (0x48, 1),       # HUD RGBA8 color palettes (0x800fb8d4..0x800fb91c)
        "g_player_atst_cam_cfg": (len(pat_craft_cam_table(6)), pat_craft_cam_table(6)),
        "g_AiProbeLists": (0x10, 1),
        "g_LoopEventTable": (len(pat_loop_event_table(10)), pat_loop_event_table(10)),
        "g_jpeg_zigzag_order": (0x40, 1),    # ovl1 64-byte JPEG zigzag table (0x80096da0)
        "g_HangarWeaponLineSlot": (0x18, 1), # ovl1 byte slots + 4x Bridge RGBA8 colors (0x800bda28..0x800bda40, before s32 g_BridgeVoice)
        "g_TitleBlack": (0x30, 1),           # ovl1 12x RGBA8 title colors (0x800bdc60..0x800bdc90)
        "k_subtitle_text_color": (4, 1),     # RgbaColor u8[4] (0x80031ec0)
        "k_font_default_material": (36, [2] * 4 + [4] * 16 + [1] * 16), # HalMaterialDef (0x80034c0c)
        "k_shadow_quad_template": (len(pat_quad_face(4)), pat_quad_face(4)),
        "k_sfx_glow_colors": (76, 1),        # 19x Col4 u8[4] (0x80093d38)
        "g_FxGlyphOffset": (24, 2),          # 6x Offset2 {s16 x, s16 y} (0x80094170)
        "k_CsSongMapTable": (376, 2),        # ovl2 94x Pair16 {u16 key, u16 val} (0x800a0794)
        "g_CsCraftTable": (len(pat_cs_craft_table(32)), pat_cs_craft_table(32)),
        "g_CsShadowTable": (len(pat_cs_shadow_table(32)), pat_cs_shadow_table(32)),
        "g_HangarShadowPolyTemplate": (len(pat_quad_face(4)), pat_quad_face(4)),
        "g_TitleBiographyDefs": (len(pat_gallery_entries(6)), pat_gallery_entries(6)),
        "g_TitleMenuOptionDefs": (len(pat_opt_defs(7)), pat_opt_defs(7)),
        "g_TitleControlButtonIds": (len(pat_key_maps(14)), pat_key_maps(14)),
        "g_JukeboxSongGroups": (376, 2),     # ovl1 94x SongGroup {u16 song, u16 group} (0x800be420)
        "g_EngineSoundDefs": (len(pat_engine_defs(18)), pat_engine_defs(18)),
        "g_LevelGoalSpeech": (0x54, 1),      # ovl0 u8[21][4] level goal speech IDs (0x800fb970..0x800fb9c4)
        "g_hud_menu_main": (0x50, 2),        # ovl0 HudMenuItem {u16 flags, s16 text, s16 arg}
        "g_hud_menu_options": (0x44, 2),     # ovl0 HudMenuItem
        "g_HudMenuAudio": (0x84, 2),         # ovl0 HudMenuItem
        "g_hud_menu_confirm": (0x38, 2),     # ovl0 HudMenuItem
        "g_ConvoyShadow": (len(pat_shadow_info(3)), pat_shadow_info(3)),
        "g_TrainShadow": (len(pat_shadow_info(5)), pat_shadow_info(5)),
        "g_AttackCraftShadow": (len(pat_shadow_info(2)), pat_shadow_info(2)),
        "g_VehicleShadowDefs": (len(pat_shadow_info(5)), pat_shadow_info(5)),
        "g_songTable": (len(pat_song_table(50)), pat_song_table(50)),
        "kLockMarkerAnchor": (12, 1),        # ovl0 6x MarkerAnchor {u8 ax, u8 ay} (0x800fcfe0)
        "g_TrailBoostColour": (4, 1),        # ovl0 Rgba8 boost contrail color (0x800fd100)
        "g_TrailColoursA": (16, 1),          # ovl0 4x Rgba8 thruster boost trail colors (0x800fd104)
        "g_TrailColoursB": (16, 1),          # ovl0 4x Rgba8 S-foil/afterburner trail colors (0x800fd114)
        "g_TrailGlowTuning": (9 * 36, 4),    # ovl0 9x TrailGlowTuning (9x f32 each, 0x800fd124..0x800fd268)
        "g_speeder_trail_params": (8, pat_trail_params()),
        "g_xwing_trail_params": (8, pat_trail_params()),
        "g_awing_trail_params": (8, pat_trail_params()),
        "g_ywing_trail_params": (8, pat_trail_params()),
        "g_vwing_trail_params": (8, pat_trail_params()),
        "g_falcon_trail_params": (8, pat_trail_params()),
        "g_interceptor_trail_params": (8, pat_trail_params()),
        "g_t16_trail_params": (8, pat_trail_params()),
        "g_koelsch_trail_params": (8, pat_trail_params()),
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

        # A. Collect sorted symbol offsets inside this section (respecting overlay ownership)
        sec_syms = []
        for nm, va in sym_va.items():
            if sec_va <= va < sec_va + sec_sz:
                if ovl_id >= 0:
                    if nm.startswith("ovl") and not nm.startswith(f"ovl{ovl_id}_"):
                        continue
                    owners = sym_owner_ovls.get(nm)
                    if owners and (ovl_id not in owners) and (-1 not in owners):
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
            # 0x80091ea0..0x80091f30: 4x u16[18] default controller binding tables
            # (mode1 @ 0x80091ea0, mode2 @ 0x80091ec4, mode0 @ 0x80091ee8, mode3 @ 0x80091f0c)
            # referenced by g_CtrlDefaultBindings[0..3] (ovl0) and g_TitleControlSchemes[0..3] (ovl1).
            ctrl_off = 0x80091ea0 - sec_va
            for k in range(ctrl_off, min(sec_sz, ctrl_off + 0x90)):
                widths[k] = 2
            # 0x80091fc0..0x800926c8: 5 craft x 6 CraftCamEntry (0x3C B each) presets
            # immediately preceding g_craft_cam_table_xwing @ 0x800926c8 (crafts 5..8).
            cam_off = 0x80091fc0 - sec_va
            cam_pat = pat_craft_cam_table(30)
            for i, w in enumerate(cam_pat):
                if cam_off + i < sec_sz:
                    widths[cam_off + i] = w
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
        if sec_name == ".ovl0.data":
            # Stamp every craft's TrailDef[count] array referenced by g_*_trail_params
            for tnm in (
                "g_speeder_trail_params",
                "g_xwing_trail_params",
                "g_awing_trail_params",
                "g_ywing_trail_params",
                "g_vwing_trail_params",
                "g_falcon_trail_params",
                "g_interceptor_trail_params",
                "g_t16_trail_params",
                "g_koelsch_trail_params",
            ):
                tva = sym_va.get(tnm)
                if tva is not None and sec_va <= tva < sec_va + sec_sz - 7:
                    toff = tva - sec_va
                    cnt = raw[toff]
                    defs_va = struct.unpack(">I", raw[toff + 4 : toff + 8])[0]
                    if cnt > 0 and sec_va <= defs_va < sec_va + sec_sz:
                        doff = defs_va - sec_va
                        dpat = pat_trail_defs(cnt)
                        for i, w in enumerate(dpat):
                            if doff + i < sec_sz:
                                widths[doff + i] = w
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
        # Track bytes stamped by explicit raw blobs so pointer assertions skip ucode/bitmaps.
        raw_blob_mask = [w == 1 for w in widths]
        for idx, (off, nm) in enumerate(sec_syms):
            w = resolve_sym_width(nm, ovl_id)
            if w is None:
                continue
            next_off = sec_sz
            for j in range(idx + 1, len(sec_syms)):
                cand_off = sec_syms[j][0]
                if cand_off > off:
                    # Do not let a sub-word alias at off+1..off+3 (e.g. g_CsMusicFadeLo at +2)
                    # truncate a 4-byte aligned u32/s32/f32 symbol (g_CsMusicFade at +0)!
                    if w == 4 and (off & 3) == 0 and cand_off < off + 4:
                        continue
                    next_off = cand_off
                    break
            span_len = next_off - off
            # In .rodata, an extern s32/u32 pointing to a NUL-terminated ASCII string
            # (e.g. k_gerrardv_cut_camera = "Cut_Camera") must stay 1B, not 4B-swapped!
            if is_rodata and w == 4:
                slen = looks_like_rodata_cstr(raw, off, min(span_len, 256))
                if slen > 0 and all(widths[k] == 0 for k in range(off, off + slen)):
                    for k in range(off, off + slen):
                        widths[k] = 1
                    continue
            # Clamp NUL-terminated string symbols (k_str_*, *_str, *_name) strictly to the
            # NUL-terminated string length (4B padded) so they NEVER smear over adjacent
            # unnamed structs or pointer tables (e.g. HalTexInfo after k_str_font_placeholder)!
            if w == 1 and (nm.startswith("k_str_") or nm.endswith("_str") or nm.endswith("_name")):
                if off < sec_sz and is_printable_ascii(raw[off]):
                    k_end = off
                    lim_end = min(sec_sz, off + span_len)
                    while k_end < lim_end and raw[k_end] != 0:
                        k_end += 1
                    if k_end < lim_end and raw[k_end] == 0:
                        k_end += 1
                        while k_end < lim_end and (k_end & 3) != 0 and raw[k_end] == 0:
                            k_end += 1
                        span_len = k_end - off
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

        # C2. Pointer-table string detection (BFN64 df8d1f6): scan 4-byte pointers in
        #     data/rodata sections of this overlay/main pointing into this section; if the
        #     target is a NUL-terminated string (including symbols/newlines/Latin-1), mark 1B.
        for p_key, _, p_oid in SEC_SPECS:
            if p_oid != ovl_id and not (ovl_id == -1 and p_oid >= 0):
                continue
            p_info = segs[p_key]
            p_raw = rom[int(p_info["rom_off"]):int(p_info["rom_off"]) + int(p_info["size"])]
            for po in range(0, len(p_raw) - 3, 4):
                target = struct.unpack(">I", p_raw[po:po + 4])[0]
                if sec_va <= target < sec_va + sec_sz and (target & 3) == 0:
                    toff = target - sec_va
                    if widths[toff] != 0:
                        continue
                    j = toff
                    ascii_ok = 0
                    while j < sec_sz and (j - toff) < 512:
                        b = raw[j]
                        if b == 0:
                            break
                        if 0x20 <= b <= 0x7E:
                            ascii_ok += 1
                            j += 1
                        elif b in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x09, 0x0A, 0x0D, 0x99, 0xA9, 0xAE) or (0xC0 <= b <= 0xFF):
                            j += 1
                        else:
                            j = -1
                            break
                    if j > toff and j < sec_sz and raw[j] == 0:
                        ln = j - toff
                        b0 = raw[toff]
                        # For 1-char pointer-table strings (e.g. "r", " ", "-", "\n"), accept any
                        # printable ASCII outside the common IEEE-754 f32 exponent range 0x3C..0x48
                        # (so a pointer to float 0.5f=0x3f000000 or 2.0f=0x40000000 is never misclassified).
                        is_one_char_str = (
                            ln == 1
                            and (b0 == 0x0A or (0x20 <= b0 <= 0x7E and not (0x3C <= b0 <= 0x48)))
                        )
                        if (ln >= 2 and ascii_ok * 10 >= ln * 7 and not is_ieee_float_or_double_prefix(raw, toff, j)) or is_one_char_str:
                            end = j + 1
                            while end < sec_sz and (end & 3) != 0 and raw[end] == 0:
                                end += 1
                            if all(widths[k] == 0 for k in range(toff, end)):
                                for k in range(toff, end):
                                    widths[k] = 1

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

        # E2. Lock every 4-byte aligned guest function pointer word (outside explicit raw blobs)
        #     to width 4 and enforce a hard build-time assertion that ZERO fnptr / symbol-pointer
        #     words fall inside any width != 4 span.
        valid_fns = set(fn_vas_by_ovl[-1])
        if ovl_id >= 0:
            valid_fns |= fn_vas_by_ovl[ovl_id]
        bad_ptrs = []
        for off in range(0, sec_sz - 3, 4):
            if any(raw_blob_mask[off + k] for k in range(4)):
                continue
            wset = {widths[off + k] for k in range(4)}
            if wset == {4}:
                continue
            word = struct.unpack_from(">I", raw, off)[0]
            if word in valid_fns:
                bad_ptrs.append(("fnptr", sec_name, sec_va + off, word, sorted(wset)))
            elif word in all_sym_vas:
                bad_ptrs.append(("symptr", sec_name, sec_va + off, word, sorted(wset)))
        if bad_ptrs:
            for kind, sn, pva, tgt, ws in bad_ptrs:
                print(f"ERROR: {kind} in {sn} @ 0x{pva:08x} -> 0x{tgt:08x} has width != 4 ({ws})", file=sys.stderr)
            raise SystemExit(f"gen_data_layout assertion failed: {len(bad_ptrs)} pointer word(s) in width != 4 span")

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
