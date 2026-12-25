/* Merged Pure-C TU: ovl0/levels/jademoon (15 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fec70;
extern s32 ovl0_D_800fec74;
extern s32 ovl0_D_8009a9d0;
extern s32 ovl0_D_8009a9d8;

extern s32 ovl0_func_800b90fc();
extern s32 Script_SetFlag(s32, u8);
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_PlayCutscene(void *);
extern void Script_QueueBoxSong(void *, s32);
extern void Script_PlayJingle(s32);
extern void ovl0_func_800b95c4();
extern s32 Script_GetCounter();
extern s32 ovl0_func_800b907c();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
void Mission_JadeMoon_Flag32_Bonus2_CutsceneCamera1_Etc(void);
void ovl0_func_800f5b0c(void);
void ovl0_func_800f5b28(void);
void ovl0_func_800f5b48(void);
void ovl0_func_800f5b68(void);
void ovl0_func_800f5b88(void);
void ovl0_func_800f5bf0(void);
void ovl0_func_800f5c40(void);
void ovl0_func_800f5c70(void);
void ovl0_func_800f5c90(void);
void ovl0_func_800f5cb0(void);

s32 ovl0_func_800f58d0(void) {
    ovl0_D_800fec70 = 0;
    ovl0_D_800fec74 = 0;
    ovl0_func_800b90fc(&Mission_JadeMoon_Flag32_Bonus2_CutsceneCamera1_Etc, 0x23, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5b0c, 0, 0, 2, 1);
    ovl0_func_800b90fc(&ovl0_func_800f5b28, 0, 0, 2, 2);
    ovl0_func_800b90fc(&ovl0_func_800f5b48, 0, 0, 2, 3);
    ovl0_func_800b90fc(&ovl0_func_800f5b68, 0x20, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5b88, 4, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5bf0, 2, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5c40, 0x28, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5c70, 0x1F, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5c90, 0x33, 1, 0, 0);
    return 0;
}

void Mission_JadeMoon_Flag32_Bonus2_CutsceneCamera1_Etc(void) {
    extern s32 Script_SetByte7041c0(s32, u8);
    extern s32 Script_SetBonusBit(s32);
    extern s32 Script_SayDelayed(s32, f32);

    Script_SetFlag(0x32, 1);
    Script_SetBonusBit(2);
    Script_PlayCutscene(&ovl0_D_8009a9d0);
    Script_SayDelayed(0xE, 1.5f);
    Script_SayDelayed(0xF, 1.0f);
    Script_SayDelayed(0x147, 0.0f);
    Script_SayDelayed(0x23E, 0.0f);
    Script_SayDelayed(0x148, 0.0f);
    Script_SayDelayed(0xDC, 0.0f);
    Script_SayDelayed(0x149, 1.0f);
    Script_SayDelayed(0x2A3, 8.0f);
    Script_SetFlag(0x6E, 1);
    Script_PlayJingle(0);
    Script_QueueBoxSong(&ovl0_D_8009a9d8, 0);
    Script_SetByte7041c0(0, 0);
    Script_AddDeferredCall(&ovl0_func_800f5cb0, 10.0f);
}

void ovl0_func_800f5b0c(void) {
    ovl0_func_800b95c4(0xB);
}

void ovl0_func_800f5b28(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xB, 1.0f);
}

void ovl0_func_800f5b48(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x15D, 1.0f);
}

void ovl0_func_800f5b68(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xAF, 1.0f);
}

void ovl0_func_800f5b88(void) {
    extern s32 Script_GetFlag();
    extern s32 Script_SayDelayed(s32, f32);

    if ((Script_GetFlag(0x28) == 1) && (Script_GetFlag(0x23) == 0)) {
        Script_SayDelayed(0xDB, 0.0f);
        Script_SayDelayed(0x23B, 0.0f);
        Script_SayDelayed(0x146, 0.0f);
    }
}

void ovl0_func_800f5bf0(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x239, 0.0f);
    Script_SayDelayed(0x144, 1.0f);
    Script_SayDelayed(0x23A, 0.0f);
    Script_SayDelayed(0x145, 0.0f);
}

void ovl0_func_800f5c40(void) {
    extern s32 Script_GetFlag(s32);
    extern f32 Script_SayDelayed(s32, f32);

    if (Script_GetFlag(0x23) == 0) {
        Script_SayDelayed(0xD, 1.0f);
    }
}

void ovl0_func_800f5c70(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x163, 1.0f);
}

void ovl0_func_800f5c90(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2A4, 1.0f);
}

void ovl0_func_800f5cb0(void) {
    extern s32 Script_SetByte7041c0();

    Script_SetByte7041c0(0, 1);
}

s32 ovl0_func_800f5cd0(void) {
    return 0;
}

s32 ovl0_func_800f5cd8(void) {
    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x28);
    ovl0_func_800b907c(7 - (temp_s0 + Script_GetCounter(2)));
    return 0;
}

s32 Mission_JadeMoon_Update(void) {
    extern s32 Script_SetBonusBit();
    extern s32 Script_SayDelayed(s32, f32);

    if ((Script_GetCounter(2) >= 4) && (ovl0_D_800fec70 == 0)) {
        ovl0_D_800fec70 = 1;
        Script_FailMission();
        Script_SayDelayed(0x11, 1.0f);
        Script_SayDelayed(0xDD, 1.0f);
        Script_SayDelayed(0x14B, 0.5f);
    }
    if ((Script_GetCounter(4) >= 9) && (ovl0_D_800fec74 == 0)) {
        ovl0_D_800fec74 = 1;
        Script_WinMission();
        Script_SetBonusBit(1);
        Script_SetBonusBit(3);
    }
    return 0;
}
