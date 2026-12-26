#!/usr/bin/env bash
# End-to-end runner for Option A: Headless Ares vs RS64 PC Port Differential Oracle.
# Feeds the exact same deterministic controller CSV to headless Ares (retail ROM)
# and headless pc_port/build_offline/pc_port_boot, then compares BE<->LE normalized
# RAM invariants and rendered frames.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
ROM="${RS_ROM:-$REPO_ROOT/Star Wars - Rogue Squadron (USA) (Rev A).z64}"
PAD_CSV="${RS_PAD_SCRIPT:-$SCRIPT_DIR/scripts/boot_to_mos_eisley.csv}"
OUT_DIR="${RS_ORACLE_OUT:-$REPO_ROOT/pc_port/build_oracle_run}"
SNAPSHOT_SECS="${RS_ORACLE_SECS:-16,65,252,258,265}"
MAX_EMU_SEC="${RS_ORACLE_MAX_SEC:-268}"
ARES_BIN="${RS_ARES_ORACLE:-$OUT_DIR/rs_ares_oracle}"
PC_BIN="$REPO_ROOT/pc_port/build_offline/pc_port_boot"

for arg in "$@"; do
    case "$arg" in
        --rom=*) ROM="${arg#*=}" ;;
        --pad-script=*) PAD_CSV="${arg#*=}" ;;
        --out-dir=*) OUT_DIR="${arg#*=}" ;;
        --seconds=*) SNAPSHOT_SECS="${arg#*=}" ;;
        --max-emu-sec=*) MAX_EMU_SEC="${arg#*=}" ;;
        --ares-bin=*) ARES_BIN="${arg#*=}" ;;
    esac
done

mkdir -p "$OUT_DIR/ares" "$OUT_DIR/pc"
if [ ! -x "$ARES_BIN" ]; then
    echo "[run_oracle] Building rs_ares_oracle -> $ARES_BIN"
    "$SCRIPT_DIR/build_ares_oracle.sh" "$ARES_BIN"
fi

# Prefer Lavapipe software Vulkan for Ares paraLLEl-RDP under WSL2/headless
if [ -z "${VK_ICD_FILENAMES:-}" ] && [ -f /usr/share/vulkan/icd.d/lvp_icd.json ]; then
    export VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json
fi

echo "[run_oracle] Running headless Ares ($MAX_EMU_SEC s emu, snapshots=$SNAPSHOT_SECS)..."
"$ARES_BIN" \
    --rom="$ROM" \
    --out-dir="$OUT_DIR/ares" \
    --pad-script="$PAD_CSV" \
    --target-seconds="$SNAPSHOT_SECS" \
    --dump-rdram-at="$SNAPSHOT_SECS" \
    --max-emu-seconds="$MAX_EMU_SEC"

echo "[run_oracle] Running headless RS64 PC port ($MAX_EMU_SEC s emu, snapshots=$SNAPSHOT_SECS)..."
IJIM_PHYSICS_FPS=30 RS_ORACLE_43=1 RS_VI_USLEEP=3000 \
RS_PAD_SCRIPT_CSV="$PAD_CSV" \
RS_ORACLE_DUMP_DIR="$OUT_DIR/pc" \
RS_ORACLE_DUMP_SECONDS="$SNAPSHOT_SECS" \
RS_ORACLE_MAX_SECONDS="$MAX_EMU_SEC" \
    "$PC_BIN" --rom="$ROM" --seconds=300

python3 "$SCRIPT_DIR/compare_oracle.py" \
    --ares-dir "$OUT_DIR/ares" \
    --pc-dir "$OUT_DIR/pc" \
    --pc-bin "$PC_BIN" \
    --map "$REPO_ROOT/decomp/build/rs_game.map" \
    --json "$OUT_DIR/oracle_report.json"
