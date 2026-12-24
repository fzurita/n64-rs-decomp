#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x6C - 0x28];
    /* 0x06C */ u32 vibCurTime;
    /* 0x070 */ u32 vibPeriod;
    /* 0x074 */ s32 vibMod;
    /* 0x078 */ s8 vibKeyRange;
    /* 0x079 */ s8 vibCentRange;
    /* 0x07A */ u8 pad_7a[0x1A0 - 0x7A];
} SYNTH_VOICE_RS;

extern void sndConvertMs(u32 *time);
extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS *svoice);

u8 mcmdVibrato(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    u32 time;
    s8 kr;
    s8 cr;
    if ((u8)(cstep->para[0] >> 0x18) & 3) {
        svoice->cFlags |= 0x4000;
    } else {
        svoice->cFlags &= ~0x4000;
    }
    time = (u16)(cstep->para[1] >> 0x10);
    if ((u8)(cstep->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    if (time) {
        svoice->cFlags |= 0x2000;
        svoice->vibPeriod = time;
        kr = (s8)(cstep->para[0] >> 8);
        cr = (s8)(cstep->para[0] >> 16);
        if (kr < 0) {
            if (cr < 0) {
                svoice->vibCentRange = -cr;
            } else {
                svoice->vibCentRange = cr;
            }
            svoice->vibKeyRange = -kr;
            svoice->vibCurTime = svoice->vibPeriod / 2;
        } else {
            if (cr < 0) {
                if (kr == 0) {
                    svoice->vibCentRange = -cr;
                    svoice->vibCurTime = svoice->vibPeriod / 2;
                } else {
                    --kr;
                    svoice->vibCentRange = 100 - cr;
                    svoice->vibCurTime = 0;
                }
            } else {
                svoice->vibCentRange = cr;
                svoice->vibCurTime = 0;
            }
            svoice->vibKeyRange = kr;
        }
    } else {
        svoice->cFlags &= ~0x2000;
    }
    return 0;
}
