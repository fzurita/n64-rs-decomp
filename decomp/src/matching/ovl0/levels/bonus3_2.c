/* Merged Pure-C TU: ovl0/levels/bonus3_2 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern const char ovl0_D_8009ae00[];
extern s32 ovl0_D_800fede0;

extern u8 Script_SetFlag(s32, s32);
extern s32 Script_GetFlag(s32);
extern s32 Script_GetCounter(s32);
extern u8 Script_AddDeferredCall(void *, f32);
extern void Script_QueueBoxSong(const char *, s32);
extern void Script_PlayJingle(s32);
extern s32 Script_WinMission();
extern s32 Script_FailMission();
extern s32 ovl0_func_800b90fc();
void ovl0_func_800fb148(void);
void ovl0_func_800fb164(void);
void ovl0_func_800fb1cc(void);

s32 ovl0_func_800fb020(void) {
    if (ovl0_D_800fede0 == 0) {
        if (Script_GetCounter(1) == 0x25 && Script_GetCounter(2) == 0xF) {
            ovl0_D_800fede0 = 1;
            Script_QueueBoxSong(ovl0_D_8009ae00, 0);
            Script_PlayJingle(0);
            Script_AddDeferredCall(ovl0_func_800fb148, 5.5f);
        } else if (Script_GetCounter(1) == 0x25 && Script_GetFlag(4) == 1) {
            ovl0_D_800fede0 = 1;
            Script_QueueBoxSong(ovl0_D_8009ae00, 0);
            Script_PlayJingle(1);
            Script_AddDeferredCall(ovl0_func_800fb164, 4.5f);
        }
        if (Script_GetFlag(3) == 0 && Script_GetCounter(3) > 0) {
            if (Script_GetCounter(3) == (0xF - Script_GetCounter(2))) {
                Script_SetFlag(3, 1);
            }
        }
    }
    return 0;
}

void ovl0_func_800fb148(void) {
    Script_WinMission();
}

void ovl0_func_800fb164(void) {
    Script_FailMission();
}

s32 ovl0_func_800fb180(void) {
    ovl0_func_800b90fc(&ovl0_func_800fb1cc, 1, 1, 0, 0);
    ovl0_D_800fede0 = 0;
    return 0;
}

s32 ovl0_func_800fb1bc(void) {
    return 0;
}

s32 ovl0_func_800fb1c4(void) {
    return 0;
}

void ovl0_func_800fb1cc(void) {
    s32 i;
    for (i = 0xA; i < 0x19; i++) {
        Script_SetFlag(i, 1);
    }
}
