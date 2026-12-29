/* Merged Pure-C TU: main/io/overlay_dma (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 a[8];
    F5_PTR_CELL(void) b[8];
    s32 c[8];
    s32 count;
    F5_PTR_CELL(void) buf;
    s32 buf_len;
} OverlayDmaDesc;

extern s32 g_overlay_dma_active;

extern void drive_dma_slot_request_then_remainder_pump(u32, void *, u32);
extern void mem_fill_byte_fast(void *, s32, s32);

u8 overlay_dma_init(void) {
    g_overlay_dma_active = 1;
    return 1;
}

s32 overlay_dma_shutdown(void) {
    g_overlay_dma_active = 0;
    return 1;
}

s32 overlay_dma_load(OverlayDmaDesc *desc) {
    s32 i;
    for (i = 0; i < desc->count; i++) {
        drive_dma_slot_request_then_remainder_pump(desc->a[i], F5_PTR_GET(desc->b[i], void), desc->c[i]);
    }
    if (F5_PTR_GET(desc->buf, void) != NULL) {
        mem_fill_byte_fast(F5_PTR_GET(desc->buf, void), 0, desc->buf_len);
    }
    return 1;
}
