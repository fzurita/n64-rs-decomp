#!/usr/bin/env bash
# End-to-end runner for Option B: N64Recomp vs Native C Targeted Function-Level Differential Fuzzer.
# Usage:
#   ./pc_port/tools/recomp_fuzz/run_fuzz.sh [--rom=<rs.z64>] [--ares-rdram=<be.bin> --pc-rdram=<le.bin>]
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
OUT_DIR="${RS_RECOMP_OUT:-$REPO_ROOT/pc_port/build_recomp_fuzz}"
ROM="${RS_ROM:-$REPO_ROOT/Star Wars - Rogue Squadron (USA) (Rev A).z64}"
ARES_RDRAM=""
PC_RDRAM=""

for arg in "$@"; do
    case "$arg" in
        --rom=*) ROM="${arg#*=}" ;;
        --out-dir=*) OUT_DIR="${arg#*=}" ;;
        --ares-rdram=*) ARES_RDRAM="${arg#*=}" ;;
        --pc-rdram=*) PC_RDRAM="${arg#*=}" ;;
    esac
done

if [ ! -f "$OUT_DIR/librecomp_rs.a" ]; then
    python3 "$SCRIPT_DIR/gen_rs_recomp.py" --out-dir "$OUT_DIR" --jobs 3
fi

if [ ! -f "$REPO_ROOT/pc_port/build_stub/libmatched_game.a" ]; then
    echo "ERROR: build pc_port/build_stub first (cmake --build pc_port/build_stub -j3)" >&2
    exit 1
fi

gcc -O2 -no-pie \
    -I"$OUT_DIR" \
    -I"$OUT_DIR/funcs" \
    -I"$REPO_ROOT/pc_port/include" \
    -I"$REPO_ROOT/pc_port/src" \
    -I"$REPO_ROOT/pc_port/src/hle" \
    "$SCRIPT_DIR/rs_recomp_fuzz.c" \
    "$REPO_ROOT/pc_port/build_stub/CMakeFiles/pc_port_boot.dir/src/ovl_fn_aliases.S.o" \
    "$OUT_DIR/librecomp_rs.a" \
    "$REPO_ROOT/pc_port/src/fn_aliases.ld" \
    -Wl,--start-group \
    "$REPO_ROOT/pc_port/build_stub/libmatched_game.a" \
    "$REPO_ROOT/pc_port/build_stub/libpc_gfx.a" \
    "$REPO_ROOT/pc_port/build_stub/libpc_substrate.a" \
    -Wl,--end-group \
    -lm -lpthread \
    -o "$OUT_DIR/rs_recomp_fuzz"

EXTRA_ARGS=()
if [ -n "$ARES_RDRAM" ] && [ -n "$PC_RDRAM" ]; then
    EXTRA_ARGS+=(--ares-rdram="$ARES_RDRAM" --pc-rdram="$PC_RDRAM")
fi

"$OUT_DIR/rs_recomp_fuzz" --flat="$OUT_DIR/rs_flat.bin" --rom="$ROM" "${EXTRA_ARGS[@]}"
