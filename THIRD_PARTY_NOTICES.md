# Third-Party Notices & Attributions

This repository does **not** contain any retail N64 ROM images,
compressed/uncompressed game assets, IPL3 binaries, RSP microcode binaries,
raw retail data tables, or proprietary SDK binaries. Users must supply their
own legally obtained retail `.z64` copy (`NRSE`, USA Rev A, `16,777,216 B`,
`MD5: 2e458d7cc355d7918493b0e0362c9a20`).

External tools, upstream dependencies, and patches referenced or downloaded by
the build scripts retain their respective licenses:

| Component | Upstream / Provenance | License | How Used |
|---|---|---|---|
| **GCC 2.8.1 (`mips-nintendo-nu64`)** | `pmret/gcc-papermario` | GPL-2.0 | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling core engine, gameplay, frontend, cutscene, and MusyX TUs. |
| **KMC GCC 2.7.2** | `decompals/mips-gcc-2.7.2` | GPL-2.0 | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling precompiled `zlib` and `libultra` TUs. |
| **IDO 5.3 Static Recomp** | `Emill/ido-static-recomp` | Upstream release license | Installed by `tools/setup_toolchain.sh` / `Dockerfile` for compiling `libultra` 2.0I TUs. |
| **GNU Binutils (MIPS)** | Debian `binutils-mips-linux-gnu` | GPL-3.0 | Standard system MIPS assembler, linker, and objcopy. |
| **rabbitizer** | `Decompollaborate/rabbitizer` | MIT | Python MIPS disassembler used by optional `make disasm` and matching tools. |
| **pyelftools** | `eliben/pyelftools` | Public Domain | ELF inspection for build and verification scripts. |
| **RT64** & `pc_port/patches/rt64_*.patch` | `rt64/rt64` (`d9817c68`) / `fzurita/rt64` (`ijim`) | MIT (with third-party contribs) | Cloned and patched by `pc_port/tools/vendor_rt64.sh` (including `rt64_rogue_gbi.patch` for `gspF5Rogue`) for the source-level PC port renderer. |
| **SDL3** | `libsdl-org/SDL` (`release-3.2.10`) | zlib License | Windowing, input, and audio for `pc_port` and `rs_launcher`. |
| **Dear ImGui** | `ocornut/imgui` (`docking`) | MIT | Front-end UI overlay for `pc_port` and `rs_launcher`. |
| **zlib** (decompiled retail copy) | Jean-loup Gailly & Mark Adler | zlib License | Matched retail C in `decomp/src/matching/main/zlib/`. |
| **IJG libjpeg** (decompiled retail copy) | Independent JPEG Group | IJG License | Matched retail C in `decomp/src/matching/ovl1/libjpeg/f5jpeg.c`. |
