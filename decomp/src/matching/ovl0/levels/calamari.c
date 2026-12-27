/* Merged Pure-C TU: ovl0/levels/calamari (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_calamari_music_state;
extern f32 g_calamari_music_timer;
extern s32 g_calamari_mission_ended;
extern s32 g_calamari_dev_south_spotted;
extern s32 g_calamari_cleanup_cue_said;
extern s32 Script_AddEvent(s32, u8, u8, u8, s32);
extern s32 Script_GetDifficulty(void);
extern void Script_SetBonusBit(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_Say(s32);
extern void Script_QueueBoxSong(void *, s32);
extern s32 Script_SetFlag(s32, u8);
extern void Script_SetByte7041de(s32);
extern s32 Script_GetCounter(s32);
extern f32 Script_DistanceToActor(const char *);
extern void Script_SayDelayed(s32, f32);
void Mission_Calamari_Song_Vara0(f32 dt);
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
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnDevastator1Destroyed), 0, 0, 2, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnDevastator2Destroyed), 0, 0, 2, 2);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnTieDroidsCleared), 0, 0, 3, 5);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnShieldDropCue), 0x12, 1, 0, 0);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnCityLoss8), 0, 0, 1, 8);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnCityLoss5), 0, 0, 1, 5);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_OnCityLoss2), 0, 0, 1, 2);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_ResetMusicTimer), 0, 0, 0x78, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_ResetMusicTimer), 0, 0, 0x79, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Calamari_ResetMusicTimer), 0, 0, 0x7A, 1);
    return 0;
}

s32 Mission_Calamari_Update(f32 dt) {
    s32 cntA;
    s32 totalDestroyed;
    s32 cntB;
    s32 difficulty;

    cntA = Script_GetCounter(0xA);
    cntB = Script_GetCounter(0xB);
    totalDestroyed = cntA + cntB + Script_GetCounter(0xC);
    if (g_calamari_mission_ended == 0) {
        if ((Script_GetCounter(1) >= 0x19) && (Script_GetDifficulty() == 0)) {
            g_calamari_mission_ended = 1;
            Script_FailMission();
            Script_Say(0x250);
        }
        if (Script_GetCounter(1) >= 0x12) {
            difficulty = Script_GetDifficulty();
            if (difficulty == 1) {
                g_calamari_mission_ended = difficulty;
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
        if ((Script_GetCounter(2) >= 3) && (totalDestroyed == 0x14)) {
            g_calamari_mission_ended = 1;
            Script_WinMission();
            Script_SetBonusBit(2);
        }
        if ((g_calamari_dev_south_spotted == 0) && (Script_DistanceToActor("Dev_South") <= 15.0f)) {
            g_calamari_dev_south_spotted = 1;
            Script_SayDelayed(0x270, 0.0f);
            Script_SayDelayed(0x2AE, 1.0f);
        }
        if ((g_calamari_cleanup_cue_said == 0) && (totalDestroyed < 0x14) && (Script_GetCounter(2) == 3)) {
            g_calamari_cleanup_cue_said = 1;
            Script_SayDelayed(0x24F, 2.0f);
            Script_SayDelayed(0x2AD, 2.0f);
        }
    }
    Mission_Calamari_Song_Vara0(dt);
    return 0;
}

void Mission_Calamari_Song_Vara0(f32 dt) {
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
        g_calamari_music_timer -= dt;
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
    Script_SayDelayed(0x2AF, 0.0f);
    Script_SayDelayed(0x2B0, 0.0f);
}

void Mission_Calamari_OnCityLoss8(void) {
    Script_Say(0x48);
}

void Mission_Calamari_OnCityLoss5(void) {
    Script_SayDelayed(0x293, 0.0f);
}

void Mission_Calamari_OnCityLoss2(void) {
    Script_SayDelayed(0xBA, 0.0f);
}

void Mission_Calamari_ResetMusicTimer(void) {
    g_calamari_music_timer = 0.0f;
}

s32 Mission_Calamari_Start(void) {
    return 0;
}

s32 Mission_Calamari_End(void) {
    s32 cityLosses;

    cityLosses = Script_GetCounter(1);
    Script_SetByte7041de(0x5C - (cityLosses + Script_GetCounter(5)));
    return 0;
}
