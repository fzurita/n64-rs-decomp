/* Merged Pure-C TU: ovl0/game/craft_thruster_fx_3 (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_barkhesh_init_flag;
extern s32 g_barkhesh_mission_ended;
extern s32 g_barkhesh_unused_state;
extern s32 Script_AddEvent();
extern void Script_QueueBoxSong(void *, s32);
extern s32 Script_SetByte7041de();
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
void Mission_Barkhesh_OnConvoyLoss2(void);
void Mission_Barkhesh_Say4c_Say29c_Song(void);
void Mission_Barkhesh_OnTieWaveAlert(void);
void Mission_Barkhesh_OnTurretZoneCue(void);
void Mission_Barkhesh_OnCanyonAmbushCue(void);
void Mission_Barkhesh_OnConvoyLoss3(void);
void Mission_Barkhesh_OnFinalApproachCue(void);

s32 Mission_Barkhesh_Init(void) {
    extern f32 Script_SayDelayed(s32, f32);

    g_barkhesh_mission_ended = 0;
    g_barkhesh_unused_state = 0;
    g_barkhesh_init_flag = 1;
    Script_SayDelayed(0x2F, 2.0f);
    Script_SayDelayed(0x100, 0.0f);
    Script_AddEvent(&Mission_Barkhesh_OnConvoyLoss2, 0, 0, 0xD, 2);
    Script_AddEvent(&Mission_Barkhesh_OnConvoyLoss3, 0, 0, 0xD, 3);
    Script_AddEvent(&Mission_Barkhesh_Say4c_Say29c_Song, 7, 1, 0, 0);
    Script_AddEvent(&Mission_Barkhesh_OnTieWaveAlert, 0, 0, 0xA, 1);
    Script_AddEvent(&Mission_Barkhesh_OnTurretZoneCue, 0, 0, 0x32, 1);
    Script_AddEvent(&Mission_Barkhesh_OnCanyonAmbushCue, 5, 1, 0, 0);
    Script_AddEvent(&Mission_Barkhesh_OnFinalApproachCue, 0xE, 1, 0, 0);
    g_barkhesh_mission_ended = 0;
    g_barkhesh_unused_state = 0;
    return 0;
}

void Mission_Barkhesh_OnConvoyLoss2(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0xB, 0);
}

void Mission_Barkhesh_Say4c_Say29c_Song(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x4C, 0.0f);
    Script_SayDelayed(0x29C, 3.0f);
    Script_QueueBoxSong("MUSICRNG_ConvoyStart", 0);
}

void Mission_Barkhesh_OnTieWaveAlert(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x21C, 1.0f);
}

void Mission_Barkhesh_OnTurretZoneCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x4D, 0.5f);
}

void Mission_Barkhesh_OnCanyonAmbushCue(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F8, 0x3E99999A);
}

void Mission_Barkhesh_OnConvoyLoss3(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x22C, 0.5f);
}

void Mission_Barkhesh_OnFinalApproachCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x21C, 0.0f);
    Script_SayDelayed(0x4D, 2.0f);
}

s32 Mission_Barkhesh_Start(void) {
    return 0;
}

s32 Mission_Barkhesh_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = Script_GetCounter(0x28);
    temp_s1 = Script_GetCounter(0xD);
    Script_SetByte7041de(0x13 - (temp_s0 + temp_s1 + Script_GetCounter(0x29)));
    return 0;
}

s32 Mission_Barkhesh_Update(void) {
    extern s32 Script_GetCounter(s32);
    extern void Script_SayDelayed(s32, f32);

    s32 temp_v0;

    if (g_barkhesh_mission_ended == 0) {
        if (Script_GetCounter(0xD) >= 5) {
            Script_FailMission();
            Script_SayDelayed(0x50, 1.0f);
            g_barkhesh_mission_ended = 1;
        }
        temp_v0 = Script_GetFlag(6);
        if (temp_v0 == 1) {
            g_barkhesh_mission_ended = temp_v0;
            Script_WinMission();
            Script_SetBonusBit(1);
        }
    }
    return 0;
}
