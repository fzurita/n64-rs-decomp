/* Merged Pure-C TU: ovl0/levels/bonus3 (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 k_bonus3_actor_reb_generator;
extern s32 k_bonus3_cut_camera_fail;
extern s32 k_bonus3_cut_camera_win_1;
extern s32 g_bonus3_fail_triggered;
extern s32 g_bonus3_win_triggered;
extern s32 g_bonus3_music_stage;
extern s32 g_bonus3_atat_cue_done;
extern s32 k_bonus3_cut_camera_on_atat;
extern s32 k_bonus3_actor_wingman_speeder1;
extern s32 k_bonus3_path_wingman_to_big_battle;
extern s32 k_bonus3_actor_wingman_speeder2;
extern s32 k_bonus3_music_box_settings;
extern s32 k_bonus3_cut_camera_on_rogue;

extern s32 Script_GetFlag(s32);
extern s32 Script_FailMission(void);
extern s32 Script_WinMission(void);
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_GetActorHealth(void *);
extern s32 Script_DamageActor();
extern s32 Script_AddEvent();
extern s32 Script_SetFlag(s32, u8);
extern f32 Script_ActorFollowPathB(void *, void *);
extern void Script_QueueBoxSong(void *, s32);
void Mission_Bonus3_Damagerebgenerator_e5c3b(void);
void Mission_Bonus3_DestroyShieldGen(void);
void Mission_Bonus3_ScheduleAtatCutscene(void);
void Mission_Bonus3_CutsceneCameraonATAT_Say126_Say127_Etc(void);
void Mission_Bonus3_ScheduleRogueCutscene(void);
void Mission_Bonus3_CutsceneCameraonRogue_Say2bd_Say11a_Etc(void);
void Mission_Bonus3_OnAtstWaveCue(void);
void Mission_Bonus3_OnProbeWaveCue(void);
void Mission_Bonus3_OnWalkersAdvancingCue(void);

s32 Mission_Bonus3_Update(void) {
    extern s32 Script_GetCounter(s32);
    extern s32 Script_SetBonusBit(s32);
    extern s32 Script_PlayCutscene(void *);
    extern s32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    s32 temp_v0;

    if ((Script_GetActorHealth(&k_bonus3_actor_reb_generator) < 0x41) && (g_bonus3_fail_triggered == 0)) {
        Script_FailMission();
        g_bonus3_fail_triggered = 1;
        Script_PlayCutscene(&k_bonus3_cut_camera_fail);
        Script_SayDelayed(0x11, 0.0f);
        Script_SayDelayed(6, 0.0f);
        Script_AddDeferredCall(&Mission_Bonus3_Damagerebgenerator_e5c3b, 5.0f);
    }
    temp_v0 = Script_GetFlag(7);
    if ((temp_v0 == 1) && (g_bonus3_fail_triggered == 0)) {
        Script_FailMission();
        g_bonus3_fail_triggered = temp_v0;
        Script_PlayCutscene(&k_bonus3_cut_camera_fail);
        Script_SayDelayed(0x11, 0.0f);
        Script_SayDelayed(6, 0.0f);
        Script_AddDeferredCall(&Mission_Bonus3_DestroyShieldGen, 5.0f);
    }
    if ((Script_GetCounter(4) == 8) && (g_bonus3_win_triggered == 0)) {
        Script_WinMission();
        Script_PlayCutscene(&k_bonus3_cut_camera_win_1);
        Script_SayDelayed(0x2BE, 0.0f);
        Script_SayDelayed(0x2BF, 1.0f);
        Script_SetBonusBit(3);
        Script_PlayJingle(7);
        g_bonus3_win_triggered = 1;
    }
    return 0;
}

void Mission_Bonus3_Damagerebgenerator_e5c3b(void) {
    Script_DamageActor(&k_bonus3_actor_reb_generator, 0x42);
}

void Mission_Bonus3_DestroyShieldGen(void) {
    Script_DamageActor(&k_bonus3_actor_reb_generator, 0x321);
}

s32 Mission_Bonus3_Init(void) {
    extern f32 Script_SayDelayed();

    g_bonus3_fail_triggered = 0;
    g_bonus3_atat_cue_done = 0;
    g_bonus3_win_triggered = 0;
    g_bonus3_music_stage = 0;
    Script_AddEvent(&Mission_Bonus3_ScheduleAtatCutscene, 0, 0, 2, 3);
    Script_AddEvent(&Mission_Bonus3_OnAtstWaveCue, 0, 0, 3, 4);
    Script_AddEvent(&Mission_Bonus3_ScheduleRogueCutscene, 0, 0, 3, 6);
    Script_AddEvent(&Mission_Bonus3_OnWalkersAdvancingCue, 6, 1, 0, 0);
    Script_AddEvent(&Mission_Bonus3_OnProbeWaveCue, 0, 0, 4, 4);
    Script_SayDelayed(0x2BC, 0);
    return 0;
}

s32 Mission_Bonus3_Start(void) {
    return 0;
}

s32 Mission_Bonus3_End(void) {
    return 0;
}

void Mission_Bonus3_ScheduleAtatCutscene(void) {
    Script_AddDeferredCall(&Mission_Bonus3_CutsceneCameraonATAT_Say126_Say127_Etc, 3.0f);
}

void Mission_Bonus3_CutsceneCameraonATAT_Say126_Say127_Etc(void) {
    extern s32 Script_SetBonusBit(s32);
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    Script_PlayCutscene(&k_bonus3_cut_camera_on_atat);
    Script_SayDelayed(0x126, 1.5f);
    Script_SayDelayed(0x127, 0.0f);
    Script_SayDelayed(0x137, 2.0f);
    Script_SetBonusBit(2);
    Script_ActorFollowPathB(&k_bonus3_actor_wingman_speeder1, &k_bonus3_path_wingman_to_big_battle);
    Script_ActorFollowPathB(&k_bonus3_actor_wingman_speeder2, &k_bonus3_path_wingman_to_big_battle);
    g_bonus3_atat_cue_done = 1;
    Script_SetFlag(0x78, 1);
    g_bonus3_music_stage = 2;
    Script_QueueBoxSong(&k_bonus3_music_box_settings, 2);
    Script_PlayJingle(4);
}

void Mission_Bonus3_ScheduleRogueCutscene(void) {
    Script_AddDeferredCall(&Mission_Bonus3_CutsceneCameraonRogue_Say2bd_Say11a_Etc, 5.0f);
    g_bonus3_music_stage = 1;
    Script_QueueBoxSong(&k_bonus3_music_box_settings, 1);
}

void Mission_Bonus3_CutsceneCameraonRogue_Say2bd_Say11a_Etc(void) {
    extern s32 Script_SetBonusBit();
    extern s32 Script_PlayCutscene();
    extern s32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle();

    Script_PlayCutscene(&k_bonus3_cut_camera_on_rogue);
    Script_SayDelayed(0x2BD, 1.0f);
    Script_SayDelayed(0x11A, 0.0f);
    Script_SayDelayed(0x11B, 0.0f);
    Script_SetBonusBit(1);
    Script_PlayJingle(3);
}

void Mission_Bonus3_OnAtstWaveCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x21C, 0.5f);
    Script_SayDelayed(0x13E, 0.0f);
}

void Mission_Bonus3_OnProbeWaveCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x230, 0.5f);
    Script_SayDelayed(0x13A, 0.0f);
}

void Mission_Bonus3_OnWalkersAdvancingCue(void) {
    extern s32 Script_GetCounter();
    extern f32 Script_SayDelayed();

    if ((g_bonus3_atat_cue_done == 0) && (Script_GetCounter(3) == 6)) {
        g_bonus3_atat_cue_done = 1;
        Script_SayDelayed(0x226, 0);
    }
}
