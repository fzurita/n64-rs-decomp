#include "musyx_types.h"

typedef struct HW_VOICE_RS {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x1E];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u8 pad_2A[0x3E];
} HW_VOICE_RS;

extern u32 D_8013527c;

void func_800815e0(u32 voice, ADSR_N64 *adsr) {
    u32 base = D_8013527c;
    HW_VOICE_RS *v = (HW_VOICE_RS *)((u32)(voice * sizeof(HW_VOICE_RS)) + base);
    v->atime = adsr->atime;
    v->dtime = adsr->dtime;
    v->slevel = (f32)((f64)(f32)adsr->slevel * (1.0 / 4096.0));
    v->rtime = adsr->rtime;
}
