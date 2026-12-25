/* Merged Pure-C TU: ovl0/levels/chandrila (17 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 ovl0_D_800fed30;
extern s32 ovl0_D_800fed34;
extern s32 ovl0_D_800fed38;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_GetFlag();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern f32 Script_DistanceToActor(const char *);
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_SetFlag();
extern void Script_SetBonusBit(s32);
extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern s32 ovl0_func_800b907c();
void Mission_Chandrila_Song_Var50(f32 arg0);
void ovl0_func_800f8b70(void);
void ovl0_func_800f8bb4(void);
void ovl0_func_800f8be4(void);
void Mission_Chandrila_CutsceneCityCam01_Say1d1_Jingle4_Etc(void);
void ovl0_func_800f8c60(void);
void Mission_Chandrila_CutsceneCameraATST_Say2ca_Jingle3(void);
void ovl0_func_800f8cb8(void);
void Mission_Chandrila_CutsceneCityCam02_Say2a5_Jingle4(void);
void ovl0_func_800f8d14(void);
void Mission_Chandrila_Bonus1(void);
void ovl0_func_800f8d80(void);
void ovl0_func_800f8db8(void);

s32 ovl0_func_800f87e0(void) {
    ovl0_D_800fed30 = 0.0f;
    ovl0_D_800fed34 = 0;
    ovl0_D_800fed38 = 1;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f8b70, 0xB, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8bb4, 0, 0, 0xA, 2);
    ovl0_func_800b90fc(&ovl0_func_800f8be4, 0x3D, 1, 0, 0);
    ovl0_func_800b90fc(&Mission_Chandrila_Bonus1, 0x61, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8d14, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8cb8, 0, 0, 0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f8c60, 0, 0, 0x28, 3);
    ovl0_func_800b90fc(&ovl0_func_800f8d80, 0x4D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8db8, 0x5C, 1, 0, 0);
    return 0;
}

s32 ovl0_func_800f892c(f32 arg0) {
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
    if (ovl0_D_800fed38 != 0) {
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
        if (ovl0_D_800fed34 == 0) {
            ovl0_D_800fed34 = 1;
            Script_QueueBoxSong(s_musicrng, 1);
        }
        ovl0_D_800fed30 = 10.0f;
    } else if (ovl0_D_800fed34 != 0) {
        ovl0_D_800fed30 -= arg0;
        if (ovl0_D_800fed30 <= 0.0f) {
            ovl0_D_800fed34 = 0;
            Script_QueueBoxSong(s_musicrng, 0);
        }
    }
}

void ovl0_func_800f8b70(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x37, 0.0f);
    Script_SayDelayed(0x11A, 0.0f);
    Script_SayDelayed(0xBF, 1.5f);
}

void ovl0_func_800f8bb4(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x38, 0.0f);
    Script_SayDelayed(0x11A, 0.20000000298023224f);
}

void ovl0_func_800f8be4(void) {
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
    ovl0_D_800fed38 = 0;
    Script_QueueBoxSong(s_musicrng, 0);
}

void ovl0_func_800f8c60(void) {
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

void ovl0_func_800f8cb8(void) {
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

void ovl0_func_800f8d14(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x256, 0.0f);
}

void Mission_Chandrila_Bonus1(void) {
ovl0_func_800b9244(s_train_engine, 0.0f, 0, 2.0f);
    Script_SetBonusBit(1);
}

void ovl0_func_800f8d80(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xAB, 0.0f);
    Script_SayDelayed(0x11B, 0.0f);
}

void ovl0_func_800f8db8(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x296, 0);
}

s32 ovl0_func_800f8dd8(void) {
    return 0;
}

s32 ovl0_func_800f8de0(void) {
    extern s32 Script_GetCounter();

    ovl0_func_800b907c(4 - Script_GetCounter(0xA));
    return 0;
}
