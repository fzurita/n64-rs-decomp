#include "musyx_types.h"

extern f32 D_80095050[];
extern f32 D_80095250[];
extern s32 D_80138f0c;

u32 sndGetPitch(u32 a0, u32 a1) {
    u32 hi;
    f32 f;

    if (a1 == 0xFFFFFFFF) {
        a1 = 0x40005622;
    }
    a0 &= 0xFF;
    hi = a1 >> 24;
    if (a0 != hi) {
        f = (f32)(a1 & 0xFFFFFF);
        if (a0 > hi) {
            f *= D_80095050[a0 - hi];
        } else {
            f *= D_80095250[hi - a0];
        }
    } else {
        f = (f32)(a1 & 0xFFFFFF);
    }
    return (u32)((f * 4096.0f) / (f32)D_80138f0c);
}
