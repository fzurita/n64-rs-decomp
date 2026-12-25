/* Merged Pure-C TU: main/text1/tu_8001dbe0 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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

extern Gfx D_8002f870[];
extern u8 D_80105f98;
extern Gfx *D_80107fc4;
extern HalCtx D_8010c430;
extern u8 D_8010c500;
extern Gfx D_8002fa70[];

extern Gfx *dl_chunk_new(void);

#define DL_CHECK_END(cur) if ((cur) >= D_80107fc4) { (cur)->w0 = 0xB5000000; (cur)->w1 = 0; (cur) = dl_chunk_new(); }
#define EMIT_GFX(cur, hi, lo) { Gfx *_g = (cur)++; _g->w0 = (hi); _g->w1 = (lo); }
Gfx *rsp_othermode_cond_write(Gfx *cur, u32 flags, u32 mode) {
    u32 mask = (D_80105f98 != 0) ? ~0x2000U : 0xFFFFFFFFU;
    u8 idx = 0;
    if (!(flags & 0x10000)) {
        idx = (D_8010c430.alt_othermode_en != 0) * 8;
    }
    if ((mode & 0x14) == 4) {
        idx |= 4;
    }
    switch (D_8010c430.othermode_state) {
    case 1:
        idx |= 0x20;
        break;
    case 2:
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
    if ((D_8010c500 & 0x7F) == 2) {
        EMIT_GFX(cur, 0xBA001402, 0x00100000);
        idx |= (!(flags & 0x10000) && D_8010c430.alt_othermode_en != 0) ? 0x18 : 0x10;
    } else {
        EMIT_GFX(cur, 0xBA001402, 0);
    }
    DL_CHECK_END(cur);
    EMIT_GFX(cur, 0xB900031D, mask & (D_8002f870[idx].w0 | D_8002f870[idx].w1));
    return cur;
}

Gfx *rsp_othermode_state_write(Gfx *cur, u32 flags, u32 mode) {
    u8 idx = 0;
    if (!(flags & 0x10000)) {
        idx = (D_8010c430.alt_othermode_en != 0) * 8;
    }
    if ((mode & 0x14) == 4) {
        idx |= 4;
    }
    switch (D_8010c430.othermode_state) {
    case 1:
    case 2:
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
    if ((D_8010c500 & 0x7F) == 2) {
        EMIT_GFX(cur, 0xBA001402, 0x00100000);
        idx |= (!(flags & 0x10000) && D_8010c430.alt_othermode_en != 0) ? 0x18 : 0x10;
    } else {
        EMIT_GFX(cur, 0xBA001402, 0);
    }
    DL_CHECK_END(cur);
    EMIT_GFX(cur, 0xB900031D, D_8002fa70[idx].w0 | D_8002fa70[idx].w1);
    return cur;
}
