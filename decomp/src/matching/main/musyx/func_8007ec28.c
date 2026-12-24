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

extern u32 D_80135274;

void func_8007ec28(HW_VOICE_RS *v, u16 samples, u8 *activeOut) {
    u32 step = (((u32)samples * 32000) / D_80135274) << 11;
    f32 t;

    if (v->keyOn == 0 && v->envState != 3) {
        v->envState = 3;
        v->envTarget = 0.0f;
        v->envPos = 0;
        v->envStart = v->curLevel;
        v->envTime = v->rtime;
    } else if ((u16)(v->envPos >> 16) >= v->envTime) {
        switch (v->envState) {
        case HW_ADSR_ATTACK:
            v->envState = 1;
            v->envPos = 0;
            v->envStart = 1.0f;
            v->envTarget = v->slevel;
            v->envTime = v->dtime;
            break;
        case HW_ADSR_DECAY:
            v->envState = 2;
            v->envStart = v->slevel;
            v->envTarget = v->slevel;
            v->curLevel = v->slevel;
            return;
        case HW_ADSR_RELEASE:
            *activeOut = 0;
            v->curLevel = 0.0f;
            return;
        }
    }
    if (v->envTime != 0) {
        t = (f32)v->envPos / ((f32)v->envTime * 65536.0f);
    } else {
        t = 1.0f;
    }
    v->curLevel = (v->envTarget - v->envStart) * t + v->envStart;
    v->envPos += step;
}
