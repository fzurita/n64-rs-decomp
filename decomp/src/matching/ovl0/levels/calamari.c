/* Merged Pure-C TU: ovl0/levels/calamari (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_calamari_music_state;
extern f32 g_calamari_music_timer;
extern s32 g_calamari_mission_ended;
extern s32 g_calamari_dev_south_spotted;
extern s32 g_calamari_cleanup_cue_said;
extern s32 Script_AddEvent();
extern s32 Script_GetDifficulty();
extern s32 Script_SetBonusBit();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern void Script_Say();
extern s32 Script_QueueBoxSong(const char *, s32);
extern s32 Script_SetFlag();
extern s32 Script_SetByte7041de();
void Mission_Calamari_Song_Vara0(f32 arg0);
void Mission_Calamari_OnDevastator1Destroyed(void);
void Mission_Calamari_OnDevastator2Destroyed(void);
void Mission_Calamari_OnTieDroidsCleared(void);
void Mission_Calamari_OnShieldDropCue(void);
void Mission_Calamari_OnCityLoss8(void);
void Mission_Calamari_OnCityLoss5(void);
void Mission_Calamari_OnCityLoss2(void);
void Mission_Calamari_ResetMusicTimer(void);

s32 Mission_Calamari_Init(void) {
    g_calamari_mission_ended = 0;
    g_calamari_dev_south_spotted = 0;
    g_calamari_cleanup_cue_said = 0;
    g_calamari_music_state = 0;
    g_calamari_music_timer = 0.0f;
    Script_AddEvent(&Mission_Calamari_OnDevastator1Destroyed, 0, 0, 2, 1);
    Script_AddEvent(&Mission_Calamari_OnDevastator2Destroyed, 0, 0, 2, 2);
    Script_AddEvent(&Mission_Calamari_OnTieDroidsCleared, 0, 0, 3, 5);
    Script_AddEvent(&Mission_Calamari_OnShieldDropCue, 0x12, 1, 0, 0);
    Script_AddEvent(&Mission_Calamari_OnCityLoss8, 0, 0, 1, 8);
    Script_AddEvent(&Mission_Calamari_OnCityLoss5, 0, 0, 1, 5);
    Script_AddEvent(&Mission_Calamari_OnCityLoss2, 0, 0, 1, 2);
    Script_AddEvent(&Mission_Calamari_ResetMusicTimer, 0, 0, 0x78, 1);
    Script_AddEvent(&Mission_Calamari_ResetMusicTimer, 0, 0, 0x79, 1);
    Script_AddEvent(&Mission_Calamari_ResetMusicTimer, 0, 0, 0x7A, 1);
    return 0;
}

s32 Mission_Calamari_Update(f32 arg0) {
    extern s32 Script_GetCounter();
    extern f32 Script_DistanceToActor();
    extern s32 Script_SayDelayed(s32, f32);
s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_v0;

    temp_s0 = Script_GetCounter(0xA);
    temp_s1 = Script_GetCounter(0xB);
    temp_s0_2 = temp_s0 + temp_s1 + Script_GetCounter(0xC);
    if (g_calamari_mission_ended == 0) {
        if ((Script_GetCounter(1) >= 0x19) && (Script_GetDifficulty() == 0)) {
            g_calamari_mission_ended = 1;
            Script_FailMission();
            Script_Say(0x250);
        }
        if (Script_GetCounter(1) >= 0x12) {
            temp_v0 = Script_GetDifficulty();
            if (temp_v0 == 1) {
                g_calamari_mission_ended = temp_v0;
                Script_FailMission();
                Script_Say(0x250);
            }
        }
        if ((Script_GetCounter(1) >= 0xB) && (Script_GetDifficulty() == 2)) {
            g_calamari_mission_ended = 1;
            Script_FailMission();
            Script_Say(0x250);
        }
        if ((Script_GetCounter(1) >= 9) && (Script_GetDifficulty() == 3)) {
            g_calamari_mission_ended = 1;
            Script_FailMission();
            Script_Say(0x250);
        }
        if ((Script_GetCounter(2) >= 3) && (temp_s0_2 == 0x14)) {
            g_calamari_mission_ended = 1;
            Script_WinMission();
            Script_SetBonusBit(2);
        }
        if ((g_calamari_dev_south_spotted == 0) && (Script_DistanceToActor("Dev_South") <= 15.0f)) {
            g_calamari_dev_south_spotted = 1;
            Script_SayDelayed(0x270, 0.0f);
            Script_SayDelayed(0x2AE, 1.0f);
        }
        if ((g_calamari_cleanup_cue_said == 0) && (temp_s0_2 < 0x14) && (Script_GetCounter(2) == 3)) {
            g_calamari_cleanup_cue_said = 1;
            Script_SayDelayed(0x24F, 2.0f);
            Script_SayDelayed(0x2AD, 2.0f);
        }
    }
    Mission_Calamari_Song_Vara0(arg0);
    return 0;
}

void Mission_Calamari_Song_Vara0(f32 arg0) {
    extern s32 Script_GetCounter(s32);
    extern f32 Script_DistanceToActor(const char *);
f32 d;
    if (Script_GetCounter(0x78) == 0) {
        d = Script_DistanceToActor("Dev_South");
    } else if (Script_GetCounter(0x79) == 0) {
        d = Script_DistanceToActor("Dev_North");
    } else if (Script_GetCounter(0x7A) == 0) {
        d = Script_DistanceToActor("Dev_East");
    } else {
        if (g_calamari_music_state != 2) {
            g_calamari_music_state = 2;
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 2);
        }
        return;
    }
    if (d < 30.0f) {
        if (g_calamari_music_state != 1) {
            g_calamari_music_state = 1;
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 1);
        }
        g_calamari_music_timer = 6.0f;
    } else if (g_calamari_music_state == 1) {
        g_calamari_music_timer -= arg0;
        if (g_calamari_music_timer <= 0.0f) {
            g_calamari_music_state = 0;
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 0);
        }
    }
}

void Mission_Calamari_OnDevastator1Destroyed(void) {
    Script_Say(0x1FC);
    Script_SetFlag(7, 1);
}

void Mission_Calamari_OnDevastator2Destroyed(void) {
    Script_Say(0x1EB);
    Script_SetFlag(6, 1);
}

void Mission_Calamari_OnTieDroidsCleared(void) {
    Script_Say(0x230);
}

void Mission_Calamari_OnShieldDropCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2AF, 0.0f);
    Script_SayDelayed(0x2B0, 0.0f);
}

void Mission_Calamari_OnCityLoss8(void) {
    Script_Say(0x48);
}

void Mission_Calamari_OnCityLoss5(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x293, 0);
}

void Mission_Calamari_OnCityLoss2(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0xBA, 0);
}

void Mission_Calamari_ResetMusicTimer(void) {
    g_calamari_music_timer = 0.0f;
}

s32 Mission_Calamari_Start(void) {
    return 0;
}

s32 Mission_Calamari_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(1);
    Script_SetByte7041de(0x5C - (temp_s0 + Script_GetCounter(5)));
    return 0;
}
