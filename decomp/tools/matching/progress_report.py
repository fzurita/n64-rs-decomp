#!/usr/bin/env python3
"""Print decompilation progress with:
  1. Functions matched (%)
  2. Matched bytes — promoted dw=0 functions only (%)
  3. Matched bytes including WIP non-matched functions (promoted + WIP matching bytes, %)
"""
from __future__ import annotations

import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]

SEC_MAP = [
    ("main_text1", ".main.text1"),
    ("main_text_lib", ".main.text_lib"),
    ("main_text2", ".main.text2"),
    ("main_text3", ".main.text3"),
    ("ovl0_text", ".ovl0.text"),
    ("ovl1_text", ".ovl1.text"),
    ("ovl2_text", ".ovl2.text"),
]

# Known hand-written MIPS ASM counts in text_lib (26 funcs, 5612 B) and text3 (3 funcs, 1536 B)
KNOWN_ASM_SECS = {".main.text_lib", ".main.text3"}


def main() -> None:
    funcs_all = json.loads((ROOT / "config/functions.json").read_text())
    tu_map = json.loads((ROOT / "config/tu_map.json").read_text())
    hard_path = ROOT / "config/hard_functions.json"
    hard_data = json.loads(hard_path.read_text()) if hard_path.exists() else {}

    matched_ranges: dict[str, list[tuple[int, int]]] = {}
    tu_bytes: dict[str, int] = {}
    tu_counts: dict[str, int] = {}
    for t in tu_map["tus"]:
        sec = t["section"]
        s = int(t["text_vma"], 16)
        sz = int(t["text_size"])
        matched_ranges.setdefault(sec, []).append((s, s + sz))
        tu_bytes[sec] = tu_bytes.get(sec, 0) + sz
        tu_counts[sec] = tu_counts.get(sec, 0) + 1

    def is_matched(sec: str, va: int) -> bool:
        return any(s <= va < e for s, e in matched_ranges.get(sec, ()))

    # Catalogued handwritten ASM
    asm_vmas: dict[str, set[int]] = {}
    for item in hard_data.get("handwritten_asm", []):
        asm_vmas.setdefault(item["section"], set()).add(int(item["vaddr"], 16))

    # WIP matched bytes from hard_functions.json (size - 4 * best_dw, clamped to [0, size])
    wip_bytes_by_sec: dict[str, int] = {}
    wip_funcs_by_sec: dict[str, int] = {}
    for item in hard_data.get("hard_functions", []):
        sec = item["section"]
        va = int(item["vaddr"], 16)
        if is_matched(sec, va):
            continue
        sz = int(item.get("size") or 0)
        dw = item.get("best_dw")
        wip_funcs_by_sec[sec] = wip_funcs_by_sec.get(sec, 0) + 1
        if sz > 0 and isinstance(dw, int):
            matched_in_wip = max(0, sz - 4 * dw)
            wip_bytes_by_sec[sec] = wip_bytes_by_sec.get(sec, 0) + matched_in_wip

    print(
        f"{'Segment':14s} | {'Funcs Matched':19s} | {'C Funcs Matched':19s} | "
        f"{'Matched Bytes (dw=0)':24s} | {'Incl. WIP Matched Bytes':24s}"
    )
    print("-" * 114)

    tot_f = tot_m = tot_cf = tot_cm = 0
    tot_b = tot_cb = tot_mb = tot_wip = 0

    for key, sec in SEC_MAP:
        flist = funcs_all[key]
        n_tot = len(flist)
        b_tot = sum(f["size"] for f in flist)
        n_m = 0
        n_asm = 0
        b_asm = 0
        for f in flist:
            va = int(f["vma"], 16)
            if is_matched(sec, va):
                n_m += 1
            elif sec in KNOWN_ASM_SECS or va in asm_vmas.get(sec, ()):
                n_asm += 1
                b_asm += f["size"]
        n_c = n_tot - n_asm
        b_c = b_tot - b_asm
        mb = tu_bytes.get(sec, 0)
        wb = wip_bytes_by_sec.get(sec, 0)
        mb_wip = mb + wb

        print(
            f"{sec:14s} | {n_m:4d}/{n_tot:4d} ({100*n_m/max(1,n_tot):5.1f}%) | "
            f"{n_m:4d}/{n_c:4d} ({100*n_m/max(1,n_c):5.1f}%) | "
            f"{mb:7d}/{b_tot:7d} ({100*mb/b_tot:5.2f}%) | "
            f"{mb_wip:7d}/{b_tot:7d} ({100*mb_wip/b_tot:5.2f}%)"
        )
        tot_f += n_tot
        tot_m += n_m
        tot_cf += n_c
        tot_cm += n_m
        tot_b += b_tot
        tot_cb += b_c
        tot_mb += mb
        tot_wip += wb

    print("-" * 114)
    tot_mb_wip = tot_mb + tot_wip
    print(
        f"{'TOTAL (all)':14s} | {tot_m:4d}/{tot_f:4d} ({100*tot_m/tot_f:5.1f}%) | "
        f"{tot_cm:4d}/{tot_cf:4d} ({100*tot_cm/tot_cf:5.1f}%) | "
        f"{tot_mb:7d}/{tot_b:7d} ({100*tot_mb/tot_b:5.2f}%) | "
        f"{tot_mb_wip:7d}/{tot_b:7d} ({100*tot_mb_wip/tot_b:5.2f}%)"
    )
    print(
        f"{'TOTAL (C only)':14s} | {'':19s} | "
        f"{tot_cm:4d}/{tot_cf:4d} ({100*tot_cm/tot_cf:5.1f}%) | "
        f"{tot_mb:7d}/{tot_cb:7d} ({100*tot_mb/tot_cb:5.2f}%) | "
        f"{tot_mb_wip:7d}/{tot_cb:7d} ({100*tot_mb_wip/tot_cb:5.2f}%)"
    )
    n_wip = sum(wip_funcs_by_sec.values())
    print(
        f"\nSummary: {len(tu_map['tus'])} matched TUs | "
        f"WIP pool: {n_wip} non-matched functions contributing +{tot_wip:,} matched bytes "
        f"({tot_f - tot_cf} catalogued hand-written ASM functions = {tot_b - tot_cb:,} B)"
    )


if __name__ == "__main__":
    main()
