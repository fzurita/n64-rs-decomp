/* Merged Pure-C TU: ovl0/levels/bonus1 (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_bonus1_intro_said;
extern s32 g_bonus1_race_ended;
extern s32 g_bonus1_altitude_warn_active;
extern s32 g_bonus1_ring1_missed_fail;
extern s32 g_bonus1_ring2_missed_fail;
extern s32 g_bonus1_ring3_missed_fail;
extern s32 g_bonus1_music_place;
extern s32 g_bonus1_finish_jingle_played;

extern s32 Script_SetFlag(s32, u8);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern s32 Script_GetCounter(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern s32 Script_IsRetry(void);
extern void Script_SetByte7041de(s32);
extern s32 Script_AddDeferredCall(void *, f32);
extern void Script_PlayCutscene(void *);
extern f32 Script_GetPlayerHeight(void);
extern void Script_Say(s32);
extern void Script_SayDelayed(s32, f32);
extern void Script_QueueBoxSong(const char *, s32);
extern void Script_PlayJingle(s32);
void Mission_Bonus1_ResetAltitudeWarn(void);
void Mission_Bonus1_UpdateMusic(f32 dt);

s32 Mission_Bonus1_Update(f32 dt) {
    s32 finishFlag;
    s32 loseBronzeTier;
    s32 loseSilverFlag;
    s32 loseSilverTier;
    s32 finishFailFlag;
    s32 ring1Missed;
    s32 ring2Missed;
    s32 ring3Missed;
    s32 goldTierFlag;
    s32 finishSilverFlag;
    s32 silverTierFlag;
    s32 finishBronzeFlag;
    s32 bronzeTierFlag;
    s32 loseGoldFlag;
    s32 loseGoldTier;
    s32 loseBronzeFlag;

    if ((Script_IsRetry() == 0) && (g_bonus1_intro_said == 0)) {
        g_bonus1_intro_said = 1;
        Script_SayDelayed(0x17E, 0.0f);
        Script_SayDelayed(0x17F, 0.0f);
        Script_SayDelayed(0x26A, 0.0f);
        Script_SayDelayed(0x39, 0.0f);
        Script_SayDelayed(0x180, 0.0f);
        Script_SayDelayed(0x252, 0.0f);
    }
    finishFlag = Script_GetFlag(3);
    if (finishFlag == 1) {
        goldTierFlag = Script_GetFlag(7);
        if ((goldTierFlag == finishFlag) && (g_bonus1_race_ended == 0)) {
            Script_WinMission();
            Script_PlayCutscene("Camera_Win");
            Script_SayDelayed(0x182, 0.0f);
            Script_SayDelayed(0x253, 0.0f);
            Script_SayDelayed(0x148, 0.0f);
            Script_SetFlag(0xB, 1);
            Script_SetByte7041de(3);
            g_bonus1_race_ended = goldTierFlag;
        }
    }
    finishSilverFlag = Script_GetFlag(3);
    if (finishSilverFlag == 1) {
        silverTierFlag = Script_GetFlag(8);
        if ((silverTierFlag == finishSilverFlag) && (g_bonus1_race_ended == 0)) {
            Script_WinMission();
            Script_PlayCutscene("Camera_Win");
            Script_SayDelayed(0x181, 0.0f);
            Script_SetFlag(0xB, 1);
            Script_SetByte7041de(2);
            g_bonus1_race_ended = silverTierFlag;
        }
    }
    finishBronzeFlag = Script_GetFlag(3);
    if (finishBronzeFlag == 1) {
        bronzeTierFlag = Script_GetFlag(9);
        if ((bronzeTierFlag == finishBronzeFlag) && (g_bonus1_race_ended == 0)) {
            Script_WinMission();
            Script_PlayCutscene("Camera_Win");
            Script_SayDelayed(0x181, 0.0f);
            Script_SetFlag(0xB, 1);
            Script_SetByte7041de(1);
            g_bonus1_race_ended = bronzeTierFlag;
        }
    }
    loseGoldFlag = Script_GetFlag(5);
    if (loseGoldFlag == 1) {
        loseGoldTier = Script_GetFlag(7);
        if ((loseGoldTier == loseGoldFlag) && (g_bonus1_race_ended == 0)) {
            Script_FailMission();
            Script_PlayCutscene("Camera_Lose");
            Script_SayDelayed(0x3A, 0.0f);
            Script_SetFlag(0xA, 1);
            Script_SetByte7041de(0);
            g_bonus1_race_ended = loseGoldTier;
        }
    }
    loseBronzeFlag = Script_GetFlag(4);
    if (loseBronzeFlag == 1) {
        loseBronzeTier = Script_GetFlag(9);
        if ((loseBronzeTier == loseBronzeFlag) && (g_bonus1_race_ended == 0)) {
            Script_FailMission();
            Script_PlayCutscene("Camera_Lose");
            Script_SayDelayed(0x3A, 0.0f);
            Script_SetFlag(0xA, 1);
            Script_SetByte7041de(0);
            g_bonus1_race_ended = loseBronzeTier;
        }
    }
    loseSilverFlag = Script_GetFlag(6);
    if (loseSilverFlag == 1) {
        loseSilverTier = Script_GetFlag(8);
        if ((loseSilverTier == loseSilverFlag) && (g_bonus1_race_ended == 0)) {
            Script_FailMission();
            Script_PlayCutscene("Camera_Lose");
            Script_SayDelayed(0x3A, 0.0f);
            Script_SayDelayed(0x143, 0.0f);
            Script_SetFlag(0xA, 1);
            Script_SetByte7041de(0);
            g_bonus1_race_ended = loseSilverTier;
        }
    }
    finishFailFlag = Script_GetFlag(3);
    if ((finishFailFlag == 1) && (Script_GetFlag(8) == 0) && (Script_GetFlag(9) == 0) && (Script_GetFlag(7) == 0) && (g_bonus1_race_ended == 0)) {
        Script_FailMission();
        Script_PlayCutscene("Camera_Lose");
        Script_SayDelayed(0x26B, 0.0f);
        Script_SayDelayed(0x3A, 0.0f);
        g_bonus1_race_ended = finishFailFlag;
        Script_SetFlag(0xA, 1);
        Script_SetByte7041de(0);
    }
    if ((Script_GetPlayerHeight() < -24.0f) && (g_bonus1_altitude_warn_active == 0)) {
        g_bonus1_altitude_warn_active = 1;
        Script_Say(0x26B);
        Script_AddCounter(2, 1);
        Script_AddDeferredCall(&Mission_Bonus1_ResetAltitudeWarn, 1.5f);
    }
    if (Script_GetCounter(2) >= 2) {
        Script_FailMission();
        Script_PlayCutscene("Camera_Lose");
        Script_SayDelayed(0x26B, 0.0f);
        Script_SayDelayed(0x3A, 0.0f);
        g_bonus1_race_ended = 1;
        Script_SetFlag(0xA, 1);
        Script_SetByte7041de(0);
    }
    ring1Missed = Script_GetFlag(0x14);
    if ((ring1Missed == 1) && (g_bonus1_ring1_missed_fail == 0)) {
        Script_FailMission();
        Script_SayDelayed(0x1F0, 0.0f);
        g_bonus1_ring1_missed_fail = ring1Missed;
    }
    ring2Missed = Script_GetFlag(0x15);
    if ((ring2Missed == 1) && (g_bonus1_ring2_missed_fail == 0)) {
        Script_FailMission();
        Script_SayDelayed(0x1F0, 0.0f);
        g_bonus1_ring2_missed_fail = ring2Missed;
    }
    ring3Missed = Script_GetFlag(0x16);
    if ((ring3Missed == 1) && (g_bonus1_ring3_missed_fail == 0)) {
        Script_FailMission();
        Script_SayDelayed(0x1F0, 0.0f);
        g_bonus1_ring3_missed_fail = ring3Missed;
    }
    Mission_Bonus1_UpdateMusic(dt);
    return 0;
}

void Mission_Bonus1_ResetAltitudeWarn(void) {
    g_bonus1_altitude_warn_active = 0;
}

void Mission_Bonus1_UpdateMusic(f32 dt) {
    if (g_bonus1_music_place == 0) {
        if (Script_GetFlag(9) != 0) {
            g_bonus1_music_place = 1;
        } else if (Script_GetFlag(8) != 0) {
            g_bonus1_music_place = 2;
        } else if (Script_GetFlag(7) != 0) {
            g_bonus1_music_place = 3;
        }
        Script_QueueBoxSong("MUSICRNG_LevelSettings", g_bonus1_music_place);
        return;
    }
    if (g_bonus1_finish_jingle_played == 0) {
        if (Script_GetFlag(3) != 0) {
            g_bonus1_finish_jingle_played = 1;
            Script_PlayJingle(0);
        } else if (g_bonus1_race_ended != 0) {
            g_bonus1_finish_jingle_played = 1;
            Script_PlayJingle(1);
        }
    }
}

s32 Mission_Bonus1_Init(void) {
    g_bonus1_intro_said = 0;
    g_bonus1_race_ended = 0;
    g_bonus1_altitude_warn_active = 0;
    g_bonus1_ring1_missed_fail = 0;
    g_bonus1_ring2_missed_fail = 0;
    g_bonus1_ring3_missed_fail = 0;
    g_bonus1_music_place = 0;
    g_bonus1_finish_jingle_played = 0;
    return 0;
}

s32 Mission_Bonus1_Start(void) {
    return 0;
}

s32 Mission_Bonus1_End(void) {
    return 0;
}
