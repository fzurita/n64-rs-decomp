/* Merged Pure-C TU: ovl0/levels/gerrardv (21 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fec50;
extern s32 ovl0_D_800fec54;
extern s32 ovl0_D_800fec58;
extern s32 ovl0_D_800fec5c;
extern s32 ovl0_D_800fec60;
extern s32 ovl0_D_800fec64;
extern s32 ovl0_D_800fec68;
extern s32 ovl0_D_800fec6c;
extern s32 ovl0_D_8009a960;
extern s32 ovl0_D_8009a96c;
extern s32 ovl0_D_8009a978;
extern s32 ovl0_D_8009a98c;
extern s32 ovl0_D_8009a998;
extern s32 ovl0_D_8009a9a4;
extern s32 ovl0_D_8009a9b4;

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

    ovl0_D_800fec50 = 0;
    ovl0_D_800fec54 = 0;
    ovl0_D_800fec58 = 0;
    ovl0_D_800fec5c = 0;
    ovl0_D_800fec60 = 0;
    ovl0_D_800fec64 = 0;
    ovl0_D_800fec68 = 0;
    ovl0_D_800fec6c = 0;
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
    if ((Script_GetCounter(0x1C) > 0) && (ovl0_D_800fec50 == 1)) {
        Script_WinMission();
        Script_SetBonusBit(1);
        Script_SetBonusBit(2);
    }
    temp_v0 = Script_GetFlag(0xC);
    if (temp_v0 == 1) {
        temp_v0_2 = Script_GetFlag(0x20);
        if ((temp_v0_2 == temp_v0) && (ovl0_D_800fec54 == 0)) {
            ovl0_D_800fec54 = temp_v0_2;
            Script_SayDelayed(0x31, 2.0f);
            Script_SayDelayed(0x143, 0.5f);
        }
    }
    if ((Script_GetCounter(0x1D) >= 3) && (Script_GetCounter(0x1E) >= 3) && (ovl0_D_800fec58 == 0)) {
        ovl0_D_800fec58 = 1;
        Script_Say(7);
    }
    temp_v0_3 = Script_GetFlag(0x1A);
    if ((temp_v0_3 == 1) && (ovl0_D_800fec64 == 0)) {
        ovl0_D_800fec64 = temp_v0_3;
        Script_FailMission();
        Script_Say(0xC);
    }
    if (Script_GetFlag(0xC) == 0) {
        temp_v0_4 = Script_GetCounter(0x1F);
        if ((temp_v0_4 == 1) && (ovl0_D_800fec5c == temp_v0_4)) {
            Script_SayDelayed(0xB, 1.0f);
            Script_AddDeferredCall(&Mission_GerrardV_ArmYWing1Damage, 5.0f);
            ovl0_D_800fec5c = 0;
        }
    }
    if ((Script_GetFlag(0xC) == 0) && (Script_GetCounter(0x1F) == 2) && (ovl0_D_800fec60 == 1)) {
        ovl0_D_800fec60 = 0;
        Script_AddDeferredCall(&Mission_GerrardV_DamageYWing1, 2.0f);
    }
    if ((Script_GetFlag(0xC) == 0) && (Script_GetCounter(0x1F) == 3) && (ovl0_D_800fec68 == 0)) {
        ovl0_D_800fec68 = 1;
        Script_AddDeferredCall(&Mission_GerrardV_DamageYWing2, 2.0f);
    }
    if ((Script_GetFlag(0xC) == 0) && (Script_GetCounter(0x1F) == 5) && (ovl0_D_800fec6c == 0)) {
        ovl0_D_800fec6c = 1;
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

    Script_PlayCutscene(&ovl0_D_8009a960);
    Script_SayDelayed(0x238, 0.0f);
    Script_SayDelayed(0x30, 0.0f);
    Script_SayDelayed(0x142, 0.0f);
    Script_AddDeferredCall(&Mission_GerrardV_PathYWinguno_PathYWingdos_PathYWingtres, 2.0f);
    Script_AddDeferredCall(&Mission_GerrardV_Damagecuttieint1_Damagecuttieint2, 7.0f);
    Script_PlayJingle(3);
    Script_SetFlag(0x6F, 1);
}

void Mission_GerrardV_PathYWinguno_PathYWingdos_PathYWingtres(void) {
    Script_ActorFollowPathB(&ovl0_D_8009a96c, &ovl0_D_8009a978);
    Script_ActorFollowPathB(&ovl0_D_8009a98c, &ovl0_D_8009a978);
    Script_ActorFollowPathB(&ovl0_D_8009a998, &ovl0_D_8009a978);
}

void Mission_GerrardV_Damagecuttieint1_Damagecuttieint2(void) {
    Script_DamageActor(&ovl0_D_8009a9a4, 2);
    Script_DamageActor(&ovl0_D_8009a9b4, 2);
}

void Mission_GerrardV_Say27_Bonus3_Vara8(void) {
    extern f32 Script_SayDelayed(s32, f32);

    ovl0_D_800fec50 = 1;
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
    ovl0_D_800fec60 = 1;
}

void Mission_GerrardV_ArmIntroWarning(void) {
    ovl0_D_800fec5c = 1;
}

void Mission_GerrardV_DamageYWing1(void) {
    Script_DamageActor(&ovl0_D_8009a96c, 0xD3);
}

void Mission_GerrardV_DamageYWing2(void) {
    Script_DamageActor(&ovl0_D_8009a98c, 0xD3);
}

void Mission_GerrardV_DamageYWing3(void) {
    Script_DamageActor(&ovl0_D_8009a998, 0xD3);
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
