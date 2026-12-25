/* Merged Pure-C TU: ovl0/levels/kessel2 (44 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_kessel2_mission_failed;
extern s32 g_kessel2_shuttle_hp35_warned;
extern s32 g_kessel2_shuttle_hp15_warned;
extern s32 g_kessel2_shuttle_hp2_warned;
extern s32 g_kessel2_loss_count;
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_SetBonusBit();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern f32 Script_GetActorAiValue();
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_PlayCutscene();
extern s32 Script_SetByte7041de(s32);
void Mission_Kessel2_OnShieldGenDestroyed(void);
void Mission_Kessel2_OnPrisonArrival(void);
void Mission_Kessel2_ScheduleGenCutscene(void);
void Mission_Kessel2_Say13_Say252_Later_Etc(void);
void Mission_Kessel2_Flag20_CutsceneCameraGen_Flage(void);
void Mission_Kessel2_ScheduleBonusCheck(void);
void Mission_Kessel2_Say14_Count6_Bonus2_Etc(void);
void Mission_Kessel2_OnPrisonBlock1Freed(void);
void Mission_Kessel2_OnPrisonBlock2Freed(void);
void Mission_Kessel2_OnPrisonBlock3Freed(void);
void Mission_Kessel2_OnEvacLaunchCue(void);
void Mission_Kessel2_OnEvacEscaped(void);
void Mission_Kessel2_OnWave1Alert(void);
void Mission_Kessel2_OnShuttleUnderAttack(void);
void Mission_Kessel2_Wave1Start(void);
void Mission_Kessel2_Wave1Step1(void);
void Mission_Kessel2_Wave1Step2(void);
void Mission_Kessel2_Wave1Step3(void);
void Mission_Kessel2_Wave1Step4(void);
void Mission_Kessel2_Wave1Complete(void);
void Mission_Kessel2_Wave2Start(void);
void Mission_Kessel2_Wave2Step1(void);
void Mission_Kessel2_Wave2Step2(void);
void Mission_Kessel2_Wave2Step3(void);
void Mission_Kessel2_Wave2Step4(void);
void Mission_Kessel2_Wave2Complete(void);
void Mission_Kessel2_Wave3Start(void);
void Mission_Kessel2_Wave3Step1(void);
void Mission_Kessel2_Wave3Step2(void);
void Mission_Kessel2_Wave3Step3(void);
void Mission_Kessel2_Wave3Step4(void);
void Mission_Kessel2_Wave3Complete(void);
void Mission_Kessel2_Wave4Start(void);
void Mission_Kessel2_Wave4Step1(void);
void Mission_Kessel2_Wave4Step2(void);
void Mission_Kessel2_Wave4Step3(void);
void Mission_Kessel2_Wave4Step4(void);
void Mission_Kessel2_Wave4Complete(void);
void Mission_Kessel2_OnShuttleClearCue(void);
void Mission_Kessel2_OnBonusTriggerFlag(void);

s32 Mission_Kessel2_Init(void) {
    extern s32 Script_SetObjectiveBit();

    g_kessel2_mission_failed = 0;
    g_kessel2_shuttle_hp35_warned = 0;
    g_kessel2_shuttle_hp15_warned = 0;
    g_kessel2_shuttle_hp2_warned = 0;
    g_kessel2_loss_count = 0;
    Script_SetVar70406c(7.5f);
    Script_AddEvent(&Mission_Kessel2_OnShieldGenDestroyed, 0, 0, 1, 1);
    Script_AddEvent(&Mission_Kessel2_OnPrisonArrival, 0, 0, 2, 1);
    Script_AddEvent(&Mission_Kessel2_ScheduleGenCutscene, 0, 0, 3, 1);
    Script_AddEvent(&Mission_Kessel2_ScheduleBonusCheck, 0, 0, 4, 1);
    Script_AddEvent(&Mission_Kessel2_OnPrisonBlock1Freed, 7, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel2_OnPrisonBlock2Freed, 8, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel2_OnPrisonBlock3Freed, 9, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel2_OnEvacLaunchCue, 0xA, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel2_OnEvacEscaped, 0xB, 1, 0, 0);
    Script_AddEvent(&Mission_Kessel2_OnShuttleUnderAttack, 0, 0, 8, 1);
    Script_AddEvent(&Mission_Kessel2_OnWave1Alert, 0, 0, 7, 3);
    Script_AddEvent(&Mission_Kessel2_Wave1Start, 0, 0, 7, 3);
    Script_AddEvent(&Mission_Kessel2_Wave2Start, 0, 0, 0x20, 1);
    Script_AddEvent(&Mission_Kessel2_Wave3Start, 0, 0, 0xB, 3);
    Script_AddEvent(&Mission_Kessel2_Wave4Start, 0, 0, 0xE, 3);
    Script_AddEvent(&Mission_Kessel2_OnShuttleClearCue, 0x23, 1, 0, 0);
    Script_SetObjectiveBit(1, 2);
    Script_AddEvent(&Mission_Kessel2_OnBonusTriggerFlag, 2, 1, 0, 0);
    return 0;
}

s32 Mission_Kessel2_Update(void) {
    extern s32 Script_GetFlag();
    extern s32 Script_GetCounter();
    extern f32 Script_SayDelayed();

    if ((g_kessel2_mission_failed == 0) && (Script_GetCounter(5) > 0)) {
        g_kessel2_mission_failed = 1;
        Script_FailMission();
        Script_SayDelayed(0x164, 0);
    }
    if (Script_GetFlag(0xD) > 0) {
        Script_WinMission();
        Script_SetBonusBit(1);
    }
    if ((Script_GetActorAiValue("Evac_Shuttle") < 35.0f) && (g_kessel2_shuttle_hp35_warned == 0)) {
        g_kessel2_shuttle_hp35_warned = 1;
        Script_SayDelayed(0xB, 0);
    }
    if ((Script_GetActorAiValue("Evac_Shuttle") < 15.0f) && (g_kessel2_shuttle_hp15_warned == 0)) {
        g_kessel2_shuttle_hp15_warned = 1;
        Script_SayDelayed(0x1A, 0);
    }
    if ((Script_GetActorAiValue("Evac_Shuttle") < 2.0f) && (g_kessel2_shuttle_hp2_warned == 0)) {
        g_kessel2_shuttle_hp2_warned = 1;
        Script_SayDelayed(0x1C, 0);
    }
    return 0;
}

void Mission_Kessel2_OnShieldGenDestroyed(void) {
    extern s32 Script_SetFlag();
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x10E, 0);
    Script_SetFlag(0xF, 1);
    Script_SetFlag(0x18, 1);
    Script_SetFlag(0x19, 1);
    Script_SetFlag(0x1A, 1);
    Script_SetFlag(0x1B, 1);
    Script_SetFlag(0x1C, 1);
    Script_SetFlag(0x1D, 1);
    Script_SetFlag(0x1E, 1);
    Script_SetFlag(0x1F, 1);
    Script_SetFlag(0x21, 1);
}

void Mission_Kessel2_OnPrisonArrival(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x26D, 1.5f);
    Script_SayDelayed(0x12, 0.0f);
}

void Mission_Kessel2_ScheduleGenCutscene(void) {
    Script_AddDeferredCall(&Mission_Kessel2_Say13_Say252_Later_Etc, 1.0f);
}

void Mission_Kessel2_Say13_Say252_Later_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_GetFlag(s32);
    extern s32 Script_SetObjectiveBit(s32, s32);
    extern f32 Script_SayDelayed(s32, f32);

    if ((Script_GetFlag(2) == 0) && (Script_GetFlag(6) == 1)) {
        Script_SayDelayed(0x13, 0.5f);
        Script_SayDelayed(0x252, 0.0f);
        Script_AddDeferredCall(&Mission_Kessel2_Flag20_CutsceneCameraGen_Flage, 5.0f);
        Script_SetFlag(0x21, 0);
        Script_SetObjectiveBit(0, 2);
    }
}

void Mission_Kessel2_Flag20_CutsceneCameraGen_Flage(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x20, 1);
    Script_PlayCutscene("Camera_Gen");
    Script_SetFlag(0xE, 1);
}

void Mission_Kessel2_ScheduleBonusCheck(void) {
    Script_AddDeferredCall(&Mission_Kessel2_Say14_Count6_Bonus2_Etc, 4.0f);
}

void Mission_Kessel2_Say14_Count6_Bonus2_Etc(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_GetFlag();
    extern s32 Script_AddCounter();
    extern f32 Script_SayDelayed();

    s32 temp_v0;

    temp_v0 = Script_GetFlag(2);
    if ((temp_v0 == 1) && (Script_GetFlag(6) == temp_v0)) {
        Script_SayDelayed(0x14, 0);
        Script_AddCounter(6, 1);
        Script_SetBonusBit(2);
        Script_SetFlag(0x21, 0);
    }
}

void Mission_Kessel2_OnPrisonBlock1Freed(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    Script_SayDelayed(0x16, 0.0f);
    Script_SayDelayed(0x2EB, 2.0f);
    Script_SetFlag(0x79, 1);
    Script_PlayJingle(5);
}

void Mission_Kessel2_OnPrisonBlock2Freed(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    Script_SayDelayed(0x16, 0.0f);
    Script_SayDelayed(0x2EB, 2.0f);
    Script_SetFlag(0x7A, 1);
    Script_PlayJingle(5);
}

void Mission_Kessel2_OnPrisonBlock3Freed(void) {
    extern s32 Script_SetFlag();
    extern f32 Script_SayDelayed();
    extern void Script_PlayJingle();

    Script_SayDelayed(0x16, 0);
    Script_SetFlag(0x7B, 1);
    Script_PlayJingle(5);
}

void Mission_Kessel2_OnEvacLaunchCue(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x17, 0);
}

void Mission_Kessel2_OnEvacEscaped(void) {
    extern s32 Script_SetFlag();
    extern f32 Script_SayDelayed();
    extern void Script_PlayJingle();

    Script_SayDelayed(0x18, 0);
    Script_SetFlag(0x7C, 1);
    Script_PlayJingle(7);
}

void Mission_Kessel2_OnWave1Alert(void) {
    extern f32 Script_SayDelayed();

    if (g_kessel2_mission_failed == 0) {
        Script_SayDelayed(7, 0);
    }
}

void Mission_Kessel2_OnShuttleUnderAttack(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xB, 0.0f);
    Script_SayDelayed(0x1B, 1.0f);
}

void Mission_Kessel2_Wave1Start(void) {
    Script_AddDeferredCall(&Mission_Kessel2_Wave1Step1, 1.0f);
}

void Mission_Kessel2_Wave1Step1(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x10, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave1Step2, 1.0f);
}

void Mission_Kessel2_Wave1Step2(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x13, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave1Step3, 13.0f);
}

void Mission_Kessel2_Wave1Step3(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x11, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave1Step4, 1.0f);
}

void Mission_Kessel2_Wave1Step4(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x12, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave1Complete, 15.0f);
}

void Mission_Kessel2_Wave1Complete(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x14, 1);
}

void Mission_Kessel2_Wave2Start(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&Mission_Kessel2_Wave2Step1, 1.0f);
    Script_SayDelayed(0x274, 0.0f);
}

void Mission_Kessel2_Wave2Step1(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x14, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave2Step2, 1.0f);
}

void Mission_Kessel2_Wave2Step2(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x17, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave2Step3, 15.0f);
}

void Mission_Kessel2_Wave2Step3(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x15, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave2Step4, 1.0f);
}

void Mission_Kessel2_Wave2Step4(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x16, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave2Complete, 22.0f);
}

void Mission_Kessel2_Wave2Complete(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x15, 1);
}

void Mission_Kessel2_Wave3Start(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&Mission_Kessel2_Wave3Step1, 1.0f);
    Script_SayDelayed(7, 0.0f);
}

void Mission_Kessel2_Wave3Step1(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x18, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave3Step2, 1.0f);
}

void Mission_Kessel2_Wave3Step2(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1B, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave3Step3, 15.0f);
}

void Mission_Kessel2_Wave3Step3(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x19, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave3Step4, 1.0f);
}

void Mission_Kessel2_Wave3Step4(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1A, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave3Complete, 19.0f);
}

void Mission_Kessel2_Wave3Complete(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x16, 1);
}

void Mission_Kessel2_Wave4Start(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&Mission_Kessel2_Wave4Step1, 1.0f);
    Script_SayDelayed(7, 0.0f);
}

void Mission_Kessel2_Wave4Step1(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1C, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave4Step2, 1.0f);
}

void Mission_Kessel2_Wave4Step2(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1F, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave4Step3, 30.0f);
}

void Mission_Kessel2_Wave4Step3(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1D, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave4Step4, 1.0f);
}

void Mission_Kessel2_Wave4Step4(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1E, 1);
    Script_AddDeferredCall(&Mission_Kessel2_Wave4Complete, 38.0f);
}

void Mission_Kessel2_Wave4Complete(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x17, 1);
}

void Mission_Kessel2_OnShuttleClearCue(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x299, 0);
}

void Mission_Kessel2_OnBonusTriggerFlag(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x78, 1);
}

s32 Mission_Kessel2_Start(void) {
    return 0;
}

s32 Mission_Kessel2_End(void) {
    extern s32 Script_GetCounter(s32);

    g_kessel2_loss_count = Script_GetCounter(0x25) + Script_GetCounter(0x26);
    Script_SetByte7041de(0x26 - g_kessel2_loss_count);
    return 0;
}
