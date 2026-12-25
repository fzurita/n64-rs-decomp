/* Merged Pure-C TU: ovl0/levels/constructionyards (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 k_constyards_music_box_settings;

extern s32 Script_SetFlag(s32, s32);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern s32 Script_GetCounter(s32);
extern void Script_SetBonusBit(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern void Script_QueueBoxSong();
void Mission_ConstructionYards_OnDepot1Destroyed(void);
void Mission_ConstructionYards_OnDepot2Destroyed(void);
void Mission_ConstructionYards_OnWalkersDestroyed(void);
void Mission_ConstructionYards_OnMusicReset(void);

s32 Mission_ConstructionYards_Update(void) {
    extern void Script_Say(s32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(0x22) == 1) {
        Script_FailMission();
        Script_Say(0x65);
        return 0;
    }
    if (Script_GetCounter(0x23) == 1) {
        Script_FailMission();
        Script_Say(0x65);
        return 0;
    }
    if (Script_GetCounter(0x24) == 1) {
        Script_FailMission();
        Script_Say(0x65);
        return 0;
    }
    if (Script_GetCounter(0x25) == 1) {
        Script_FailMission();
        Script_Say(0x65);
        return 0;
    }
    if (Script_GetCounter(0x26) == 1) {
        Script_FailMission();
        Script_Say(0x65);
        return 0;
    }
    if (Script_GetCounter(0x27) == 1) {
        Script_FailMission();
        Script_Say(0x65);
        return 0;
    }
    if (Script_GetCounter(0x62) == 6 && Script_GetFlag(0x62) == 0) {
        Script_SetFlag(0x62, 1);
        Script_AddCounter(0x63, 1);
        Script_SayDelayed(0x64, 0.0f);
        Script_SetBonusBit(1);
    }
    if (Script_GetCounter(0x32) == 4 && Script_GetFlag(0x63) == 0) {
        Script_SetFlag(0x63, 1);
        Script_AddCounter(0x63, 1);
    }
    if (Script_GetFlag(0x28) == 1) {
        Script_SetBonusBit(2);
    }
    if (Script_GetFlag(0x7D) == 1 && Script_GetFlag(0x7C) == 1 && Script_GetFlag(0x79) == 1) {
        Script_SetBonusBit(3);
    }
    if (Script_GetCounter(0x63) == 2 && Script_GetFlag(0xB) == 0) {
        Script_SetFlag(0xB, 1);
        Script_WinMission();
    }
    return 0;
}

s32 Mission_ConstructionYards_Init(void) {
    Script_SetVar70406c(15.0f);
    Script_AddEvent(&Mission_ConstructionYards_OnDepot1Destroyed, 0, 0, 0x14, 1);
    Script_AddEvent(&Mission_ConstructionYards_OnDepot2Destroyed, 0, 0, 0x15, 1);
    Script_AddEvent(&Mission_ConstructionYards_OnWalkersDestroyed, 0, 0, 0xD, 1);
    Script_AddEvent(&Mission_ConstructionYards_OnMusicReset, 0x7F, 1, 0, 0);
    return 0;
}

s32 Mission_ConstructionYards_Start(void) {
    return 0;
}

s32 Mission_ConstructionYards_End(void) {
    return 0;
}

void Mission_ConstructionYards_OnDepot1Destroyed(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x63, 1.0f);
    Script_SayDelayed(0x101, 1.600000023841858f);
}

void Mission_ConstructionYards_OnDepot2Destroyed(void) {
    extern void Script_Say();

    Script_Say(0x150);
}

void Mission_ConstructionYards_OnWalkersDestroyed(void) {
    extern void Script_Say();

    Script_Say(0x296);
}

void Mission_ConstructionYards_OnMusicReset(void) {
    Script_QueueBoxSong(&k_constyards_music_box_settings, 0);
}
