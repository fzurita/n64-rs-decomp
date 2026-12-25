/* Merged Pure-C TU: ovl0/levels/sullust (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_sullust_capacitors_cutscene_done;
extern s32 k_sullust_cut_camera_01;
extern s32 k_sullust_music_box_settings;

extern s32 Script_AddEvent(s32, u8, u8, u8, s32);
extern void Script_SetVar70406c(f32);
extern s32 Script_GetCounter(s32);
extern void Script_SetBonusBit(s32);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(void *);
extern void Script_SayDelayed(s32, f32);
extern void Script_QueueBoxSong(void *, s32);
extern void Script_PlayJingle(s32);
extern void Script_Say(s32);
void Mission_Sullust_OnFirstCapacitorDestroyed(void);
void Mission_Sullust_OnShieldTowerAlert(void);

s32 Mission_Sullust_Init(void) {
    g_sullust_capacitors_cutscene_done = 0;
    Script_SetVar70406c(7.5f);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Sullust_OnFirstCapacitorDestroyed), 0, 0, 0x32, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Sullust_OnShieldTowerAlert), 0, 0, 0x64, 1);
    return 0;
}

s32 Mission_Sullust_Start(void) {
    return 0;
}

s32 Mission_Sullust_End(void) {
    return 0;
}

s32 Mission_Sullust_Update(void) {
    if (Script_GetCounter(0x3C) > 0) {
        Script_WinMission();
    }
    if ((Script_GetCounter(0x32) == 0xC) && (g_sullust_capacitors_cutscene_done == 0)) {
        g_sullust_capacitors_cutscene_done = 1;
        Script_PlayCutscene(&k_sullust_cut_camera_01);
        Script_SetBonusBit(1);
        Script_SayDelayed(0xF5, 0.0f);
        Script_SayDelayed(0x172, 0.5f);
        Script_QueueBoxSong(&k_sullust_music_box_settings, 0);
        Script_PlayJingle(3);
    }
    return 0;
}

void Mission_Sullust_OnFirstCapacitorDestroyed(void) {
    Script_Say(0x171);
}

void Mission_Sullust_OnShieldTowerAlert(void) {
    Script_Say(0x2F2);
}
