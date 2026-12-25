/* Merged Pure-C TU: ovl0/levels/taloraan (26 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 Script_AddEvent(s32, u8, u8, u8, s32);
extern void Script_SetVar70406c(f32);
extern void Script_Say(s32);
extern s32 Script_AddCounter(s32, s32);
extern s32 Script_GetCounter(s32);
extern void Script_SetByte7041de(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_SayDelayed(s32, f32);
void Mission_Taloraan_OnZone1Speech(void);
void Mission_Taloraan_OnFriendlyFireWarn(void);
void Mission_Taloraan_OnZone3Speech(void);
void Mission_Taloraan_OnZone4Speech(void);
void Mission_Taloraan_OnZone5Speech(void);
void Mission_Taloraan_OnZone6Speech(void);
void Mission_Taloraan_OnPlatform1Cleared(void);
void Mission_Taloraan_OnPlatform2Cleared(void);
void Mission_Taloraan_OnPlatform3Cleared(void);
void Mission_Taloraan_OnPlatform4Cleared(void);
void Mission_Taloraan_OnPlatform5Cleared(void);
void Mission_Taloraan_OnPlatform6Cleared(void);
void Mission_Taloraan_OnPlatform1Partial(void);
void Mission_Taloraan_OnPlatform5Bonus(void);
void Mission_Taloraan_OnGasLossWarn4(void);
void Mission_Taloraan_OnPlatform4PostCue(void);
void Mission_Taloraan_OnGasLossWarn1(void);
void Mission_Taloraan_OnGasLossWarn7(void);
void Mission_Taloraan_OnTurretWave2Cue(void);
void Mission_Taloraan_OnTurretWave1Cue(void);
void Mission_Taloraan_OnInterceptorWaveCue(void);
void Mission_Taloraan_OnBonusTargetCue(void);

s32 Mission_Taloraan_Init(void) {
    Script_SetVar70406c(7.5f);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform1Cleared), 0, 0, 0x32, 9);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform2Cleared), 0, 0, 0x31, 7);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform3Cleared), 0, 0, 0x35, 0xA);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform4Cleared), 0, 0, 0x36, 0xC);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform5Cleared), 0, 0, 0x37, 9);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform6Cleared), 0, 0, 0x38, 6);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform1Partial), 0, 0, 0x32, 3);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform5Bonus), 0, 0, 0x37, 0x18);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnGasLossWarn4), 0, 0, 0x33, 4);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnGasLossWarn7), 0, 0, 0x33, 7);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnGasLossWarn1), 0, 0, 0x33, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnTurretWave1Cue), 0, 0, 0x28, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnTurretWave2Cue), 0, 0, 0x29, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnInterceptorWaveCue), 0, 0, 0x2D, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnPlatform4PostCue), 0, 0, 0x36, 0xC);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnZone1Speech), 0, 0, 0x64, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnFriendlyFireWarn), 0, 0, 0x65, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnZone3Speech), 0, 0, 0x66, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnZone4Speech), 0, 0, 0x67, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnZone5Speech), 0, 0, 0x68, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnZone6Speech), 0, 0, 0x69, 1);
    Script_AddEvent(F5_PTR_ADDR(&Mission_Taloraan_OnBonusTargetCue), 0, 0, 0x74, 1);
    return 0;
}

void Mission_Taloraan_OnZone1Speech(void) {
    Script_Say(0x11F);
}

void Mission_Taloraan_OnFriendlyFireWarn(void) {
    Script_Say(0x217);
}

void Mission_Taloraan_OnZone3Speech(void) {
    Script_Say(0xAA);
}

void Mission_Taloraan_OnZone4Speech(void) {
    Script_Say(0xB6);
}

void Mission_Taloraan_OnZone5Speech(void) {
    Script_Say(0xC4);
}

void Mission_Taloraan_OnZone6Speech(void) {
    Script_Say(0xAA);
}

void Mission_Taloraan_OnPlatform1Cleared(void) {
    Script_Say(0x21E);
    Script_AddCounter(0x63, 1);
}

void Mission_Taloraan_OnPlatform2Cleared(void) {
    Script_Say(0x21D);
    Script_AddCounter(0x63, 1);
}

void Mission_Taloraan_OnPlatform3Cleared(void) {
    Script_Say(0xE5);
    Script_AddCounter(0x63, 1);
}

void Mission_Taloraan_OnPlatform4Cleared(void) {
    Script_Say(0x21E);
    Script_AddCounter(0x63, 1);
}

void Mission_Taloraan_OnPlatform5Cleared(void) {
    Script_Say(0xB1);
    Script_AddCounter(0x63, 1);
}

void Mission_Taloraan_OnPlatform6Cleared(void) {
    Script_Say(0x21D);
    Script_AddCounter(0x63, 1);
}

void Mission_Taloraan_OnPlatform1Partial(void) {
    Script_Say(0x21C);
}

void Mission_Taloraan_OnPlatform5Bonus(void) {
    Script_Say(0x259);
}

void Mission_Taloraan_OnGasLossWarn4(void) {
    Script_Say(0xEC);
}

void Mission_Taloraan_OnPlatform4PostCue(void) {
    Script_SayDelayed(0xEE, 1.5f);
}

void Mission_Taloraan_OnGasLossWarn1(void) {
    Script_Say(0x167);
}

void Mission_Taloraan_OnGasLossWarn7(void) {
    Script_Say(0xC4);
}

void Mission_Taloraan_OnTurretWave2Cue(void) {
    Script_Say(0xEA);
}

void Mission_Taloraan_OnTurretWave1Cue(void) {
    Script_SayDelayed(0x244, 0.0f);
    Script_SayDelayed(0xEB, 0.5f);
}

void Mission_Taloraan_OnInterceptorWaveCue(void) {
    Script_SayDelayed(0x246, 0.0f);
    Script_SayDelayed(0xED, 0.5f);
}

void Mission_Taloraan_OnBonusTargetCue(void) {
    Script_SayDelayed(0x159, 0.0f);
}

s32 Mission_Taloraan_Start(void) {
    return 0;
}

s32 Mission_Taloraan_End(void) {
    Script_SetByte7041de(1 - Script_GetCounter(0x73));
    return 0;
}

s32 Mission_Taloraan_Update(void) {
    if (Script_GetCounter(0x63) >= 6) {
        Script_WinMission();
        Script_SayDelayed(0x21D, 0.0f);
    }
    if (Script_GetCounter(0x33) >= 0xA) {
        Script_FailMission();
        Script_SayDelayed(0x55, 0.0f);
    }
    return 0;
}
