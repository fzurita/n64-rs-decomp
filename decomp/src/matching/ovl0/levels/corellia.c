/* Merged Pure-C TU: ovl0/levels/corellia (33 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_corellia_mission_failed;
extern s32 g_corellia_loss_count;
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_DamageActor();
extern s32 Script_GetFlag();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_SetByte7041de(s32);
void Mission_Corellia_ScheduleGvtBldgCutscene(void);
void Mission_Corellia_Count1_Flag6_Flag27_Etc(void);
void Mission_Corellia_ClearGvtBldgFlag(void);
void Mission_Corellia_OnProbesSpawned(void);
void Mission_Corellia_OnProbesCleared(void);
void Mission_Corellia_OnAtptApproachCue(void);
void Mission_Corellia_OnBomberWaveCue(void);
void Mission_Corellia_OnTechCenterAlert(void);
void Mission_Corellia_ScheduleAtatIntro(void);
void Mission_Corellia_Later_Say4_Say236_Etc(void);
void Mission_Corellia_CutsceneCameraCM1_Countf_Flag8_Etc(void);
void Mission_Corellia_PlaySoloJingle(void);
void Mission_Corellia_EnableFinalWaveFlag(void);
void Mission_Corellia_EnableSoloEscortFlag(void);
void Mission_Corellia_OnAtatCutsceneDone(void);
void Mission_Corellia_ScheduleSoloCutscene(void);
void Mission_Corellia_OnSoloDialogue(void);
void Mission_Corellia_EnableSoloDialogueFlag(void);
void Mission_Corellia_ScheduleShuttleCutscene(void);
void Mission_Corellia_Flag13_Flag14_Count17_Etc(void);
void Mission_Corellia_OnShuttleEscortDone(void);
void Mission_Corellia_OnGvtUnderAttackCue(void);
void Mission_Corellia_OnSoloPostCutsceneCue(void);
void Mission_Corellia_OnAtatWarningCue(void);
void Mission_Corellia_DamageGvtBldgPrimary(void);
void Mission_Corellia_DamageTechCenterMain(void);
void Mission_Corellia_DamageGVTBLDGmain_e0ab4(void);
void Mission_Corellia_ClearShuttleFlag(void);

s32 Mission_Corellia_Init(void) {
    extern s32 Script_SetObjectiveBit();

    g_corellia_mission_failed = 0;
    g_corellia_loss_count = 0;
    Script_SetVar70406c(7.5f);
    Script_AddEvent(&Mission_Corellia_ScheduleShuttleCutscene, 0, 0, 0x19, 2);
    Script_AddEvent(&Mission_Corellia_OnGvtUnderAttackCue, 0x1A, 1, 0, 0);
    Script_AddEvent(&Mission_Corellia_OnAtatWarningCue, 0x1C, 1, 0, 0);
    Script_AddEvent(&Mission_Corellia_EnableSoloDialogueFlag, 0, 0, 0x12, 2);
    Script_AddEvent(&Mission_Corellia_OnTechCenterAlert, 0, 0, 5, 1);
    Script_AddEvent(&Mission_Corellia_ScheduleGvtBldgCutscene, 0, 0, 0x1D, 6);
    Script_AddEvent(&Mission_Corellia_OnProbesSpawned, 0, 0, 3, 1);
    Script_AddEvent(&Mission_Corellia_OnAtptApproachCue, 0, 0, 4, 1);
    Script_AddEvent(&Mission_Corellia_OnBomberWaveCue, 0, 0, 0xA, 1);
    Script_AddEvent(&Mission_Corellia_ScheduleSoloCutscene, 0, 0, 0xE, 4);
    Script_AddEvent(&Mission_Corellia_OnSoloDialogue, 0x11, 1, 0, 0);
    Script_AddEvent(&Mission_Corellia_ScheduleAtatIntro, 0, 0, 0x13, 8);
    Script_AddEvent(&Mission_Corellia_OnShuttleEscortDone, 0, 0, 0x15, 2);
    Script_AddEvent(&Mission_Corellia_DamageGvtBldgPrimary, 0x24, 1, 0, 0);
    Script_AddEvent(&Mission_Corellia_DamageTechCenterMain, 0x25, 1, 0, 0);
    Script_AddEvent(&Mission_Corellia_DamageGVTBLDGmain_e0ab4, 0x26, 1, 0, 0);
    Script_SetObjectiveBit(1, 1);
    Script_SetObjectiveBit(1, 2);
    Script_SetObjectiveBit(1, 3);
    Script_SetObjectiveBit(1, 4);
    Script_AddEvent(&Mission_Corellia_ClearShuttleFlag, 0, 0, 0x6F, 3);
    return 0;
}

s32 Mission_Corellia_Update(void) {
    extern s32 Script_GetCounter();
    extern s32 Script_SetBonusBit();
    extern s32 Script_SayDelayed(s32, f32);

    if ((Script_GetFlag(4) > 0) && (g_corellia_mission_failed == 0)) {
        g_corellia_mission_failed = 1;
        Script_FailMission();
        Script_DamageActor("Han_Solo_Stationary", 0x1869F);
        Script_DamageActor("Rieekan_Shuttle_Stationary", 0x1869F);
        Script_SayDelayed(0x140, 0.0f);
        Script_SayDelayed(0x14B, 0.5f);
    }
    if ((Script_GetFlag(0x12) > 0) && (g_corellia_mission_failed == 0)) {
        g_corellia_mission_failed = 1;
        Script_FailMission();
        Script_SayDelayed(0x237, 0.0f);
        Script_SayDelayed(6, 0.0f);
        Script_SayDelayed(0x5D, 0.5f);
    }
    if (Script_GetCounter(0x16) > 0) {
        Script_SetBonusBit(2);
        Script_SetBonusBit(3);
        Script_SetBonusBit(4);
        Script_WinMission();
        Script_SayDelayed(7, 0.0f);
    }
    if ((Script_GetFlag(0x15) > 0) && (g_corellia_mission_failed == 0)) {
        g_corellia_mission_failed = 1;
        Script_FailMission();
        Script_SayDelayed(0x56, 0.0f);
        Script_SayDelayed(0x5D, 0.5f);
    }
    return 0;
}
static const char s_cam_gvt_bldg[] = "Camera_Gvt_Bldg";
static const char s_cam_cm_1[] = "Camera_CM_1";
static const char s_cam_solo_new[] = "Camera_Solo_New";
static const char s_cam_hl_shuttle[] = "Camera_HL_Shuttle";
static const char s_gvt_bldg_main[] = "GVT_BLDG_main";
static const char s_tech_center_main[] = "Tech_Center_Main";


void Mission_Corellia_Flagb_Flagc_CutsceneCameraSoloNew_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_PlayCutscene(void *);
    extern s32 Script_SayDelayed(s32, f32);

    Script_SetFlag(0xB, 1);
    Script_SetFlag(0xC, 1);
    Script_PlayCutscene(s_cam_solo_new);
    Script_SayDelayed(0x1E8, 0.0f);
    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x156, 0.0f);
    Script_SayDelayed(0x8D, 1.0f);
    Script_SayDelayed(1, 0.0f);
    Script_SayDelayed(0x13D, 0.0f);
    Script_SayDelayed(0x8E, 0.0f);
    Script_AddDeferredCall(&Mission_Corellia_EnableSoloEscortFlag, 15.0f);
    Script_AddDeferredCall(&Mission_Corellia_EnableFinalWaveFlag, 16.0f);
    Script_AddDeferredCall(&Mission_Corellia_OnSoloPostCutsceneCue, 20.0f);
    Script_SetFlag(0x6F, 0);
    Script_AddDeferredCall(&Mission_Corellia_PlaySoloJingle, 6.0f);
}

void Mission_Corellia_ScheduleGvtBldgCutscene(void) {
    Script_AddDeferredCall(&Mission_Corellia_Count1_Flag6_Flag27_Etc, 3.0f);
}

void Mission_Corellia_Count1_Flag6_Flag27_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_AddCounter(s32, s32);
    extern s32 Script_SetObjectiveBit(s32, s32);
    extern s32 Script_SetBonusBit(s32);
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddCounter(1, 6);
    Script_SetFlag(6, 1);
    Script_SetFlag(0x27, 1);
    Script_PlayCutscene(s_cam_gvt_bldg);
    Script_SayDelayed(0x5A, 0.5f);
    Script_SayDelayed(0x235, 0.0f);
    Script_AddCounter(0xD, 1);
    Script_AddDeferredCall(&Mission_Corellia_ClearGvtBldgFlag, 2.0f);
    Script_SetBonusBit(1);
    Script_SetObjectiveBit(0, 2);
    Script_SetFlag(0x6E, 1);
}

void Mission_Corellia_ClearGvtBldgFlag(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(6, 0);
}

void Mission_Corellia_OnProbesSpawned(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x101, 0.0f);
    Script_AddDeferredCall(&Mission_Corellia_OnProbesCleared, 6.0f);
    Script_SetFlag(0x21, 1);
}

void Mission_Corellia_OnProbesCleared(void) {
    extern s32 Script_AddCounter();
    extern s32 Script_SetObjectiveBit();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SetObjectiveBit(0, 1);
    Script_SayDelayed(0x28D, 0.0f);
    Script_SayDelayed(0x11A, 0.2f);
    Script_SayDelayed(0x103, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_AddCounter(0xC, 1);
}

void Mission_Corellia_OnAtptApproachCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x275, 0.0f);
    Script_SayDelayed(0x234, 0.0f);
}

void Mission_Corellia_OnBomberWaveCue(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x233, 0);
}

void Mission_Corellia_OnTechCenterAlert(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x13C, 0.0f);
    Script_SayDelayed(0x5B, 2.5f);
}

void Mission_Corellia_ScheduleAtatIntro(void) {
    Script_AddDeferredCall(&Mission_Corellia_Later_Say4_Say236_Etc, 3.0f);
}

void Mission_Corellia_Later_Say4_Say236_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_SetObjectiveBit(s32, s32);
    extern s32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&Mission_Corellia_CutsceneCameraCM1_Countf_Flag8_Etc, 5.0f);
    Script_SayDelayed(4, 0.5f);
    Script_SayDelayed(0x236, 0.5f);
    Script_SetObjectiveBit(0, 3);
    Script_SetFlag(0x28, 1);
}

void Mission_Corellia_CutsceneCameraCM1_Countf_Flag8_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_AddCounter(s32, s32);
    extern s32 Script_PlayCutscene(void *);
    extern void Script_PlayJingle(s32);

    Script_PlayCutscene(s_cam_cm_1);
    Script_AddCounter(0xF, 1);
    Script_SetFlag(8, 1);
    Script_AddDeferredCall(&Mission_Corellia_OnAtatCutsceneDone, 8.0f);
    Script_SetFlag(0x6E, 0);
    Script_SetFlag(0x6F, 1);
    Script_PlayJingle(3);
}

void Mission_Corellia_PlaySoloJingle(void) {
    extern void Script_PlayJingle();

    Script_PlayJingle(5);
}

void Mission_Corellia_EnableFinalWaveFlag(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x1F, 1);
}

void Mission_Corellia_EnableSoloEscortFlag(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x10, 1);
}

void Mission_Corellia_OnAtatCutsceneDone(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(9, 1);
    Script_SetFlag(8, 0);
}

void Mission_Corellia_ScheduleSoloCutscene(void) {
    extern s32 Script_AddCounter(s32, s32);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x5C, 0.0f);
    Script_AddCounter(0x11, 1);
    Script_AddDeferredCall(&Mission_Corellia_Flagb_Flagc_CutsceneCameraSoloNew_Etc, 5.0f);
}

void Mission_Corellia_OnSoloDialogue(void) {
    extern s32 Script_AddCounter();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(3, 0.0f);
    Script_SayDelayed(2, 0.0f);
    Script_SayDelayed(0x8F, 0.0f);
    Script_AddCounter(0x14, 1);
}

void Mission_Corellia_EnableSoloDialogueFlag(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x11, 1);
}

void Mission_Corellia_ScheduleShuttleCutscene(void) {
    Script_AddDeferredCall(&Mission_Corellia_Flag13_Flag14_Count17_Etc, 3.0f);
}

void Mission_Corellia_Flag13_Flag14_Count17_Etc(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_AddCounter();
    extern s32 Script_PlayCutscene();
    extern f32 Script_SayDelayed();

    Script_SetFlag(0x13, 1);
    Script_SetFlag(0x14, 1);
    Script_AddCounter(0x17, 1);
    Script_PlayCutscene(s_cam_hl_shuttle);
    Script_SayDelayed(5, 0);
    Script_AddCounter(6, 1);
    Script_SetFlag(0x6F, 1);
}

void Mission_Corellia_OnShuttleEscortDone(void) {
    extern s32 Script_AddCounter();
    extern s32 Script_SetObjectiveBit();
    extern f32 Script_SayDelayed();

    Script_AddCounter(0x18, 1);
    Script_SayDelayed(0x29E, 0);
    Script_SetObjectiveBit(0, 4);
}

void Mission_Corellia_OnGvtUnderAttackCue(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2F3, 2.0f);
}

void Mission_Corellia_OnSoloPostCutsceneCue(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x29F, 0);
}

void Mission_Corellia_OnAtatWarningCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x126, 0.0f);
    Script_SayDelayed(0x127, 0.0f);
}

void Mission_Corellia_DamageGvtBldgPrimary(void) {
    Script_DamageActor(s_gvt_bldg_main, 0x3A98);
}

void Mission_Corellia_DamageTechCenterMain(void) {
    Script_DamageActor(s_tech_center_main, 0x32C8);
}

void Mission_Corellia_DamageGVTBLDGmain_e0ab4(void) {
    Script_DamageActor(s_gvt_bldg_main, 0x3A98);
}

void Mission_Corellia_ClearShuttleFlag(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x6F, 0);
}

s32 Mission_Corellia_Start(void) {
    return 0;
}

s32 Mission_Corellia_End(void) {
    extern s32 Script_GetCounter(s32);

    g_corellia_loss_count = Script_GetCounter(0x1B) + Script_GetCounter(0x1C);
    Script_SetByte7041de(0x64 - g_corellia_loss_count);
    return 0;
}
