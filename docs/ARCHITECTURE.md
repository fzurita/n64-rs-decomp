# Architecture Overview

`n64-rs-decomp` organizes both the matching N64 ROM build (`decomp/`) and the
source-level native PC port (`pc_port/`) around a **single canonical source of
truth**: the 100% byte-exact Pure-C decompilation in `decomp/` and the user's
own legally obtained retail `.z64` ROM (`NRSE`, USA Rev A, `16,777,216 B`,
`MD5: 2e458d7cc355d7918493b0e0362c9a20`).

```
  Retail .z64 (user-supplied, MD5 2e458d7cc355d7918493b0e0362c9a20)
        │
        ▼  make -C decomp extract
  decomp/extracted/  (assets, IPL3, symbolic data & hand-ASM slices — gitignored)
        │
        ▼  make -C decomp verify   (GCC 2.8.1 + KMC 2.7.2 + MIPS ld)
  ├── decomp/build/rs.z64        (16 MiB retail ROM — 0 differing bytes!)
  └── decomp/build/rs_game.elf   (ELF32-BE with all retail symbols)
        │
        ▼
  pc_port/ (Source-Level Native PC Port — RS64)
  • Compiles all 293 decomp C TUs directly to native x86_64
  • Minimal LP64/runtime compatibility overlays + cross-overlay jmp trampolines
  • Sparse 32-bit guest VA mirror (KUSEG 0x40000000 / KSEG0 0x80000000 / KSEG1 0xA0000000)
  • HLE OS/threads/MusyX v1 audio/ASM rewrites + endian-aware asset loaders
  • RT64 renderer + custom gspF5Rogue microcode HLE + SDL3 + Dear ImGui + rs_launcher
```

## Retail Memory Map (`decomp/linker/rs_rom.ld`)

| Segment | Guest VMA | ROM File Offset | Size | Contents |
|---|---|---|---|---|
| N64 Header | — | `0x000000` | `0x40` (64 B) | Big-endian header (`NRSE`, Rev A, entry `0x80000400`) |
| IPL3 Bootcode | `0xA4000040` | `0x000040` | `0xFC0` (4,032 B) | Extracted at build time from user's ROM |
| `.main.boot` | `0x80000400` | `0x001000` | `0x40` (64 B) | Entry stub |
| `.main.rodata1` | `0x80000440` | `0x001040` | `0xE90` (3,728 B) | Core read-only data |
| `.main.text1` | `0x800012D0` | `0x001ED0` | `0x1D910` (121,104 B) | Core engine, graphics/DL renderer, VI/PI/drive I/O |
| `.main.rsp_gfx_ucode` | `0x8001EBE0` | `0x01F7E0` | `0x1FA0` (8,096 B) | Custom `gspF5Rogue` RSP microcode (extracted at build time) |
| `.main.text_lib` | `0x80020B80` | `0x021780` | `0xD960` (55,648 B) | `libultra` 2.0I & `zlib` runtime |
| `.main.data1` | `0x8002E4E0` | `0x02F0E0` | `0x6DB0` (28,080 B) | Main initialized data (part 1) |
| `.main.text2` | `0x80035290` | `0x035E90` | `0x58D60` (363,872 B) | World/terrain, HOB models, actors, fonts, MusyX v1 runtime |
| `.main.rsp_asp_ucode` | `0x8008DFF0` | `0x08EBF0` | `0xF40` (3,904 B) | MusyX v1 RSP audio microcode (extracted at build time) |
| `.main.text3` | `0x8008EF30` | `0x08FB30` | `0x2F70` (12,144 B) | Core speech/audio glue |
| `.main.data2` | `0x80091EA0` | `0x092AA0` | `0x4240` (16,960 B) | Main initialized data (part 2) |
| `.ovl0.*` (Gameplay) | `0x800960E0` | `0x096CE0` | `0x671E0` (422,368 B) | Player craft, AI, enemies, HUD/radar, all 19 mission scripts |
| `.ovl1.*` (Frontend) | `0x800960E0` | `0x0FDEC0` | `0x287A0` (165,792 B) | Title/menus, save slots, Bridge briefing, 3D Hangar, Chapter crawl, `f5jpeg` |
| `.ovl2.*` (Cutscenes) | `0x800960E0` | `0x126660` | `0xB840` (47,168 B) | Opening intro & mission cutscene engine |
| Volume 1 (`data`) | — | `0x131EE0` | ~14.6 MiB | Compressed level, terrain, HOB/HMT, texture, JPEG, and MusyX filesystem |
| Volume 2 (`dbg_font`) | — | `0xFD53A8` | — | Root directory table & debug font archive |

## Zero-Copyright-In-Git Design

`decomp/` stores **zero** retail ROM bytes, game assets, IPL3 binaries, RSP
microcode binaries, raw `.data` word dumps, or retail hand-written assembly
bodies. It commits only:
1. Human-authored Pure-C sources (`decomp/src/matching/**`) and headers (`decomp/include/`).
2. Pure-metadata extraction recipes (`decomp/config/rom_extract_manifest.json`,
   `decomp/config/segments.json`, `decomp/config/asset_codecs.json`, `decomp/config/tu_map.json`)
   containing zero ROM payload bytes.

`make -C decomp extract ROM=...` extracts the IPL3, RSP microcodes, raw data
sections, hand-written ASM islands, and game assets from the user's retail
`.z64` at build time while linking all symbols cleanly into
`decomp/build/rs_game.elf`.
