#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x30 - 0x28];
    /* 0x030 */ u32 volume;
    /* 0x034 */ u8 pad_34[0x84 - 0x34];
    /* 0x084 */ s32 envDelta;
    /* 0x088 */ u32 envTarget;
    /* 0x08C */ u8 pad_8c[0xB4 - 0x8C];
    /* 0x0B4 */ u32 envTime;
    /* 0x0B8 */ u8 pad_b8[0x1A0 - 0xB8];
} SYNTH_VOICE_RS;

extern void sndConvertMs(u32 *time);
extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS *svoice);
extern u32 sndConvert2Ms(u32 time);
extern void *dataGetCurve(u16 cid);

static __inline__ u32 _TranslateVolume_n64(u32 volume, u16 curve) {
    u8 *ptr;
    u32 vlow;
    u32 vhigh;
    s32 d;
    if (curve != 0) {
        if ((ptr = (u8 *)dataGetCurve(curve))) {
            vhigh = (volume >> 16) & 0xFFFF;
            vlow = volume & 0xFFFF;
            if (vhigh < 0x7f) {
                d = (ptr[vhigh + 1] - ptr[vhigh]) * vlow;
                volume = ((u32)ptr[vhigh] << 16) + d;
            } else {
                volume = ptr[vhigh] << 16;
            }
        }
    }
    return volume;
}

u8 DoEnvelopeCalculation(SYNTH_VOICE_RS *svoice, MSTEP *cstep, s32 start_vol) {
    u32 tvol;
    s32 mstime;
    u16 curve;
    svoice->envTime = (u16)(cstep->para[1] >> 16);
    if ((u8)(cstep->para[1] >> 8) & 1) {
        sndConvertMs(&svoice->envTime);
    } else {
        sndConvertTicks(&svoice->envTime, svoice);
    }
    mstime = sndConvert2Ms(svoice->envTime);
    if (mstime == 0) {
        mstime = 1;
    }
    tvol = (svoice->volume * (u8)(cstep->para[0] >> 8)) >> 7;
    tvol += (u8)(cstep->para[0] >> 16) << 16;
    if (tvol > 0x7f0000) {
        tvol = 0x7f0000;
    }
    curve = (u8)cstep->para[1];
    curve |= (u8)(cstep->para[0] >> 24) << 8;
    tvol = _TranslateVolume_n64(tvol, curve);
    svoice->envTarget = tvol;
    svoice->envDelta = (s32)(tvol - start_vol) / mstime;
    svoice->volume = start_vol;
    svoice->cFlags |= 0x10000;
    return 0;
}
