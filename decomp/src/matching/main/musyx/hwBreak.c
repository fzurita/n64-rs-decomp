#include "musyx_types.h"

typedef struct HW_VOICE_RS {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x5F];
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS;

extern HW_VOICE_RS *D_8013527c;

void hwBreak(u32 voice) {
    if (D_8013527c[voice].active != 0) {
        D_8013527c[voice].active = 0;
        D_8013527c[voice].breakFlag = 1;
    }
}
