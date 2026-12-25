/* Merged Pure-C TU: ovl0/levels/kessel1 (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_kessel1_train_spotted;
extern s32 g_kessel1_transport_spotted;
extern s32 g_kessel1_mission_failed;
extern s32 g_kessel1_mission_won;
extern s32 g_kessel1_train_music_enabled;
extern s32 g_kessel1_train_music_active;
extern f32 g_kessel1_train_music_timer;

extern s32 Script_SetByte7041de();
extern u8 Script_SetFlag(s32, s32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(void *);
extern void Script_SendToActor(void *, f32, s32, f32);
extern void Script_SayDelayed(s32, f32);
extern void Script_PlayJingle(s32);
extern void Script_QueueBoxSong();
extern s32 Script_AddEvent();
extern void Script_ForceBoxSong();
extern void Script_Say();
void Mission_Kessel1_Song_Vare4(f32 arg0);
void Mission_Kessel1_OnTrainCheckpoint1(void);
void Mission_Kessel1_OnTrainCheckpoint2(void);
void Mission_Kessel1_OnTrainCheckpoint3(void);
void Mission_Kessel1_Say26c_Say15c(void);
void Mission_Kessel1_ResetTrainMusicState(void);
static const char s_musicrng[] = "MUSICRNG_LevelSettings";


s32 Mission_KileII_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x80);
    Script_SetByte7041de(-(temp_s0 + Script_GetCounter(0x80)));
    return 0;
}

s32 Mission_Kessel1_Update(f32 arg0) {
    extern s32 Script_GetCounter(s32);
    extern void Script_SetObjectiveBit(s32, s32);
    extern f32 Script_DistanceToActor(void *);

    s32 temp_v0;
    s32 temp_v0_2;

    if ((Script_DistanceToActor("train_1_engine") <= 15.0f) && (g_kessel1_train_spotted == 0)) {
        g_kessel1_train_spotted = 1;
        Script_SetFlag(8, 1);
        Script_SetObjectiveBit(0, 1);
        Script_SayDelayed(0x15A, 0.0f);
        Script_SayDelayed(0x266, 2.0f);
        g_kessel1_train_music_enabled = 1;
    }
    if ((Script_DistanceToActor("imp_trans2") <= 10.0f) && (g_kessel1_transport_spotted == 0)) {
        g_kessel1_transport_spotted = 1;
        Script_SetFlag(6, 1);
        Script_SayDelayed(0x158, 0.0f);
        Script_SayDelayed(0x265, 2.0f);
        Script_SayDelayed(0xE2, 0.0f);
    }
    temp_v0 = Script_GetFlag(5);
    if ((temp_v0 == 1) && (g_kessel1_mission_failed == 0)) {
        g_kessel1_mission_failed = temp_v0;
        Script_FailMission();
        Script_PlayCutscene("camera1");
        Script_SayDelayed(0x267, 0.0f);
        Script_SendToActor("train_1_engine", 0.05f, 0, 5.0f);
        Script_PlayJingle(6);
    }
    temp_v0_2 = Script_GetCounter(3);
    if ((temp_v0_2 == 1) && (g_kessel1_mission_failed == 0)) {
        g_kessel1_mission_failed = temp_v0_2;
        Script_FailMission();
        Script_SayDelayed(0x15F, 0.0f);
        Script_SayDelayed(0xFD, 2.0f);
    }
    if ((Script_GetCounter(5) == 7) && (g_kessel1_mission_won == 0)) {
        g_kessel1_mission_won = 1;
        Script_WinMission();
        Script_SetBonusBit(1);
        Script_SetBonusBit(2);
        Script_SendToActor("train_1_engine", 0.025f, 0, 5.0f);
        Script_SayDelayed(0x11E, 1.0f);
        Script_SayDelayed(0x277, 0.0f);
    }
    Mission_Kessel1_Song_Vare4(arg0);
    return 0;
}

void Mission_Kessel1_Song_Vare4(f32 arg0) {
    extern f32 Script_DistanceToActor();

    f32 temp_f0;

    if (g_kessel1_train_music_enabled != 0) {
        if (Script_DistanceToActor("train_4_cargo") < 17.0f) {
            if (g_kessel1_train_music_active == 0) {
                g_kessel1_train_music_active = 1;
                Script_QueueBoxSong(s_musicrng, 1);
            }
            g_kessel1_train_music_timer = 5.0f;
            return;
        }
        if (g_kessel1_train_music_active != 0) {
            temp_f0 = g_kessel1_train_music_timer - arg0;
            g_kessel1_train_music_timer = temp_f0;
            if (temp_f0 <= 0.0f) {
                g_kessel1_train_music_active = 0;
                Script_QueueBoxSong(s_musicrng, 0);
            }
        }
    }
}

s32 Mission_Kessel1_Init(void) {
    extern s32 Script_SetObjectiveBit();

    g_kessel1_train_spotted = 0;
    g_kessel1_transport_spotted = 0;
    g_kessel1_mission_failed = 0;
    g_kessel1_mission_won = 0;
    g_kessel1_train_music_active = 0;
    g_kessel1_train_music_enabled = 0;
    g_kessel1_train_music_timer = 0.0f;
    Script_AddEvent(&Mission_Kessel1_OnTrainCheckpoint1, 0xA, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel1_OnTrainCheckpoint2, 0xC, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel1_OnTrainCheckpoint3, 0xE, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel1_Say26c_Say15c, 0, 0, 5, 2);
    Script_SetObjectiveBit(1, 1);
    Mission_Kessel1_ResetTrainMusicState();
    return 0;
}

s32 Mission_Kessel1_Start(void) {
    g_kessel1_train_music_timer = 0.0f;
    g_kessel1_train_music_active = 0;
    Script_ForceBoxSong(s_musicrng, 0);
    return 0;
}

s32 Mission_Kessel1_End(void) {
    extern s32 Script_GetCounter();

    Script_SetByte7041de(6 - Script_GetCounter(6));
    return 0;
}

void Mission_Kessel1_OnTrainCheckpoint1(void) {
    Script_Say(0x107);
}

void Mission_Kessel1_OnTrainCheckpoint2(void) {
    Script_Say(0xCC);
}

void Mission_Kessel1_OnTrainCheckpoint3(void) {
    Script_Say(0xE4);
}

void Mission_Kessel1_Say26c_Say15c(void) {
    Script_SayDelayed(0x26C, 0.0f);
    Script_SayDelayed(0x15C, 0.0f);
    Script_SendToActor("train_1_engine", 0.5f, 0, 5.0f);
}

void Mission_Kessel1_ResetTrainMusicState(void) {
    g_kessel1_train_music_active = 0;
    g_kessel1_train_music_enabled = 0;
}
