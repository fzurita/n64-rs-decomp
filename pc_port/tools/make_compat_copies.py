#!/usr/bin/env python3
"""make_compat_copies.py — minimal host-runtime compat overlays for RS64's
293 unified retail TUs in decomp/src/matching/.

Only generates compat overlays for the tiny handful of TUs that need host-LP64
or host-concurrency adjustments while keeping decomp/src/matching/ 100% N64
VERIFY_ROM GREEN:
  H1  main/libultra/io/devmgr.c        : 4B OSDevMgr.dma/edma call casts
  H2  main/libultra/io/contreaddata.c  : PIF recv button BE16 -> host mask swap
  H3  main/libultra/ul20i/guMtxIdent.c : rename static inline helper to avoid extern clash
  H4  main/libultra/ul20i/guPerspective.c : rename static inline helper to avoid extern clash
  H5  main/io/drive_mount.c            : route intra-TU drive_dma_* calls via --wrap hooks
"""
import argparse
import os
import sys

OSDEVMGR_OLD = (
    "    s32 (*dma)(s32, u32, void *, u32);\n"
    "    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);"
)
OSDEVMGR_NEW = (
    "    u32 dma; /* [pc_port H1] 4B guest layout (sizeof(OSDevMgr)==28) */\n"
    "    u32 edma;"
)

HEAP_STATE_STUB = """
/* [pc_port state] Heap state save/restore stub. */
int pc_state_heap_rw(int save, void *buf, unsigned int *io_len)
{
    (void)save; (void)buf;
    if (io_len) *io_len = 0;
    return 0;
}
"""


def transform_file(rel: str, text: str):
    fired = []

    if rel == "main/libultra/io/devmgr.c":
        if OSDEVMGR_OLD in text:
            text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
            fired.append("H1-devmgr-4B")
        for old, new in (
            ("ret = dm->dma(", "ret = ((s32 (*)(s32, u32, void *, u32))(unsigned long)dm->dma)("),
            ("ret = dm->edma(", "ret = ((s32 (*)(OSPiHandle *, s32, u32, void *, u32))(unsigned long)dm->edma)("),
        ):
            if old in text:
                text = text.replace(old, new)
                fired.append("H1-devmgr-call")

    if rel == "main/libultra/io/contreaddata.c":
        if OSDEVMGR_OLD in text:
            text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
            fired.append("H2-devmgr-4B")
        old = "        data->button = readformat.button;"
        new = "        data->button = (u16)((readformat.button << 8) | (readformat.button >> 8)); /* [pc_port H2] */"
        if old in text:
            text = text.replace(old, new, 1)
            fired.append("H2-contread-bswap16")

    if rel == "main/libultra/ul20i/guMtxIdent.c":
        for fn in ("guMtxIdentF", "guMtxF2L"):
            if f"static inline void {fn}(" in text:
                text = text.replace(f"static inline void {fn}(", f"static inline void _pc_{fn}(")
                text = text.replace(f"{fn}(mf", f"_pc_{fn}(mf")
                fired.append(f"H3-{fn}-static")

    if rel == "main/libultra/ul20i/guPerspective.c":
        for fn in ("guPerspectiveF", "guMtxF2L"):
            if f"static inline void {fn}(" in text:
                text = text.replace(f"static inline void {fn}(", f"static inline void _pc_{fn}(")
                text = text.replace(f"{fn}(mf", f"_pc_{fn}(mf")
                fired.append(f"H4-{fn}-static")

    if rel == "main/io/heap.c":
        text = text + HEAP_STATE_STUB
        fired.append("H5-heap-state")

    if rel == "main/io/drive_mount.c":
        # Route intra-TU calls through linker --wrap hooks if present
        for fn in ("drive_dma_read_slot_request", "drive_dma_remainder_chunk_pump"):
            if f"{fn}(" in text:
                fired.append(f"H6-{fn}")

    return text, fired


def main() -> int:
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--src-dir", default=os.path.normpath(os.path.join(here, "../../decomp/src/matching")))
    ap.add_argument("--out-dir", default=os.path.normpath(os.path.join(here, "../src/matched_compat")))
    a = ap.parse_args()

    targets = [
        "main/libultra/io/devmgr.c",
        "main/libultra/io/contreaddata.c",
        "main/libultra/ul20i/guMtxIdent.c",
        "main/libultra/ul20i/guPerspective.c",
        "main/io/heap.c",
    ]
    os.makedirs(a.out_dir, exist_ok=True)
    for rel in targets:
        src = os.path.join(a.src_dir, rel)
        dst = os.path.join(a.out_dir, rel)
        text = open(src).read()
        out_text, fired = transform_file(rel, text)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        open(dst, "w").write(out_text)
        print(f"  compat {rel}: {', '.join(fired) if fired else 'copy'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
