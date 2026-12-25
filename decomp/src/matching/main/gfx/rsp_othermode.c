/* Merged Pure-C TU: main/gfx/rsp_othermode (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

enum RspOthermodeState {
    RSP_OTHERMODE_NORMAL      = 0,
    RSP_OTHERMODE_FOG         = 1,
    RSP_OTHERMODE_FOG_NO_IMRD = 2
};

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct HalCtx {
    u8 pad0[0x29];
    u8 othermode_state;
    u8 pad2a[0x36];
    u8 alt_othermode_en;
} HalCtx;

extern Gfx rsp_othermode_template_words_a[];
extern u8 dl_tex_blend_mode;
extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern HalCtx coldtbl_ptr;
extern u8 tex_state_id_edc;
extern Gfx rsp_othermode_template_words_b[];

extern Gfx *dl_chunk_new(void);

#define DL_CHECK_END(cur) if ((cur) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { (cur)->w0 = 0xB5000000; (cur)->w1 = 0; (cur) = dl_chunk_new(); }
#define EMIT_GFX(cur, hi, lo) { Gfx *_g = (cur)++; _g->w0 = (hi); _g->w1 = (lo); }
Gfx *rsp_othermode_cond_write(Gfx *cur, u32 flags, u32 mode) {
    u32 mask = (dl_tex_blend_mode != 0) ? ~0x2000U : 0xFFFFFFFFU;
    u8 idx = 0;
    if (!(flags & 0x10000)) {
        idx = (coldtbl_ptr.alt_othermode_en != 0) * 8;
    }
    if ((mode & 0x14) == 4) {
        idx |= 4;
    }
    switch (coldtbl_ptr.othermode_state) {
    case RSP_OTHERMODE_FOG:
        idx |= 0x20;
        break;
    case RSP_OTHERMODE_FOG_NO_IMRD:
        idx |= 0x20;
        mask &= ~0x40U;
        break;
    }
    if (flags & 0x20000) {
        idx |= 1;
    }
    if (flags & 0x40000) {
        idx |= 2;
    }
    DL_CHECK_END(cur);
    if ((tex_state_id_edc & 0x7F) == 2) {
        EMIT_GFX(cur, 0xBA001402, 0x00100000);
        idx |= (!(flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) ? 0x18 : 0x10;
    } else {
        EMIT_GFX(cur, 0xBA001402, 0);
    }
    DL_CHECK_END(cur);
    EMIT_GFX(cur, 0xB900031D, mask & (rsp_othermode_template_words_a[idx].w0 | rsp_othermode_template_words_a[idx].w1));
    return cur;
}

Gfx *rsp_othermode_state_write(Gfx *cur, u32 flags, u32 mode) {
    u8 idx = 0;
    if (!(flags & 0x10000)) {
        idx = (coldtbl_ptr.alt_othermode_en != 0) * 8;
    }
    if ((mode & 0x14) == 4) {
        idx |= 4;
    }
    switch (coldtbl_ptr.othermode_state) {
    case RSP_OTHERMODE_FOG:
    case RSP_OTHERMODE_FOG_NO_IMRD:
        idx |= 0x20;
        break;
    }
    if (flags & 0x20000) {
        idx |= 1;
    }
    if (flags & 0x40000) {
        idx |= 2;
    }
    DL_CHECK_END(cur);
    if ((tex_state_id_edc & 0x7F) == 2) {
        EMIT_GFX(cur, 0xBA001402, 0x00100000);
        idx |= (!(flags & 0x10000) && coldtbl_ptr.alt_othermode_en != 0) ? 0x18 : 0x10;
    } else {
        EMIT_GFX(cur, 0xBA001402, 0);
    }
    DL_CHECK_END(cur);
    EMIT_GFX(cur, 0xB900031D, rsp_othermode_template_words_b[idx].w0 | rsp_othermode_template_words_b[idx].w1);
    return cur;
}
