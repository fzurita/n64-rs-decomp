# RS64 (`n64-rs-decomp`)

An unofficial, open-source, 100% byte-exact C decompilation and native
source-level PC port (**RS64**, `pc_port/`) compatible with the USA Rev A N64
ROM of *Star Wars: Rogue Squadron* (`NRSE`, `16,777,216 B`,
`MD5: 2e458d7cc355d7918493b0e0362c9a20`).

> **Legal & Copyright Notice:** This is an unofficial, non-commercial,
> open-source software preservation project and is **not** affiliated with,
> endorsed by, or sponsored by any original game publisher, developer,
> licensor, or hardware manufacturer. All rights belong to their respective
> owners.
>
> This repository and its releases contain **zero** copyrighted retail ROM
> bytes, game assets, IPL3 binaries, RSP microcode binaries, raw ROM data
> tables, or retail hand-written assembly dumps. Every build and runtime loads
> ROM data directly from your own legally obtained retail `.z64` copy
> (`MD5: 2e458d7cc355d7918493b0e0362c9a20`).

---

## Project Pillars

| Directory | What it provides | Verified Output |
|---|---|---|
| [`decomp/`](decomp/README.md) | **100% matching N64 Pure-C decompilation:** all **2,433 / 2,433** C functions reconstructed 1:1 into **293 unified retail `.o` translation units** (`0` raw-integer switch cases, named structs/enums and subsystem headers, LP64-safe `F5_PTR` pointers, `0` asm-hygiene violations). | `rs.z64` (`MD5 2e458d7cc355d7918493b0e0362c9a20`, `0` diff bytes) + `rs_game.elf` (`2,471` functions) |
| [`pc_port/`](pc_port/README.md) | **Source-level native PC port (`RS64`):** compiles the 293 retail C TUs directly to x86_64, sparse 32-bit guest VA mirror, HLE OS/threads/MusyX v1 audio, **RT64** with custom **`gspF5Rogue`** microcode HLE (heightmap terrain, HOB 3D models, billboards, JPEG backdrops), SDL3, Dear ImGui, and GUI launcher (`rs_launcher`). | Linux stub, Linux RT64 offline & interactive, Windows x86_64 (`pc_port_boot.exe` + `rs_launcher.exe`, Vulkan + D3D12) |
| [`tools/`](tools/README.md) | **Reproducible matching toolchain & kit:** automated compiler setup (`setup_toolchain.sh` + `Dockerfile`), compiler host patches, and standalone ROM-agnostic matching tools. | Reproducible on Linux & Docker |
| [`docs/`](docs/ARCHITECTURE.md) | Architecture overview, retail memory map, zero-copyright extraction pipeline, and GCC 2.8.1 matching notes ([`decomp/docs/MATCHING_TRICKS.md`](decomp/docs/MATCHING_TRICKS.md)). | Complete build & engineering reference |

---

## PC Port Showcase

The native source-level PC port (`pc_port/`) compiles the matched C decompilation directly to native x86_64 and renders through **RT64** (`gspF5Rogue` microcode HLE) at HD resolution while keeping `decomp/` 100% byte-exact on N64.

![RS64 PC Port — Level 1 Ambush at Mos Eisley in true 16:9 widescreen at 1280x720 in RT64](docs/images/pc_port_mos_eisley.png)
*Live **Ambush at Mos Eisley** running natively in true 16:9 widescreen at 1280×720 and 60 FPS with extended terrain/object draw distance (~1.65× `zFar`), boosted terrain LOD radii, reduced horizon fog, edge-anchored HUD, 1× player-centered 3D radar, and seamless sky dome.*

| 3D Craft Selection Hangar | Rendezvous on Barkhesh |
| :---: | :---: |
| ![RS64 PC Port — 3D Hangar](docs/images/pc_port_hangar.png) | ![RS64 PC Port — Rendezvous on Barkhesh](docs/images/pc_port_barkhesh.png) |

| Liberation of Gerrard V | Raid on Chandrila |
| :---: | :---: |
| ![RS64 PC Port — Liberation of Gerrard V](docs/images/pc_port_gerrard_v.png) | ![RS64 PC Port — Raid on Chandrila](docs/images/pc_port_chandrila.png) |

