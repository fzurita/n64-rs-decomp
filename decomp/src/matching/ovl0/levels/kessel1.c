/* Merged Pure-C TU: ovl0/levels/kessel1 (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800feca0;
extern s32 ovl0_D_800feca4;
extern s32 ovl0_D_800feca8;
extern s32 ovl0_D_800fecac;
extern s32 ovl0_D_800fecb4;
extern s32 ovl0_D_800fecb0;
extern f32 ovl0_D_800fecb8;

extern s32 ovl0_func_800b907c();
extern u8 Script_SetFlag(s32, s32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(void *);
extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern void Script_SayDelayed(s32, f32);
extern void Script_PlayJingle(s32);
extern void Script_QueueBoxSong();
extern s32 ovl0_func_800b90fc();
extern void ovl0_func_800b9648();
extern void ovl0_func_800b95c4();
void Mission_Kessel1_Song_Vare4(f32 arg0);
void ovl0_func_800f6ab8(void);
void ovl0_func_800f6ad4(void);
void ovl0_func_800f6af0(void);
void Mission_Kessel1_Say26c_Say15c(void);
void ovl0_func_800f6b5c(void);
static const char s_musicrng[] = "MUSICRNG_LevelSettings";


s32 ovl0_func_800f6650(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x80);
    ovl0_func_800b907c(-(temp_s0 + Script_GetCounter(0x80)));
    return 0;
}

s32 Mission_Kessel1_Update(f32 arg0) {
    extern s32 Script_GetCounter(s32);
    extern void Script_SetObjectiveBit(s32, s32);
    extern f32 Script_DistanceToActor(void *);

    s32 temp_v0;
    s32 temp_v0_2;

    if ((Script_DistanceToActor("train_1_engine") <= 15.0f) && (ovl0_D_800feca0 == 0)) {
        ovl0_D_800feca0 = 1;
        Script_SetFlag(8, 1);
        Script_SetObjectiveBit(0, 1);
        Script_SayDelayed(0x15A, 0.0f);
        Script_SayDelayed(0x266, 2.0f);
        ovl0_D_800fecb4 = 1;
    }
    if ((Script_DistanceToActor("imp_trans2") <= 10.0f) && (ovl0_D_800feca4 == 0)) {
        ovl0_D_800feca4 = 1;
        Script_SetFlag(6, 1);
        Script_SayDelayed(0x158, 0.0f);
        Script_SayDelayed(0x265, 2.0f);
        Script_SayDelayed(0xE2, 0.0f);
    }
    temp_v0 = Script_GetFlag(5);
    if ((temp_v0 == 1) && (ovl0_D_800feca8 == 0)) {
        ovl0_D_800feca8 = temp_v0;
        Script_FailMission();
        Script_PlayCutscene("camera1");
        Script_SayDelayed(0x267, 0.0f);
        ovl0_func_800b9244("train_1_engine", 0.05f, 0, 5.0f);
        Script_PlayJingle(6);
    }
    temp_v0_2 = Script_GetCounter(3);
    if ((temp_v0_2 == 1) && (ovl0_D_800feca8 == 0)) {
        ovl0_D_800feca8 = temp_v0_2;
        Script_FailMission();
        Script_SayDelayed(0x15F, 0.0f);
        Script_SayDelayed(0xFD, 2.0f);
    }
    if ((Script_GetCounter(5) == 7) && (ovl0_D_800fecac == 0)) {
        ovl0_D_800fecac = 1;
        Script_WinMission();
        Script_SetBonusBit(1);
        Script_SetBonusBit(2);
        ovl0_func_800b9244("train_1_engine", 0.025f, 0, 5.0f);
        Script_SayDelayed(0x11E, 1.0f);
        Script_SayDelayed(0x277, 0.0f);
    }
    Mission_Kessel1_Song_Vare4(arg0);
    return 0;
}

void Mission_Kessel1_Song_Vare4(f32 arg0) {
    extern f32 Script_DistanceToActor();

    f32 temp_f0;

    if (ovl0_D_800fecb4 != 0) {
        if (Script_DistanceToActor("train_4_cargo") < 17.0f) {
            if (ovl0_D_800fecb0 == 0) {
                ovl0_D_800fecb0 = 1;
                Script_QueueBoxSong(s_musicrng, 1);
            }
            ovl0_D_800fecb8 = 5.0f;
            return;
        }
        if (ovl0_D_800fecb0 != 0) {
            temp_f0 = ovl0_D_800fecb8 - arg0;
            ovl0_D_800fecb8 = temp_f0;
            if (temp_f0 <= 0.0f) {
                ovl0_D_800fecb0 = 0;
                Script_QueueBoxSong(s_musicrng, 0);
            }
        }
    }
}

s32 ovl0_func_800f697c(void) {
    extern s32 Script_SetObjectiveBit();

    ovl0_D_800feca0 = 0;
    ovl0_D_800feca4 = 0;
    ovl0_D_800feca8 = 0;
    ovl0_D_800fecac = 0;
    ovl0_D_800fecb0 = 0;
    ovl0_D_800fecb4 = 0;
    ovl0_D_800fecb8 = 0.0f;
    ovl0_func_800b90fc(&ovl0_func_800f6ab8, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6ad4, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6af0, 0xE, 1, 0, 0);
    ovl0_func_800b90fc(&Mission_Kessel1_Say26c_Say15c, 0, 0, 5, 2);
    Script_SetObjectiveBit(1, 1);
    ovl0_func_800f6b5c();
    return 0;
}

s32 ovl0_func_800f6a54(void) {
    ovl0_D_800fecb8 = 0.0f;
    ovl0_D_800fecb0 = 0;
    ovl0_func_800b9648(s_musicrng, 0);
    return 0;
}

s32 ovl0_func_800f6a8c(void) {
    extern s32 Script_GetCounter();

    ovl0_func_800b907c(6 - Script_GetCounter(6));
    return 0;
}

void ovl0_func_800f6ab8(void) {
    ovl0_func_800b95c4(0x107);
}

void ovl0_func_800f6ad4(void) {
    ovl0_func_800b95c4(0xCC);
}

void ovl0_func_800f6af0(void) {
    ovl0_func_800b95c4(0xE4);
}

void Mission_Kessel1_Say26c_Say15c(void) {
    Script_SayDelayed(0x26C, 0.0f);
    Script_SayDelayed(0x15C, 0.0f);
    ovl0_func_800b9244("train_1_engine", 0.5f, 0, 5.0f);
}

void ovl0_func_800f6b5c(void) {
    ovl0_D_800fecb0 = 0;
    ovl0_D_800fecb4 = 0;
}
