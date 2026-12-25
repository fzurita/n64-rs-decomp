/* Merged Pure-C TU: ovl0/levels/jademoon (15 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_jademoon_mission_failed;
extern s32 g_jademoon_mission_won;
extern s32 k_jademoon_cut_camera1;
extern s32 k_jademoon_music_box_defaults;

extern s32 Script_AddEvent();
extern s32 Script_SetFlag(s32, u8);
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_PlayCutscene(void *);
extern void Script_QueueBoxSong(void *, s32);
extern void Script_PlayJingle(s32);
extern void Script_Say();
extern s32 Script_GetCounter();
extern s32 Script_SetByte7041de();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
void Mission_JadeMoon_Flag32_Bonus2_CutsceneCamera1_Etc(void);
void Mission_JadeMoon_OnStructure1Lost(void);
void Mission_JadeMoon_OnStructure2Lost(void);
void Mission_JadeMoon_OnStructure3Lost(void);
void Mission_JadeMoon_OnMissileTurretCue(void);
void Mission_JadeMoon_OnBaseDefensesCue(void);
void Mission_JadeMoon_OnOpeningBriefCue(void);
void Mission_JadeMoon_OnShieldDownCue(void);
void Mission_JadeMoon_OnSupplyDepotCue(void);
void Mission_JadeMoon_OnReinforcementCue(void);
void Mission_JadeMoon_ReenableHudByte(void);

s32 Mission_JadeMoon_Init(void) {
    g_jademoon_mission_failed = 0;
    g_jademoon_mission_won = 0;
    Script_AddEvent(&Mission_JadeMoon_Flag32_Bonus2_CutsceneCamera1_Etc, 0x23, 1, 0, 0);
    Script_AddEvent(&Mission_JadeMoon_OnStructure1Lost, 0, 0, 2, 1);
    Script_AddEvent(&Mission_JadeMoon_OnStructure2Lost, 0, 0, 2, 2);
    Script_AddEvent(&Mission_JadeMoon_OnStructure3Lost, 0, 0, 2, 3);
    Script_AddEvent(&Mission_JadeMoon_OnMissileTurretCue, 0x20, 1, 0, 0);
    Script_AddEvent(&Mission_JadeMoon_OnBaseDefensesCue, 4, 1, 0, 0);
    Script_AddEvent(&Mission_JadeMoon_OnOpeningBriefCue, 2, 1, 0, 0);
    Script_AddEvent(&Mission_JadeMoon_OnShieldDownCue, 0x28, 1, 0, 0);
    Script_AddEvent(&Mission_JadeMoon_OnSupplyDepotCue, 0x1F, 1, 0, 0);
    Script_AddEvent(&Mission_JadeMoon_OnReinforcementCue, 0x33, 1, 0, 0);
    return 0;
}

void Mission_JadeMoon_Flag32_Bonus2_CutsceneCamera1_Etc(void) {
    extern s32 Script_SetByte7041c0(s32, u8);
    extern s32 Script_SetBonusBit(s32);
    extern s32 Script_SayDelayed(s32, f32);

    Script_SetFlag(0x32, 1);
    Script_SetBonusBit(2);
    Script_PlayCutscene(&k_jademoon_cut_camera1);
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
    Script_QueueBoxSong(&k_jademoon_music_box_defaults, 0);
    Script_SetByte7041c0(0, 0);
    Script_AddDeferredCall(&Mission_JadeMoon_ReenableHudByte, 10.0f);
}

void Mission_JadeMoon_OnStructure1Lost(void) {
    Script_Say(0xB);
}

void Mission_JadeMoon_OnStructure2Lost(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xB, 1.0f);
}

void Mission_JadeMoon_OnStructure3Lost(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x15D, 1.0f);
}

void Mission_JadeMoon_OnMissileTurretCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xAF, 1.0f);
}

void Mission_JadeMoon_OnBaseDefensesCue(void) {
    extern s32 Script_GetFlag();
    extern s32 Script_SayDelayed(s32, f32);

    if ((Script_GetFlag(0x28) == 1) && (Script_GetFlag(0x23) == 0)) {
        Script_SayDelayed(0xDB, 0.0f);
        Script_SayDelayed(0x23B, 0.0f);
        Script_SayDelayed(0x146, 0.0f);
    }
}

void Mission_JadeMoon_OnOpeningBriefCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x239, 0.0f);
    Script_SayDelayed(0x144, 1.0f);
    Script_SayDelayed(0x23A, 0.0f);
    Script_SayDelayed(0x145, 0.0f);
}

void Mission_JadeMoon_OnShieldDownCue(void) {
    extern s32 Script_GetFlag(s32);
    extern f32 Script_SayDelayed(s32, f32);

    if (Script_GetFlag(0x23) == 0) {
        Script_SayDelayed(0xD, 1.0f);
    }
}

void Mission_JadeMoon_OnSupplyDepotCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x163, 1.0f);
}

void Mission_JadeMoon_OnReinforcementCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2A4, 1.0f);
}

void Mission_JadeMoon_ReenableHudByte(void) {
    extern s32 Script_SetByte7041c0();

    Script_SetByte7041c0(0, 1);
}

s32 Mission_JadeMoon_Start(void) {
    return 0;
}

s32 Mission_JadeMoon_End(void) {
    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x28);
    Script_SetByte7041de(7 - (temp_s0 + Script_GetCounter(2)));
    return 0;
}

s32 Mission_JadeMoon_Update(void) {
    extern s32 Script_SetBonusBit();
    extern s32 Script_SayDelayed(s32, f32);

    if ((Script_GetCounter(2) >= 4) && (g_jademoon_mission_failed == 0)) {
        g_jademoon_mission_failed = 1;
        Script_FailMission();
        Script_SayDelayed(0x11, 1.0f);
        Script_SayDelayed(0xDD, 1.0f);
        Script_SayDelayed(0x14B, 0.5f);
    }
    if ((Script_GetCounter(4) >= 9) && (g_jademoon_mission_won == 0)) {
        g_jademoon_mission_won = 1;
        Script_WinMission();
        Script_SetBonusBit(1);
        Script_SetBonusBit(3);
    }
    return 0;
}
