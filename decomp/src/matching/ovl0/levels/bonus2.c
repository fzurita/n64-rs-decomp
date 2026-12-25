/* Merged Pure-C TU: ovl0/levels/bonus2 (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_PlayCutscene();
extern void Script_QueueBoxSong();
extern s32 Script_GetCounter();
extern s32 ovl0_func_800b907c();
extern s32 Script_SetFlag();
extern s32 Script_GetFlag();
extern s32 Script_AddCounter();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern f32 Script_GetPlayerHeight();
void Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc(void);
void ovl0_func_800fa90c(void);
void ovl0_func_800fa95c(void);
void ovl0_func_800fa988(void);
void ovl0_func_800fa9b4(void);
void ovl0_func_800fa9e0(void);
void ovl0_func_800faa00(void);
void ovl0_func_800faa38(void);

s32 ovl0_func_800fa780(void) {
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa90c, 0xF, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa95c, 0x10, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa988, 0x11, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa9e0, 0x15, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800faa00, 0x16, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa9b4, 0x17, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800faa38, 0x18, 1, 0, 0);
    return 0;
}

void Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_PlayCutscene("Cam_01");
    Script_SayDelayed(0x8D, 0.0f);
    Script_SayDelayed(0x13D, 0.5f);
    Script_SayDelayed(1, 0.0f);
    Script_SayDelayed(2, 0.0f);
    Script_SayDelayed(3, 0.0f);
    Script_SayDelayed(0x13F, 0.0f);
    Script_QueueBoxSong("MUSICRNG_LevelSettings", 1);
}

void ovl0_func_800fa90c(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2B4, 0.0f);
    Script_SayDelayed(0x142, 0.0f);
    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x11A, 0.5f);
}

void ovl0_func_800fa95c(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x93, 0.0f);
    Script_SayDelayed(0x96, 3.5f);
}

void ovl0_func_800fa988(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1EB, 0.0f);
    Script_SayDelayed(0x1AC, 2.5f);
}

void ovl0_func_800fa9b4(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x246, 0.0f);
    Script_SayDelayed(0x11A, 0.5f);
}

void ovl0_func_800fa9e0(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x22E, 8.0f);
}

void ovl0_func_800faa00(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1F7, 0.0f);
    Script_SayDelayed(0x1F3, 0.0f);
}

void ovl0_func_800faa38(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x219, 8.0f);
}

s32 ovl0_func_800faa58(void) {
    return 0;
}

s32 ovl0_func_800faa60(void) {
    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x80);
    ovl0_func_800b907c(-(temp_s0 + Script_GetCounter(0x80)));
    return 0;
}

s32 Mission_Bonus2_Update(void) {
    extern s32 Script_SayDelayed(s32, f32);

    if (((f64) Script_GetPlayerHeight() < -0.3) && (Script_GetFlag(0x64) == 0)) {
        Script_SetFlag(0x64, 1);
        Script_AddCounter(0x65, 1);
        Script_FailMission();
        Script_SayDelayed(0x2B8, 0.0f);
        Script_SayDelayed(0x1F0, 0.0f);
        return 0;
    }
    if (Script_GetFlag(0xA) == 1) {
        Script_WinMission();
    }
    return 0;
}
