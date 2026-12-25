/* Merged Pure-C TU: ovl0/levels/bonus3 (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_8009ad50;
extern s32 ovl0_D_8009ad60;
extern s32 ovl0_D_8009ad6c;
extern s32 ovl0_D_800fedd4;
extern s32 ovl0_D_800feddc;
extern s32 ovl0_D_800fedd0;
extern s32 ovl0_D_800fedd8;
extern s32 ovl0_D_8009ad80;
extern s32 ovl0_D_8009ad90;
extern s32 ovl0_D_8009ada4;
extern s32 ovl0_D_8009adbc;
extern s32 ovl0_D_8009add0;
extern s32 ovl0_D_8009ade8;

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

    if ((Script_GetActorHealth(&ovl0_D_8009ad50) < 0x41) && (ovl0_D_800fedd4 == 0)) {
        Script_FailMission();
        ovl0_D_800fedd4 = 1;
        Script_PlayCutscene(&ovl0_D_8009ad60);
        Script_SayDelayed(0x11, 0.0f);
        Script_SayDelayed(6, 0.0f);
        Script_AddDeferredCall(&Mission_Bonus3_Damagerebgenerator_e5c3b, 5.0f);
    }
    temp_v0 = Script_GetFlag(7);
    if ((temp_v0 == 1) && (ovl0_D_800fedd4 == 0)) {
        Script_FailMission();
        ovl0_D_800fedd4 = temp_v0;
        Script_PlayCutscene(&ovl0_D_8009ad60);
        Script_SayDelayed(0x11, 0.0f);
        Script_SayDelayed(6, 0.0f);
        Script_AddDeferredCall(&Mission_Bonus3_DestroyShieldGen, 5.0f);
    }
    if ((Script_GetCounter(4) == 8) && (ovl0_D_800feddc == 0)) {
        Script_WinMission();
        Script_PlayCutscene(&ovl0_D_8009ad6c);
        Script_SayDelayed(0x2BE, 0.0f);
        Script_SayDelayed(0x2BF, 1.0f);
        Script_SetBonusBit(3);
        Script_PlayJingle(7);
        ovl0_D_800feddc = 1;
    }
    return 0;
}

void Mission_Bonus3_Damagerebgenerator_e5c3b(void) {
    Script_DamageActor(&ovl0_D_8009ad50, 0x42);
}

void Mission_Bonus3_DestroyShieldGen(void) {
    Script_DamageActor(&ovl0_D_8009ad50, 0x321);
}

s32 Mission_Bonus3_Init(void) {
    extern f32 Script_SayDelayed();

    ovl0_D_800fedd4 = 0;
    ovl0_D_800fedd8 = 0;
    ovl0_D_800feddc = 0;
    ovl0_D_800fedd0 = 0;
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

    Script_PlayCutscene(&ovl0_D_8009ad80);
    Script_SayDelayed(0x126, 1.5f);
    Script_SayDelayed(0x127, 0.0f);
    Script_SayDelayed(0x137, 2.0f);
    Script_SetBonusBit(2);
    Script_ActorFollowPathB(&ovl0_D_8009ad90, &ovl0_D_8009ada4);
    Script_ActorFollowPathB(&ovl0_D_8009adbc, &ovl0_D_8009ada4);
    ovl0_D_800fedd8 = 1;
    Script_SetFlag(0x78, 1);
    ovl0_D_800fedd0 = 2;
    Script_QueueBoxSong(&ovl0_D_8009add0, 2);
    Script_PlayJingle(4);
}

void Mission_Bonus3_ScheduleRogueCutscene(void) {
    Script_AddDeferredCall(&Mission_Bonus3_CutsceneCameraonRogue_Say2bd_Say11a_Etc, 5.0f);
    ovl0_D_800fedd0 = 1;
    Script_QueueBoxSong(&ovl0_D_8009add0, 1);
}

void Mission_Bonus3_CutsceneCameraonRogue_Say2bd_Say11a_Etc(void) {
    extern s32 Script_SetBonusBit();
    extern s32 Script_PlayCutscene();
    extern s32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle();

    Script_PlayCutscene(&ovl0_D_8009ade8);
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

    if ((ovl0_D_800fedd8 == 0) && (Script_GetCounter(3) == 6)) {
        ovl0_D_800fedd8 = 1;
        Script_SayDelayed(0x226, 0);
    }
}
