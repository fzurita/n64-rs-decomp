/* Merged Pure-C TU: ovl0/levels/chandrila (17 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 g_chandrila_train_music_timer;
extern s32 g_chandrila_train_music_active;
extern s32 g_chandrila_train_music_enabled;
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_GetFlag();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern f32 Script_DistanceToActor(const char *);
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_SetFlag();
extern void Script_SetBonusBit(s32);
extern void Script_SendToActor(void *, f32, s32, f32);
extern s32 Script_SetByte7041de();
void Mission_Chandrila_Song_Var50(f32 arg0);
void Mission_Chandrila_OnTrainApproachCue(void);
void Mission_Chandrila_OnBuildingLoss2Cue(void);
void Mission_Chandrila_ScheduleCityCam1(void);
void Mission_Chandrila_CutsceneCityCam01_Say1d1_Jingle4_Etc(void);
void Mission_Chandrila_ScheduleAtstCam(void);
void Mission_Chandrila_CutsceneCameraATST_Say2ca_Jingle3(void);
void Mission_Chandrila_ScheduleCityCam2(void);
void Mission_Chandrila_CutsceneCityCam02_Say2a5_Jingle4(void);
void Mission_Chandrila_OnTrainEngagedCue(void);
void Mission_Chandrila_Bonus1(void);
void Mission_Chandrila_OnBombingRunCue(void);
void Mission_Chandrila_OnWalkersAlertCue(void);

s32 Mission_Chandrila_Init(void) {
    g_chandrila_train_music_timer = 0.0f;
    g_chandrila_train_music_active = 0;
    g_chandrila_train_music_enabled = 1;
    Script_SetVar70406c(7.5f);
    Script_AddEvent(&Mission_Chandrila_OnTrainApproachCue, 0xB, 1, 0, 0);
    Script_AddEvent(&Mission_Chandrila_OnBuildingLoss2Cue, 0, 0, 0xA, 2);
    Script_AddEvent(&Mission_Chandrila_ScheduleCityCam1, 0x3D, 1, 0, 0);
    Script_AddEvent(&Mission_Chandrila_Bonus1, 0x61, 1, 0, 0);
    Script_AddEvent(&Mission_Chandrila_OnTrainEngagedCue, 0xC, 1, 0, 0);
    Script_AddEvent(&Mission_Chandrila_ScheduleCityCam2, 0, 0, 0x20, 1);
    Script_AddEvent(&Mission_Chandrila_ScheduleAtstCam, 0, 0, 0x28, 3);
    Script_AddEvent(&Mission_Chandrila_OnBombingRunCue, 0x4D, 1, 0, 0);
    Script_AddEvent(&Mission_Chandrila_OnWalkersAlertCue, 0x5C, 1, 0, 0);
    return 0;
}

s32 Mission_Chandrila_Update(f32 arg0) {
    extern s32 Script_GetCounter();
    extern s32 Script_SayDelayed(s32, f32);

    if (Script_GetFlag(0x51) == 1) {
        Script_FailMission();
        Script_SayDelayed(0x5D, 0.0f);
        Script_SayDelayed(0x14B, 0.0f);
    }
    if (Script_GetCounter(0x14) >= 7) {
        Script_FailMission();
        Script_SayDelayed(0x5D, 0.0f);
        Script_SayDelayed(0x14B, 0.0f);
    }
    if (Script_GetCounter(0x1F) >= 3) {
        Script_FailMission();
        Script_SayDelayed(0x5D, 0.0f);
        Script_SayDelayed(0x14B, 0.0f);
    }
    if (Script_GetCounter(0xA) >= 4) {
        Script_FailMission();
        Script_SayDelayed(0x1D0, 0.0f);
    }
    if ((Script_GetCounter(0x20) > 0) && (Script_GetCounter(0x1E) >= 3) && (Script_GetFlag(0x61) == 1)) {
        Script_WinMission();
    }
    if (g_chandrila_train_music_enabled != 0) {
        Mission_Chandrila_Song_Var50(arg0);
    }
    return 0;
}
static const char s_city_cam_01[] = "City_Cam_01";
static const char s_musicrng[] = "MUSICRNG_LevelSettings";
static const char s_camera_at_st[] = "Camera_AT_ST";
static const char s_city_cam_02[] = "City_Cam_02";
static const char s_train_engine[] = "Train_Engine";


void Mission_Chandrila_Song_Var50(f32 arg0) {
    extern s32 Script_GetCounter(s32);
    extern void Script_QueueBoxSong(const char *, s32);
f32 d;
    if (Script_GetCounter(0x78) == 0) {
        d = Script_DistanceToActor("Train_Cargo_02");
    } else if (Script_GetCounter(0x79) == 0) {
        d = Script_DistanceToActor("Train_Cargo_01");
    } else {
        d = Script_DistanceToActor(s_train_engine);
    }
    if (d < 20.0f) {
        if (g_chandrila_train_music_active == 0) {
            g_chandrila_train_music_active = 1;
            Script_QueueBoxSong(s_musicrng, 1);
        }
        g_chandrila_train_music_timer = 10.0f;
    } else if (g_chandrila_train_music_active != 0) {
        g_chandrila_train_music_timer -= arg0;
        if (g_chandrila_train_music_timer <= 0.0f) {
            g_chandrila_train_music_active = 0;
            Script_QueueBoxSong(s_musicrng, 0);
        }
    }
}

void Mission_Chandrila_OnTrainApproachCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x37, 0.0f);
    Script_SayDelayed(0x11A, 0.0f);
    Script_SayDelayed(0xBF, 1.5f);
}

void Mission_Chandrila_OnBuildingLoss2Cue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x38, 0.0f);
    Script_SayDelayed(0x11A, 0.20000000298023224f);
}

void Mission_Chandrila_ScheduleCityCam1(void) {
    Script_AddDeferredCall(&Mission_Chandrila_CutsceneCityCam01_Say1d1_Jingle4_Etc, 1.5f);
}

void Mission_Chandrila_CutsceneCityCam01_Say1d1_Jingle4_Etc(void) {
    extern s32 Script_PlayCutscene();
    extern f32 Script_SayDelayed();
    extern void Script_QueueBoxSong();
    extern void Script_PlayJingle();
Script_PlayCutscene(s_city_cam_01);
    Script_SayDelayed(0x1D1, 0);
    Script_PlayJingle(4);
    Script_SetFlag(0x78, 1);
    g_chandrila_train_music_enabled = 0;
    Script_QueueBoxSong(s_musicrng, 0);
}

void Mission_Chandrila_ScheduleAtstCam(void) {
    Script_AddDeferredCall(&Mission_Chandrila_CutsceneCameraATST_Say2ca_Jingle3, 1.5f);
}

void Mission_Chandrila_CutsceneCameraATST_Say2ca_Jingle3(void) {
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    Script_PlayCutscene(s_camera_at_st);
    Script_SayDelayed(0x2CA, 5.0f);
    Script_PlayJingle(3);
}

void Mission_Chandrila_ScheduleCityCam2(void) {
    Script_AddDeferredCall(&Mission_Chandrila_CutsceneCityCam02_Say2a5_Jingle4, 0.20000000298023224f);
}

void Mission_Chandrila_CutsceneCityCam02_Say2a5_Jingle4(void) {
    extern s32 Script_PlayCutscene();
    extern f32 Script_SayDelayed();
    extern void Script_PlayJingle();

    Script_PlayCutscene(s_city_cam_02);
    Script_SayDelayed(0x2A5, 0);
    Script_PlayJingle(4);
}

void Mission_Chandrila_OnTrainEngagedCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x256, 0.0f);
}

void Mission_Chandrila_Bonus1(void) {
Script_SendToActor(s_train_engine, 0.0f, 0, 2.0f);
    Script_SetBonusBit(1);
}

void Mission_Chandrila_OnBombingRunCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xAB, 0.0f);
    Script_SayDelayed(0x11B, 0.0f);
}

void Mission_Chandrila_OnWalkersAlertCue(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x296, 0);
}

s32 Mission_Chandrila_Start(void) {
    return 0;
}

s32 Mission_Chandrila_End(void) {
    extern s32 Script_GetCounter();

    Script_SetByte7041de(4 - Script_GetCounter(0xA));
    return 0;
}
