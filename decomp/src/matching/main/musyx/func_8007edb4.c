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
    u8 pad_40[0x28];
} HW_VOICE_RS;

extern f64 hwTruncF64(f64);

void func_8007edb4(HW_VOICE_RS *v, u16 step) {
    f64 adv = (f64)(v->pitch * step) * 0.000244140625;

    if (v->loopLength != 0 && (v->keyOn != 0 || v->loopMode == 0)) {
        if ((f64)(v->loopStart + v->loopLength) >= hwTruncF64(v->pos)) {
            f64 end = (f64)(v->loopStart + v->loopLength);
            f64 pos = v->pos;
            if (pos + adv < end) {
                v->pos = pos + adv;
                return;
            }
            adv -= end - pos;
            adv -= hwTruncF64(adv / (f64)v->loopLength) * (f64)v->loopLength;
            v->pos = (f64)v->loopStart + adv;
            return;
        }
    }
    if (v->pos + adv >= (f64)v->length) {
        v->pos = (f64)(v->length - 1);
    } else {
        v->pos += adv;
    }
}
