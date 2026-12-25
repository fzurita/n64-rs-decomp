/* Merged Pure-C TU: ovl0/levels/bonus2 (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_PlayCutscene();
extern void Script_QueueBoxSong();
extern s32 Script_GetCounter();
extern s32 Script_SetByte7041de();
extern s32 Script_SetFlag();
extern s32 Script_GetFlag();
extern s32 Script_AddCounter();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern f32 Script_GetPlayerHeight();
void Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc(void);
void Mission_Bonus2_OnTrenchEntryCue(void);
void Mission_Bonus2_OnVaderPursuitCue(void);
void Mission_Bonus2_OnTowersClearedCue(void);
void Mission_Bonus2_OnExhaustApproachCue(void);
void Mission_Bonus2_OnTrenchMidpointCue(void);
void Mission_Bonus2_OnWingmenCoverCue(void);
void Mission_Bonus2_OnFinalRunCue(void);

s32 Mission_Bonus2_Init(void) {
    Script_SetVar70406c(7.5f);
    Script_AddEvent(&Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc, 7, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnTrenchEntryCue, 0xF, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnVaderPursuitCue, 0x10, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnTowersClearedCue, 0x11, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnTrenchMidpointCue, 0x15, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnWingmenCoverCue, 0x16, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnExhaustApproachCue, 0x17, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus2_OnFinalRunCue, 0x18, 1, 0, 0);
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

void Mission_Bonus2_OnTrenchEntryCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2B4, 0.0f);
    Script_SayDelayed(0x142, 0.0f);
    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x11A, 0.5f);
}

void Mission_Bonus2_OnVaderPursuitCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x93, 0.0f);
    Script_SayDelayed(0x96, 3.5f);
}

void Mission_Bonus2_OnTowersClearedCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1EB, 0.0f);
    Script_SayDelayed(0x1AC, 2.5f);
}

void Mission_Bonus2_OnExhaustApproachCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x246, 0.0f);
    Script_SayDelayed(0x11A, 0.5f);
}

void Mission_Bonus2_OnTrenchMidpointCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x22E, 8.0f);
}

void Mission_Bonus2_OnWingmenCoverCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1F7, 0.0f);
    Script_SayDelayed(0x1F3, 0.0f);
}

void Mission_Bonus2_OnFinalRunCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x219, 8.0f);
}

s32 Mission_Bonus2_Start(void) {
    return 0;
}

s32 Mission_Bonus2_End(void) {
    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x80);
    Script_SetByte7041de(-(temp_s0 + Script_GetCounter(0x80)));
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