| Battle of Calamari | Moff Seerdon's Revenge (Thyferra) |
| :---: | :---: |
| ![RS64 PC Port — Battle of Calamari](docs/images/pc_port_calamari.png) | ![RS64 PC Port — Moff Seerdon's Revenge](docs/images/pc_port_thyferra.png) |

### Key `pc_port` Features

- **Custom `gspF5Rogue` RT64 Graphics HLE (Vulkan & D3D12):** Powered by the unified Factor 5 RT64 fork ([`fzurita/rt64` `f5-pc-port`](https://github.com/fzurita/rt64/tree/f5-pc-port)), supporting Factor 5's `gspF5Rogue` heightmap terrain (`0x05`) with edge LOD stitching & geomorphing, HOB/HMT 3D mesh pipelines (`0xB4`/`0xBF`), distance fog, billboards, software JPEG backdrops, **true 16:9 widescreen with edge-anchored HUD** (`G_EX_ASPECT_ADJUST` + `setTexRectMode`), and **8 MiB Expansion Pak Hi-Res (`400×448` / `512×448` / `640×480`) enabled by default**.
- **Non-Invasive PC Enhancement Patches (`pc_port/patches/decomp/`):** Applied at build time while keeping `decomp/src/` 100% byte-exact on N64:
  - `02_fps60.patch`: 60 FPS smooth gameplay pacing (toggleable back to retail 30 FPS).
  - `03_widescreen.patch`: True 16:9 widescreen frustum/terrain/skybox expansion, 1-pixel viewport scissor clamp fix, left/right-edge HUD anchoring, and right-anchored 3D radar alignment.
  - `04_hd_hud.patch`: Anti-aliased I4 font & HUD combiner fix (`RGB = PRIM, A = TEX0*PRIM`) eliminating dark edge fringes.
  - `05_draw_distance.patch`: Extended terrain & object draw distance (~1.65× `zFar`, `128×128` frustum culling grid), ~1.8× higher terrain LOD detail radii, and reduced distance fog.
- **RS64 MusyX v1 Audio Synthesis HLE:** Native host stereo PCM synthesis for Factor 5's MusyX v1 `VOICE_REC_RS` command stream, output live via SDL3 (`22,050 Hz` stereo) with low-latency preroll buffering.
- **Interactive SDL3 + Dear ImGui Front-End & Launcher (`rs_launcher`):** DPI-aware launcher with ROM picker and MD5 verification (`2e458d7cc355d7918493b0e0362c9a20`); single-window in-game menu bar (`Game`, `States`, `Help`), fullscreen (`F11`), pause (`P`), volume/mute, keyboard + SDL3 gamepad remapping, and persisted settings (`rs_pc.cfg`).
- **Deterministic Scheduler & Persistence:** Deterministic `IJIM_TICK_TOKEN` cooperative scheduler, persistent EEPROM/Controller Pak storage, and save-state hooks.
- **Cross-Platform:** Native Linux builds (stub, offline RT64 capture, and interactive RT64 + `rs_launcher`) plus self-contained Windows x86_64 MinGW cross-builds (`pc_port_boot.exe`, `rs_launcher.exe`).

---

## Prerequisites

You need your own legally obtained big-endian retail `.z64` ROM (`NRSE`, USA Rev A, `16,777,216 B`, `MD5: 2e458d7cc355d7918493b0e0362c9a20`).

Choose **Option A (Docker — recommended, 100% reproducible)** or **Option B (Native Debian/Ubuntu Linux)**:

- **Option A — Docker:** Only `docker` is required on the host. The [`Dockerfile`](Dockerfile) installs the authentic N64 compilers (GCC 2.8.1, KMC GCC 2.7.2, IDO 5.3), `binutils-mips-linux-gnu`, Python (`rabbitizer`, `pyelftools`), CMake, Ninja, GCC, and Vulkan/X11/ALSA/DBus/GTK3 dev headers.
- **Option B — Native Debian/Ubuntu Linux:**
  ```bash
  sudo apt-get update && sudo apt-get install -y \
    bash binutils-mips-linux-gnu bison build-essential cmake curl flex git \
    libasound2-dev libdbus-1-dev libgtk-3-dev libvulkan-dev libx11-dev \
    libxext-dev libxrandr-dev ninja-build patch pkg-config python3-venv texinfo
  python3 -m venv .venv && .venv/bin/pip install -r tools/requirements.txt
  bash tools/setup_toolchain.sh ./.toolchain 3
  export RS_TOOLCHAIN_DIR="$PWD/.toolchain"
  export PATH="$PWD/.venv/bin:$PATH"
  ```
  *(For Linux → Windows x86_64 cross-builds of `pc_port`, also install `sudo apt-get install -y mingw-w64`.)*

---

## Quick Start

### 1. Build the Reproducible Toolchain Container (Option A)

```bash
docker build -t n64-rs-decomp .
```

### 2. Extract ROM Assets & Build a 100% Byte-Exact N64 ROM

```bash
docker run --rm --user "$(id -u):$(id -g)" \
  -v "$PWD":/work \
  -v /path/to/roms:/roms:ro \
  n64-rs-decomp \
  bash -lc '
    cd /work/decomp
    make extract ROM="/roms/rs_usa_reva.z64"
    make -j4 verify ROM="/roms/rs_usa_reva.z64"
    make hygiene
  '
```

This produces:
- `decomp/build/rs_game.elf` (linked MIPS ELF with all retail symbols)
- `decomp/build/rs.z64` (`16,777,216 B`, `MD5 2e458d7cc355d7918493b0e0362c9a20`, `CRC c7f30cfa/ecb0fa36`, `0 differing bytes`, `VERIFY_ROM: GREEN`)

### 3. Build & Run the Source-Level PC Port (`pc_port`)

`pc_port` can build either from `decomp/build/rs_game.elf` or standalone using the committed ROM-free metadata table (`pc_port/src/loader/pc_embedded_meta.c`):

```bash
# A. Fast headless stub build (no GPU required):
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build pc_port/build_stub -j4 --target pc_port_boot
./pc_port/build_stub/pc_port_boot --rom="/path/to/rs_usa_reva.z64" --seconds=30

# B. Interactive RT64 + SDL3 + Dear ImGui build (Linux):
bash pc_port/tools/vendor_rt64.sh
cmake -S pc_port -B pc_port/build_interactive -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j4 --target pc_port_boot rs_launcher
./pc_port/build_interactive/pc_port_boot --rom="/path/to/rs_usa_reva.z64"

# C. Windows x86_64 cross-build from Linux (auto-fetches SDL3 3.2.10, needs mingw-w64):
cmake -S pc_port -B pc_port/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/pc_port/cmake/toolchain-mingw-pcport.cmake" \
  -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j4 --target pc_port_boot rs_launcher
```

See [`pc_port/README.md`](pc_port/README.md) for all build flavors and CLI options.

---

## Documentation

- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) — Repository layout, retail memory map, and zero-copyright ROM extraction architecture
- [`decomp/README.md`](decomp/README.md) — Matching decompilation compiler profiles, build targets, and directory map
- [`pc_port/README.md`](pc_port/README.md) — Source-level PC port architecture, build flavors, CLI flags, and `gspF5Rogue` RT64 patches
- [`tools/README.md`](tools/README.md) — Toolchain setup scripts and matching toolkit
- [`decomp/docs/MATCHING_TRICKS.md`](decomp/docs/MATCHING_TRICKS.md) — Documented GCC matching levers
- [`CONTRIBUTING.md`](CONTRIBUTING.md) — Contribution workflow and hard verification invariants

## License

Original repository code is licensed under the [MIT License](LICENSE). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party upstream toolchains, patches, and libraries.

---

## Legal & Trademark Disclaimer

This is an independent, non-commercial research and preservation project. It is **not** affiliated with, endorsed by, or sponsored by Lucasfilm Ltd., Disney, Electronic Arts, Factor 5, Silicon Graphics, or Nintendo.

*Star Wars*, *Rogue Squadron*, *LucasArts*, *Nintendo*, and *Nintendo 64* are trademarks or registered trademarks of their respective owners.

This repository contains **zero** copyrighted retail ROM bytes, game assets, IPL3 binaries, RSP microcode binaries, raw ROM data tables, or proprietary Nintendo/SGI SDK headers or binaries. Building or running the software requires a legally obtained retail copy of the game provided by the user.
