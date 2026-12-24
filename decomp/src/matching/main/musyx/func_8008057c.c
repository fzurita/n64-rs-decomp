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
    u8 pad_18[0x50];
} HW_VOICE_RS;

extern u16 D_80135284;
extern HW_VOICE_RS *D_8013527c;

void func_8008057c(void) {
    s32 i;
    for (i = 0; i < D_80135284; i++) {
        if (D_8013527c[i].active) {
            D_8013527c[i].startOff = D_8013527c[i].curOff;
            D_8013527c[i].curOff = (u32)D_8013527c[i].pos;
        }
    }
}
