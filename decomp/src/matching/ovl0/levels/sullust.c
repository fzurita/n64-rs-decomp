/* Merged Pure-C TU: ovl0/levels/sullust (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fed40;
extern s32 ovl0_D_8009ac10;
extern s32 ovl0_D_8009ac1c;

extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_GetCounter(s32);
extern s32 Script_SetBonusBit(s32);
extern s32 Script_WinMission(void);
extern s32 Script_PlayCutscene(void *);
extern f32 Script_SayDelayed(s32, f32);
extern void Script_QueueBoxSong(void *, s32);
extern void Script_PlayJingle(s32);
extern void ovl0_func_800b95c4();
void ovl0_func_800f8f28(void);
void ovl0_func_800f8f44(void);

s32 ovl0_func_800f8e10(void) {
    ovl0_D_800fed40 = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f8f28, 0, 0, 0x32, 1);
    ovl0_func_800b90fc(&ovl0_func_800f8f44, 0, 0, 0x64, 1);
    return 0;
}

s32 ovl0_func_800f8e80(void) {
    return 0;
}

s32 ovl0_func_800f8e88(void) {
    return 0;
}

s32 Mission_Sullust_Update(void) {
    if (Script_GetCounter(0x3C) > 0) {
        Script_WinMission();
    }
    if ((Script_GetCounter(0x32) == 0xC) && (ovl0_D_800fed40 == 0)) {
        ovl0_D_800fed40 = 1;
        Script_PlayCutscene(&ovl0_D_8009ac10);
        Script_SetBonusBit(1);
        Script_SayDelayed(0xF5, 0.0f);
        Script_SayDelayed(0x172, 0.5f);
        Script_QueueBoxSong(&ovl0_D_8009ac1c, 0);
        Script_PlayJingle(3);
    }
    return 0;
}

void ovl0_func_800f8f28(void) {
    ovl0_func_800b95c4(0x171);
}

void ovl0_func_800f8f44(void) {
    ovl0_func_800b95c4(0x2F2);
}
