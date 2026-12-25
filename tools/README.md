# `tools/` — Reproducible Matching Toolchain & Kit

This directory contains the reproducible N64 compiler setup scripts, host
patches, and standalone matching utilities shared across `decomp/` and
`pc_port/`:

- **`setup_toolchain.sh`**: Automated installer for the authentic N64 compilers
  (`GCC 2.8.1`, `KMC GCC 2.7.2`, `IDO 5.3`, plus `GCC 2.95.1` host patches).
- **`requirements.txt`**: Python dependencies (`rabbitizer`, `pyelftools`) for
  ROM extraction, disassembly, and ELF/object verification.
- **`compiler_patches/`**: Pure source patches for building historical MIPS
  compilers cleanly on modern x86_64 Linux hosts.
- **`matching_kit/`**: Standalone ROM-agnostic object comparison (`compare_o.py`),
  ROM fingerprinting, and matching utilities.
- **`permuter/`**: Configuration and runner helpers for `decomp-permuter` (the
  upstream checkout itself lives at `tools/permuter/src/` and is gitignored).

## Installing Locally (Debian/Ubuntu)

```bash
python3 -m venv .venv
.venv/bin/pip install -r tools/requirements.txt
bash tools/setup_toolchain.sh ./.toolchain 3
export RS_TOOLCHAIN_DIR="$PWD/.toolchain"
```
