/* Merged Pure-C TU: ovl0/game/craft_thruster_fx_2 (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_moseisley_intro_started;
extern s32 g_moseisley_intro_cue_said;
extern s32 g_moseisley_objectives_shown;
extern s32 g_moseisley_probe_alert_said;
extern s32 g_moseisley_wave_alert_said;
extern s32 g_moseisley_bombers_cutscene_done;
extern s32 g_moseisley_dialogue_cooldown;
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_DamageActor(const char *, s32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern f32 Script_GetTimer(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(const char *);
extern f32 Script_DistanceToActor(const char *);
extern s32 Script_GetActorHealth(const char *);
extern void Script_PlayJingle(s32);
extern s32 Script_SetCounter();
extern s32 Script_SetByte7041de();
void Mission_MosEisley_OnProbesClearedCue(void);
void Mission_MosEisley_OnAllTargetsCleared(void);

s32 Mission_MosEisley_Init(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SetObjectiveBit();
    extern f32 Script_SetTimer();

    g_moseisley_intro_started = 0;
    g_moseisley_intro_cue_said = 0;
    g_moseisley_objectives_shown = 0;
    g_moseisley_probe_alert_said = 0;
    g_moseisley_wave_alert_said = 0;
    g_moseisley_bombers_cutscene_done = 0;
    g_moseisley_dialogue_cooldown = 0;
    Script_SetFlag(0x61, 1);
    Script_SetFlag(0x62, 1);
    Script_SetFlag(5, 1);
    Script_AddEvent(&Mission_MosEisley_OnAllTargetsCleared, 0, 0, 1, 0x15);
    Script_AddEvent(&Mission_MosEisley_OnProbesClearedCue, 0, 0, 0x14, 1);
    Script_SetVar70406c(7.5f);
    Script_SetFlag(0x3C, 1);
    Script_SetTimer(2, 0);
    Script_SetObjectiveBit(1, 1);
    Script_SetObjectiveBit(1, 2);
    Script_SetObjectiveBit(1, 3);
    Script_SetObjectiveBit(1, 4);
    return 0;
}

s32 Mission_MosEisley_Update(void) {
    extern s32 Script_SetFlag(s32, s32);
    extern s32 Script_GetCounter(s32);
    extern void Script_SetObjectiveBit(s32, s32);
    extern f32 Script_SetTimer(s32, f32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(2) >= 3) {
        Script_FailMission();
        Script_SayDelayed(0x229, 0.3f);
        return 0;
    }
    if (Script_GetCounter(3) >= 9) {
        Script_FailMission();
        Script_SayDelayed(0x22A, 0.3f);
        return 0;
    }
    if (Script_GetCounter(0xA) >= 6) {
        Script_SetBonusBit(3);
        Script_SetBonusBit(4);
        Script_WinMission();
        return 0;
    }
    if (Script_GetTimer(2) >= 29.0f && Script_DistanceToActor("ROGUE_10") >= 32.0f && Script_GetActorHealth("ROGUE_10") > 0) {
        Script_DamageActor("ROGUE_10", 0x1E);
    }
    if (Script_GetTimer(6) >= 6.0f && Script_GetFlag(0x3C) == 1 && g_moseisley_bombers_cutscene_done == 1) {
        Script_SetFlag(0x3C, 0);
        Script_SetFlag(0x3D, 1);
    }
    if (Script_GetFlag(0x1F) == 1 && Script_GetFlag(0x18) == 1 && Script_GetFlag(0x19) == 1 && Script_GetFlag(0x33) == 0) {
        Script_SetFlag(0x33, 1);
    }
    if (Script_GetFlag(0x26) == 1 && Script_GetFlag(0x27) == 1 && Script_GetFlag(0x1B) == 1 && Script_GetFlag(0x1C) == 1 && Script_GetFlag(0x1D) == 1 && Script_GetFlag(0x34) == 0) {
        Script_SetFlag(0x34, 1);
    }
    if (Script_GetFlag(0x20) == 1 && Script_GetFlag(0x21) == 1 && Script_GetFlag(0x28) == 1 && Script_GetFlag(0x29) == 1 && Script_GetFlag(0x2A) == 1 && Script_GetFlag(0x2B) == 1 && Script_GetFlag(0x35) == 0) {
        Script_SetFlag(0x35, 1);
    }
    if (Script_GetFlag(0x22) == 1 && Script_GetFlag(0x23) == 1 && Script_GetFlag(0x2D) == 1 && Script_GetFlag(0x2E) == 1 && Script_GetFlag(0x2F) == 1 && Script_GetFlag(0x36) == 0) {
        Script_SetFlag(0x36, 1);
    }
    if (Script_GetFlag(0x24) == 1 && Script_GetFlag(0x25) == 1 && Script_GetFlag(0x37) == 0) {
        Script_SetFlag(0x37, 1);
    }
    if (Script_GetFlag(0x18) == 1 && Script_GetFlag(0x19) == 1 && Script_GetFlag(0x1A) == 0) {
        Script_SetFlag(0x1A, 1);
    }
    if (Script_GetFlag(0x1B) == 1 && Script_GetFlag(0x1C) == 1 && Script_GetFlag(0x1D) == 1 && Script_GetFlag(0x1E) == 0) {
        Script_SetFlag(0x1E, 1);
    }
    if (Script_GetFlag(0x28) == 1 && Script_GetFlag(0x29) == 1 && Script_GetFlag(0x2A) == 1 && Script_GetFlag(0x2B) == 1 && Script_GetFlag(0x2C) == 0) {
        Script_SetFlag(0x2C, 1);
    }
    if (Script_GetFlag(0x2D) == 1 && Script_GetFlag(0x2E) == 1 && Script_GetFlag(0x2F) == 1 && Script_GetFlag(0x30) == 0) {
        Script_SetFlag(0x30, 1);
    }
    if (g_moseisley_dialogue_cooldown == 1 && Script_GetTimer(7) >= 6.0f) {
        g_moseisley_dialogue_cooldown = 0;
    }
    if (g_moseisley_dialogue_cooldown == 0) {
        if (g_moseisley_intro_started == 0) {
            g_moseisley_intro_started = 1;
            g_moseisley_dialogue_cooldown = 1;
            Script_SetTimer(7, 5.0f);
            return 0;
        }
        if (g_moseisley_intro_started == 1 && g_moseisley_intro_cue_said == 0) {
            g_moseisley_intro_cue_said = 1;
            g_moseisley_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x224, 0.3f);
            return 0;
        }
        if (g_moseisley_intro_cue_said == 1 && g_moseisley_objectives_shown == 0) {
            g_moseisley_objectives_shown = 1;
            g_moseisley_dialogue_cooldown = 1;
            Script_SetTimer(7, 5.0f);
            Script_SetObjectiveBit(0, 1);
            Script_SetObjectiveBit(0, 2);
            return 0;
        }
        if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(5) == 0 && Script_GetFlag(0x1A) == 0 && g_moseisley_probe_alert_said == 0) {
            g_moseisley_probe_alert_said = 1;
            g_moseisley_dialogue_cooldown = 1;
            Script_SetTimer(7, 1.0f);
            Script_SayDelayed(0x225, 0.3f);
            return 0;
        }
        if (Script_GetFlag(0x16) == 1 && g_moseisley_wave_alert_said == 0) {
            g_moseisley_wave_alert_said = 1;
            g_moseisley_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1F0, 0.3f);
            return 0;
        }
        if (Script_GetCounter(1) >= 0x15 && g_moseisley_bombers_cutscene_done == 0) {
            g_moseisley_bombers_cutscene_done = 1;
            g_moseisley_dialogue_cooldown = 1;
            Script_SetBonusBit(1);
            Script_SetBonusBit(2);
            Script_PlayCutscene("CameraPosition_01");
            Script_SetTimer(6, 0.0f);
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x228, 2.0f);
            Script_SetObjectiveBit(0, 3);
            Script_SetObjectiveBit(0, 4);
            Script_PlayJingle(4);
        }
        return 0;
    }
    return 0;
}

void Mission_MosEisley_OnProbesClearedCue(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x26E, 0.3f);
    Script_SayDelayed(0x148, 0.3f);
    Script_SayDelayed(0x270, 0.3f);
}

void Mission_MosEisley_OnAllTargetsCleared(void) {
    Script_SetCounter(0x73, 6);
}

s32 Mission_MosEisley_Start(void) {
    return 0;
}

s32 Mission_MosEisley_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(2);
    Script_SetByte7041de(0x33 - (temp_s0 + Script_GetCounter(3)));
    return 0;
}
