#include "musyx_types.h"

extern u8 D_80095660;
extern void func_80081380(void);
extern void func_800813c8(void);
extern void func_80081724(s32, u32, u32, u32, u32);

void sndStreamMixParameter(s32 voiceId, u8 vol, u8 pan, u8 span, u8 fx) {
    if (D_80095660 != 0 && voiceId != -1) {
        func_80081380();
        func_80081724(voiceId, vol << 16, pan << 16, span << 16, fx << 16);
        func_800813c8();
    }
}
