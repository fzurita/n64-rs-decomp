# Contributing to `n64-rs-decomp`

Contributions are welcome across all areas of the repository:

1. **`decomp/` (N64 Matching Decompilation):**
   - Improving readability, comments, struct typing, or matching any remaining hand-written retail assembly islands.
   - **Hard invariants:**
     - `make -C decomp verify` **must** remain `VERIFY_ROM: GREEN` (`MD5 2e458d7cc355d7918493b0e0362c9a20`, `0` differing bytes).
     - `make -C decomp hygiene` (`asm_hygiene_check.py --strict`) **must** pass with `FAIL=0`.
     - `.venv/bin/python3 decomp/tools/check_all_dw.py` **must** report `ALL 293 TUs: 0 diffs`.
     - **Never** add raw host pointer fields to guest N64 structs (keep guest pointers wrapped in `F5_PTR_CELL(...)` / `F5_PTR(...)` so LP64 `pc_port` stays 100% struct-layout-identical to 32-bit MIPS).
     - Document every `#ifdef PC_PORT` block with both the N64 big-endian/MIPS behavior and the PC host requirement.
     - **Never** commit retail ROM images, extracted assets, IPL3 binaries, RSP microcode binaries, or raw retail `.s` data dumps.

2. **`pc_port/` (Native Source-Level PC Port):**
   - Keep `decomp/src/matching/` 100% byte-exact on N64 whenever adding PC host fixes or enhancements.
   - Submit RT64 changes to the shared [`fzurita/rt64`](https://github.com/fzurita/rt64/tree/f5-pc-port) (`f5-pc-port`) fork and bump the pinned `RT64_SHA` in `pc_port/tools/vendor_rt64.sh`.
   - Test Linux (`build_stub`, `build_offline`, `build_interactive`) and Windows MinGW (`build_win`) builds when modifying host/runtime code.

3. **`tools/` (Toolchain & Matching Kit):**
   - Avoid hardcoding personal host paths (`/home/...`, `/Users/...`, private LAN IPs); use environment variables (`RS_TOOLCHAIN_DIR`, `RS3D_ROOT`) and repo-relative paths.
   - Run the leak & hygiene checks in `.github/workflows/ci.yml` locally before opening a PR.
