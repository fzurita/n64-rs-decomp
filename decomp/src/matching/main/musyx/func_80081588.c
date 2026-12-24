#include "musyx_types.h"

typedef struct HW_VOICE_RS {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x1E];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u8 pad_2A[0x1E];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 pad_5D[4];
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS;

extern u32 D_8013527c;

static __inline__ void hwStopVoice_rs(HW_VOICE_RS *v) {
    v->envState = 3;
    v->envTarget = 0.0f;
    v->envPos = 0;
    v->envStart = v->curLevel;
    v->envTime = v->rtime;
}

void func_80081588(u32 voice, u8 stopNow) {
    u32 base = D_8013527c;
    HW_VOICE_RS *v = (HW_VOICE_RS *)((u32)(voice * sizeof(HW_VOICE_RS)) + base);
    v->rtime = 20;
    if (stopNow != 0) {
        hwStopVoice_rs(v);
    }
}
