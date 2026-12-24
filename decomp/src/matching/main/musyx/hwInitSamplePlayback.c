#include "musyx_types.h"

typedef struct HW_VOICE_RS {
    u8 active;
    u8 keyOn;
    u16 flags;
    u16 pitch;
    u16 pad_06;
    f64 pos;
    u32 curOff;
    u32 startOff;
    s16 old[4];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u16 pad_2A;
    u32 addr;
    u32 length;
    u32 loopStart;
    u32 loopLength;
    u32 loopMode;
    s16 new[4];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 compType;
    u8 pad_5E[10];
} HW_VOICE_RS;

typedef struct SAMPLE_INFO_RS {
    u32 info;
    u32 addr;
    u32 offset;
    u32 length;
    u32 loop;
    u32 loopLength;
    u8 compType;
    u8 pad[7];
} SAMPLE_INFO_RS;

extern u32 D_8013527c;

static __inline__ void hwResetVoice_rs(u16 v, u16 flags) {
    HW_VOICE_RS *vp = &((HW_VOICE_RS *)D_8013527c)[v];
    vp->active = 0;
    vp->flags = flags;
    vp->pitch = 0x1000;
    vp->keyOn = 1;
    vp->old[0] = 0;
    vp->old[1] = 0;
    vp->old[2] = 0;
    vp->old[3] = 0;
    vp->new[0] = 0;
    vp->new[1] = 0;
    vp->new[2] = 0;
    vp->new[3] = 0;
}

void hwInitSamplePlayback(u32 v, SAMPLE_INFO_RS *smp, u8 set_defadsr) {
    HW_VOICE_RS *vp;
    u32 end;

    hwResetVoice_rs((u16)v, 0);
    if (set_defadsr != 0) {
        ((HW_VOICE_RS *)D_8013527c)[v].atime = 0;
        ((HW_VOICE_RS *)D_8013527c)[v].dtime = 0;
        ((HW_VOICE_RS *)D_8013527c)[v].slevel = 1.0f;
        ((HW_VOICE_RS *)D_8013527c)[v].rtime = 0x14;
    }
    vp = (HW_VOICE_RS *)(v * sizeof(HW_VOICE_RS) + D_8013527c);
    vp->addr = smp->addr;
    vp->pos = (f64)smp->offset;
    vp->curOff = vp->startOff = smp->offset;
    vp->length = smp->length;
    vp->loopStart = smp->loop;
    vp->loopLength = smp->loopLength;
    vp->compType = smp->compType;

    vp = (HW_VOICE_RS *)(v * sizeof(HW_VOICE_RS) + D_8013527c);
    if (vp->loopLength == 0 || (end = vp->length - (vp->loopStart + vp->loopLength), vp->loopMode = end, end < 10)) {
        vp->loopMode = 0;
    }

    if ((smp->addr & 0xF0000000) != 0x80000000) {
        ((HW_VOICE_RS *)D_8013527c)[v].flags |= 1;
    }
}
