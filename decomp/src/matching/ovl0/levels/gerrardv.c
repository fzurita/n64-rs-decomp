/* Merged Pure-C TU: ovl0/levels/gerrardv (21 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_gerrardv_yachts_escaped;
extern s32 g_gerrardv_kasan_cue_said;
extern s32 g_gerrardv_escort_cleared_said;
extern s32 g_gerrardv_intro_warn_armed;
extern s32 g_gerrardv_ywing1_damage_armed;
extern s32 g_gerrardv_fail_triggered;
extern s32 g_gerrardv_ywing2_damage_queued;
extern s32 g_gerrardv_ywing3_damage_queued;
extern s32 k_gerrardv_cut_camera;
extern s32 k_gerrardv_actor_y_wing_uno;
extern s32 k_gerrardv_path_y_wing_intercity;
extern s32 k_gerrardv_actor_y_wing_dos;
extern s32 k_gerrardv_actor_y_wing_tres;
extern s32 k_gerrardv_actor_cut_tie_int1;
extern s32 k_gerrardv_actor_cut_tie_int2;

extern s32 Script_AddEvent();
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_GetFlag(s32);
extern s32 Script_SetBonusBit(s32);
extern s32 Script_FailMission(void);
extern s32 Script_WinMission(void);
extern s32 Script_SetFlag(s32, u8);
extern s32 Script_PlayCutscene(void *);
extern void Script_PlayJingle(s32);
extern f32 Script_ActorFollowPathB();
extern s32 Script_DamageActor();
extern s32 Script_SetByte7041de();
void Mission_GerrardV_OnPatrolAlert(void);
void Mission_GerrardV_OnYacht1Lost(void);
void Mission_GerrardV_OnYacht2Lost(void);
void Mission_GerrardV_OnYacht3Lost(void);
void Mission_GerrardV_OnEscortWaveCleared(void);
void Mission_GerrardV_OnYachtEscaped(void);
void Mission_GerrardV_CutsceneCutCamera_Say238_Say30_Etc(void);
void Mission_GerrardV_PathYWinguno_PathYWingdos_PathYWingtres(void);
void Mission_GerrardV_Damagecuttieint1_Damagecuttieint2(void);
void Mission_GerrardV_Say27_Bonus3_Vara8(void);
void Mission_GerrardV_OnTownDefenseCue(void);
void Mission_GerrardV_OnKasanMoorIntro(void);
void Mission_GerrardV_ArmYWing1Damage(void);
void Mission_GerrardV_ArmIntroWarning(void);
void Mission_GerrardV_DamageYWing1(void);
void Mission_GerrardV_DamageYWing2(void);
void Mission_GerrardV_DamageYWing3(void);

s32 Mission_GerrardV_Init(void) {
    extern f32 Script_SayDelayed(s32, f32);

    g_gerrardv_yachts_escaped = 0;
    g_gerrardv_kasan_cue_said = 0;
    g_gerrardv_escort_cleared_said = 0;
    g_gerrardv_intro_warn_armed = 0;
    g_gerrardv_ywing1_damage_armed = 0;
    g_gerrardv_fail_triggered = 0;
    g_gerrardv_ywing2_damage_queued = 0;
    g_gerrardv_ywing3_damage_queued = 0;
    Script_AddEvent(&Mission_GerrardV_OnPatrolAlert, 0xA, 1, 0, 0);
    Script_AddEvent(&Mission_GerrardV_OnYachtEscaped, 0x1E, 1, 0, 0);
    Script_AddEvent(&Mission_GerrardV_OnKasanMoorIntro, 2, 1, 0, 0);
    Script_AddEvent(&Mission_GerrardV_CutsceneCutCamera_Say238_Say30_Etc, 0xC, 1, 0, 0);
    Script_AddEvent(&Mission_GerrardV_OnYacht1Lost, 0, 0, 0xF, 1);
    Script_AddEvent(&Mission_GerrardV_OnYacht2Lost, 0, 0, 0xF, 2);
    Script_AddEvent(&Mission_GerrardV_OnYacht3Lost, 0, 0, 0xF, 3);
    Script_AddEvent(&Mission_GerrardV_OnEscortWaveCleared, 0, 0, 0x1D, 2);
    Script_AddEvent(&Mission_GerrardV_Say27_Bonus3_Vara8, 3, 1, 0, 0);
    Script_AddEvent(&Mission_GerrardV_OnTownDefenseCue, 4, 1, 0, 0);
    Script_AddDeferredCall(&Mission_GerrardV_ArmIntroWarning, 7.0f);
    Script_SayDelayed(0x2A2, 2.0f);
    return 0;
}

s32 Mission_GerrardV_Update(void) {
    extern s32 Script_GetCounter(s32);
    extern void Script_Say(s32);
    extern f32 Script_SayDelayed(s32, f32);

    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;

    if (Script_GetCounter(0x10) >= 3) {
        Script_FailMission();
    }
    if (Script_GetCounter(0xF) >= 3) {
        Script_FailMission();
    }
    if ((Script_GetCounter(0x1C) > 0) && (g_gerrardv_yachts_escaped == 1)) {
        Script_WinMission();
        Script_SetBonusBit(1);
        Script_SetBonusBit(2);
    }
    temp_v0 = Script_GetFlag(0xC);
    if (temp_v0 == 1) {
        temp_v0_2 = Script_GetFlag(0x20);
        if ((temp_v0_2 == temp_v0) && (g_gerrardv_kasan_cue_said == 0)) {
            g_gerrardv_kasan_cue_said = temp_v0_2;
            Script_SayDelayed(0x31, 2.0f);
            Script_SayDelayed(0x143, 0.5f);
        }
    }
    if ((Script_GetCounter(0x1D) >= 3) && (Script_GetCounter(0x1E) >= 3) && (g_gerrardv_escort_cleared_said == 0)) {
        g_gerrardv_escort_cleared_said = 1;
        Script_Say(7);
    }
    temp_v0_3 = Script_GetFlag(0x1A);
    if ((temp_v0_3 == 1) && (g_gerrardv_fail_triggered == 0)) {
        g_gerrardv_fail_triggered = temp_v0_3;
        Script_FailMission();
        Script_Say(0xC);
    }
    if (Script_GetFlag(0xC) == 0) {
        temp_v0_4 = Script_GetCounter(0x1F);
        if ((temp_v0_4 == 1) && (g_gerrardv_intro_warn_armed == temp_v0_4)) {
            Script_SayDelayed(0xB, 1.0f);
            Script_AddDeferredCall(&Mission_GerrardV_ArmYWing1Damage, 5.0f);
            g_gerrardv_intro_warn_armed = 0;
        }
    }
    if ((Script_GetFlag(0xC) == 0) && (Script_GetCounter(0x1F) == 2) && (g_gerrardv_ywing1_damage_armed == 1)) {
        g_gerrardv_ywing1_damage_armed = 0;
        Script_AddDeferredCall(&Mission_GerrardV_DamageYWing1, 2.0f);
    }
    if ((Script_GetFlag(0xC) == 0) && (Script_GetCounter(0x1F) == 3) && (g_gerrardv_ywing2_damage_queued == 0)) {
        g_gerrardv_ywing2_damage_queued = 1;
        Script_AddDeferredCall(&Mission_GerrardV_DamageYWing2, 2.0f);
    }
    if ((Script_GetFlag(0xC) == 0) && (Script_GetCounter(0x1F) == 5) && (g_gerrardv_ywing3_damage_queued == 0)) {
        g_gerrardv_ywing3_damage_queued = 1;
        Script_AddDeferredCall(&Mission_GerrardV_DamageYWing3, 2.0f);
    }
    return 0;
}

void Mission_GerrardV_OnPatrolAlert(void) {
    extern void Script_Say();

    Script_Say(0xA);
}

void Mission_GerrardV_OnYacht1Lost(void) {
    extern s32 Script_GetCounter(s32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(0x1E) >= 3) {
        Script_SayDelayed(0xB, 1.0f);
    } else {
        Script_SayDelayed(0xB, 1.0f);
        Script_SayDelayed(0x2A1, 0.0f);
    }
}

void Mission_GerrardV_OnYacht2Lost(void) {
    extern s32 Script_GetCounter(s32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(0x1E) >= 3) {
        Script_SayDelayed(0x33, 0.5f);
    } else {
        Script_SayDelayed(0x33, 0.5f);
        Script_SayDelayed(0x2A1, 0.0f);
    }
}

void Mission_GerrardV_OnYacht3Lost(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x34, 1.0f);
}

void Mission_GerrardV_OnEscortWaveCleared(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x28, 0.75f);
}

void Mission_GerrardV_OnYachtEscaped(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x27, 1.0f);
}

void Mission_GerrardV_CutsceneCutCamera_Say238_Say30_Etc(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_PlayCutscene(&k_gerrardv_cut_camera);
    Script_SayDelayed(0x238, 0.0f);
    Script_SayDelayed(0x30, 0.0f);
    Script_SayDelayed(0x142, 0.0f);
    Script_AddDeferredCall(&Mission_GerrardV_PathYWinguno_PathYWingdos_PathYWingtres, 2.0f);
    Script_AddDeferredCall(&Mission_GerrardV_Damagecuttieint1_Damagecuttieint2, 7.0f);
    Script_PlayJingle(3);
    Script_SetFlag(0x6F, 1);
}

void Mission_GerrardV_PathYWinguno_PathYWingdos_PathYWingtres(void) {
    Script_ActorFollowPathB(&k_gerrardv_actor_y_wing_uno, &k_gerrardv_path_y_wing_intercity);
    Script_ActorFollowPathB(&k_gerrardv_actor_y_wing_dos, &k_gerrardv_path_y_wing_intercity);
    Script_ActorFollowPathB(&k_gerrardv_actor_y_wing_tres, &k_gerrardv_path_y_wing_intercity);
}

void Mission_GerrardV_Damagecuttieint1_Damagecuttieint2(void) {
    Script_DamageActor(&k_gerrardv_actor_cut_tie_int1, 2);
    Script_DamageActor(&k_gerrardv_actor_cut_tie_int2, 2);
}

void Mission_GerrardV_Say27_Bonus3_Vara8(void) {
    extern f32 Script_SayDelayed(s32, f32);

    g_gerrardv_yachts_escaped = 1;
    Script_SayDelayed(0x27, 2.0f);
    Script_SetBonusBit(3);
}

void Mission_GerrardV_OnTownDefenseCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x32, 2.0f);
}

void Mission_GerrardV_OnKasanMoorIntro(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xFE, 1.0f);
}

void Mission_GerrardV_ArmYWing1Damage(void) {
    g_gerrardv_ywing1_damage_armed = 1;
}

void Mission_GerrardV_ArmIntroWarning(void) {
    g_gerrardv_intro_warn_armed = 1;
}

void Mission_GerrardV_DamageYWing1(void) {
    Script_DamageActor(&k_gerrardv_actor_y_wing_uno, 0xD3);
}

void Mission_GerrardV_DamageYWing2(void) {
    Script_DamageActor(&k_gerrardv_actor_y_wing_dos, 0xD3);
}

void Mission_GerrardV_DamageYWing3(void) {
    Script_DamageActor(&k_gerrardv_actor_y_wing_tres, 0xD3);
}

s32 Mission_GerrardV_Start(void) {
    return 0;
}

s32 Mission_GerrardV_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x28);
    Script_SetByte7041de(6 - (temp_s0 + Script_GetCounter(0xF)));
    return 0;
}
