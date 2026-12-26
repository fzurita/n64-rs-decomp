#!/usr/bin/env bash
# build_ares_oracle.sh — Compile rs_ares_oracle against an existing headless Ares build.
# Usage:
#   ARES_SRC_DIR=/path/to/ares_src ARES_BUILD_DIR=/path/to/ares_build \
#     bash pc_port/tools/oracle/build_ares_oracle.sh [output_binary]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
ARES_SRC_DIR="${ARES_SRC_DIR:-$HOME/.ijim_runs/bfn_gold_frames/ares_work}"
ARES_BUILD_DIR="${ARES_BUILD_DIR:-$HOME/.ijim_runs/bfn_gold_frames/ares_build}"
OUT_BIN="${1:-$ARES_BUILD_DIR/rs_ares_oracle}"

if [ ! -f "$ARES_BUILD_DIR/ares/libares.a" ]; then
    echo "ERROR: libares.a not found under ARES_BUILD_DIR=$ARES_BUILD_DIR" >&2
    exit 1
fi

echo "[build_ares_oracle] compiling -> $OUT_BIN"
c++ -O3 -DNDEBUG -std=c++20 \
    -fvisibility=hidden -fvisibility-inlines-hidden -fwrapv -fno-strict-aliasing \
    -Wno-unused-result -Wno-stringop-overflow -fno-char8_t -march=native \
    -DBUILD_LOCAL -DBUILD_RELEASE -DCORE_N64 -DMIA_LIBRARY -DPROFILE_PERFORMANCE \
    -DSLJIT_HAVE_CONFIG_POST=1 -DSLJIT_HAVE_CONFIG_PRE=1 -DVULKAN \
    -I"$ARES_BUILD_DIR/headless" \
    -I"$ARES_SRC_DIR" \
    -I"$ARES_SRC_DIR/ares" \
    -I"$ARES_SRC_DIR/thirdparty" \
    -I"$ARES_SRC_DIR/thirdparty/xxhash" \
    -isystem "$ARES_SRC_DIR/nall" \
    "$HERE/ares_oracle_main.cpp" \
    "$ARES_BUILD_DIR/nall/nall/CMakeFiles/nall.dir/main.cpp.o" \
    "$ARES_BUILD_DIR/nall/nall/CMakeFiles/nall.dir/nall.cpp.o" \
    "$ARES_BUILD_DIR/nall/nall/CMakeFiles/nall.dir/sljitAllocator.cpp.o" \
    -o "$OUT_BIN" \
    "$ARES_BUILD_DIR/ares/libares.a" \
    "$ARES_BUILD_DIR/mia/libmia.a" \
    -ldl "$ARES_BUILD_DIR/ares/libares.a" -ldl \
    "$ARES_BUILD_DIR/libco/liblibco.a" \
    "$ARES_BUILD_DIR/thirdparty/tzxfile.a" \
    "$ARES_BUILD_DIR/thirdparty/sljit.a" \
    -lpthread

echo "[build_ares_oracle] OK: $OUT_BIN"
