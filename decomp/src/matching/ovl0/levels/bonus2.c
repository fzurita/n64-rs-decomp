/* Merged Pure-C TU: ovl0/levels/bonus2 (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 Script_AddEvent(s32, u8, u8, u8, s32);
extern void Script_SetVar70406c(f32);
extern void Script_PlayCutscene(void *);
extern void Script_QueueBoxSong(void *, s32);
extern s32 Script_GetCounter(s32);
extern void Script_SetByte7041de(s32);
extern s32 Script_SetFlag(s32, u8);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern f32 Script_GetPlayerHeight(void);
extern void Script_SayDelayed(s32, f32);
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
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc), 7, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnTrenchEntryCue), 0xF, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnVaderPursuitCue), 0x10, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnTowersClearedCue), 0x11, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnTrenchMidpointCue), 0x15, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnWingmenCoverCue), 0x16, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnExhaustApproachCue), 0x17, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus2_OnFinalRunCue), 0x18, 1, 0, 0);
    return 0;
}

void Mission_Bonus2_CutsceneCam01_Say8d_Say13d_Etc(void) {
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
    Script_SayDelayed(0x2B4, 0.0f);
    Script_SayDelayed(0x142, 0.0f);
    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x11A, 0.5f);
}

void Mission_Bonus2_OnVaderPursuitCue(void) {
    Script_SayDelayed(0x93, 0.0f);
    Script_SayDelayed(0x96, 3.5f);
}

void Mission_Bonus2_OnTowersClearedCue(void) {
    Script_SayDelayed(0x1EB, 0.0f);
    Script_SayDelayed(0x1AC, 2.5f);
}

void Mission_Bonus2_OnExhaustApproachCue(void) {
    Script_SayDelayed(0x246, 0.0f);
    Script_SayDelayed(0x11A, 0.5f);
}

void Mission_Bonus2_OnTrenchMidpointCue(void) {
    Script_SayDelayed(0x22E, 8.0f);
}

void Mission_Bonus2_OnWingmenCoverCue(void) {
    Script_SayDelayed(0x1F7, 0.0f);
    Script_SayDelayed(0x1F3, 0.0f);
}

void Mission_Bonus2_OnFinalRunCue(void) {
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
