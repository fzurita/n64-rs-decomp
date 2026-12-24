#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u32 addr;
    /* 0x004 */ u32 curAddr;
    /* 0x008 */ u8 pad_08[0x24 - 0x08];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x60 - 0x28];
    /* 0x060 */ u32 id;
    /* 0x064 */ u32 pad_64;
    /* 0x068 */ u16 loop;
    /* 0x06A */ u8 pad_6a[0x1A0 - 0x6A];
} SYNTH_VOICE_RS;

extern u16 sndRand(void);
extern u8 hwIsActive(u32 v);

u8 mcmdLoop(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    if (svoice->loop == 0) {
        if ((u16)(cstep->para[0] >> 16) & 1) {
            svoice->loop = sndRand() % (u16)(cstep->para[1] >> 16);
        } else {
            svoice->loop = (u16)(cstep->para[1] >> 16);
        }
        if (svoice->loop == INVALID_IDX_U16) {
            goto skip;
        }
        ++svoice->loop;
    } else if (svoice->loop == INVALID_IDX_U16) {
        goto skip;
    }
    if (--svoice->loop != 0) {
    skip:
        if (((u8)(cstep->para[0] >> 8) & 1) != 0 && (svoice->cFlags & 0x20000008) == 0x00000008) {
            svoice->loop = 0;
            return 0;
        }
        if (((u8)(cstep->para[0] >> 24) & 1) != 0 && !(svoice->cFlags & 0x20) && !hwIsActive(svoice->id & 0xFF)) {
            svoice->loop = 0;
            return 0;
        }
        svoice->curAddr = (u32)((MSTEP *)svoice->addr + (u16)cstep->para[1]);
    }
    return 0;
}
