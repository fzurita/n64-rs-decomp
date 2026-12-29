# `decomp/` — 100% Byte-Exact N64 Pure-C Decompilation

This directory contains the complete matching Pure-C decompilation of the USA
Rev A N64 ROM of *Star Wars: Rogue Squadron* (`NRSE`, `16,777,216 B`,
`MD5: 2e458d7cc355d7918493b0e0362c9a20`):

- **2,433 / 2,433** C functions matched **100% byte-exact** across `main`, `ovl0` (gameplay), `ovl1` (frontend/briefing/hangar/crawl), and `ovl2` (cutscenes)
- Reconstructed **1:1 into 293 unified retail `.o` translation units**
- **3 authentic retail compilers**, locked to **6 build profiles** (`decomp/config/tu_map.json`):
  1. **GCC 2.8.1 (`mips-nintendo-nu64`)**: `gcc281_o2_nofix4300_asn64` (196 TUs), `gcc281_o2_asn64` (78 TUs), `gcc281_o3_asn64` (7 TUs), `gcc281_o2_uchar_asn64` (2 TUs) — core engine, gameplay, frontend, cutscenes, MusyX v1, `libjpeg`, and most `libultra`.
  2. **KMC GCC 2.7.2**: `kmc_o3_asn64` (8 TUs), `kmc_o2_r4k_g32_asn64` (2 TUs) — precompiled `zlib` and selected `libultra` TUs.
  3. **IDO 5.3**: available in toolchain for reference/SDK matching.
- **0 raw-integer `case` labels** across all `switch` statements
- **0 `asm_hygiene_check.py --strict` failures** (`FAIL=0`, `legacy-baselined=0`)
- **0 copyrighted retail bytes in git:** IPL3, RSP graphics & audio microcode (`0x8001ebe0`, `0x8008dff0`), raw `.data`/`.rodata` tables, retail hand-written ASM islands, and compressed Volume 1 & Volume 2 assets are all extracted at build time from your own legally obtained retail `.z64`.

## Build & Verify

```bash
# 1. Extract assets, IPL3, and symbolic ROM data/ASM modules from your retail .z64:
make extract ROM="/path/to/rs_usa_reva.z64"

# 2. Compile all 293 matched C TUs + extracted modules, link ELF, pack 16 MiB ROM, verify MD5 & byte diff:
make -j4 verify ROM="/path/to/rs_usa_reva.z64"

# 3. Verify strict Pure-C hygiene (no inline asm workarounds in matched C):
make hygiene

# 4. Verify every single TU matches byte-for-byte (0 diffs across all 293 TUs):
../.venv/bin/python3 tools/check_all_dw.py
```

## Directory Layout

| Path | Description |
|---|---|
| `src/` | 293 unified retail C translation units organized by subsystem (`ai/`, `audio/`, `camera/`, `craft/`, `cutscenes/`, `frontend/`, `fx/`, `gfx/`, `hud/`, `io/`, `levels/`, `libjpeg/`, `libultra/`, `math/`, `musyx/`, `objects/`, `sys/`, `ui/`, `weapons/`, `world/`, `zlib/`) |
| `include/` | Shared C89 struct, enum, and function headers (LP64-safe via `F5_PTR_CELL`/`F5_PTR` macros in `types.h`) |
| `linker/` | `rs_rom.ld` (Main + 3 Overlays at `0x800960e0`) and `symbol_addrs.ld` |
| `config/` | Pure-metadata build recipes (`rom_extract_manifest.json`, `segments.json`, `tu_map.json`, `asset_codecs.json`, `functions.json`) — zero ROM bytes |
| `tools/` | Build & verification scripts (`gen_build.py`, `extract_assets.py`, `pack_rom.py`, `sn64_cc_wrap.py`, `asm_hygiene_check.py`, `check_all_dw.py`, `romforge/`); historical matching scripts live in `tools/matching/` |
| `docs/` | `MATCHING_TRICKS.md` (GCC Pure-C matching levers) |
| `extracted/` | *(gitignored)* Populated by `make extract` from the user's retail `.z64` |
| `build/` | *(gitignored)* Built `.o` objects, `rs_game.elf`, and verified 16 MiB `rs.z64` |
