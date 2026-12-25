/* Merged Pure-C TU: ovl0/levels/moffseerdon (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_seerdon_dialogue_cooldown;
extern s32 g_seerdon_intro_cue_said;
extern s32 g_seerdon_bacta_alert_said;
extern s32 g_seerdon_loss2_warned;
extern s32 g_seerdon_loss7_warned;
extern s32 g_seerdon_loss10_warned;
extern s32 g_seerdon_tank_loss2_warned;
extern s32 g_seerdon_boss_cutscene_done;
extern s32 g_seerdon_boss_taunt_said;
extern s32 g_seerdon_hp_stage1_said;
extern s32 g_seerdon_hp_stage2_said;
extern s32 g_seerdon_hp_stage3_said;
extern s32 g_seerdon_hp_stage4_said;
extern s32 g_seerdon_hp_stage5_said;
extern s32 g_seerdon_bonus3_awarded;
extern f32 Script_SetTimer(s32, f32);
extern s32 Script_SetVar70406c(f32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern f32 Script_GetTimer(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(const char *);
extern s32 Script_GetActorHealth(const char *);
extern void Script_SayDelayed(s32, f32);
extern void Script_QueueBoxSong(const char *, s32);
extern void Script_PlayJingle(s32);
extern s32 Script_SetByte7041de();

s32 Mission_MoffSeerdon_Init(void) {
    extern u8 Script_SetFlag(s32, s32);

    g_seerdon_dialogue_cooldown = 0;
    g_seerdon_intro_cue_said = 0;
    g_seerdon_bacta_alert_said = 0;
    g_seerdon_loss2_warned = 0;
    g_seerdon_loss7_warned = 0;
    g_seerdon_loss10_warned = 0;
    g_seerdon_tank_loss2_warned = 0;
    g_seerdon_boss_cutscene_done = 0;
    g_seerdon_boss_taunt_said = 0;
    g_seerdon_hp_stage1_said = 0;
    g_seerdon_hp_stage2_said = 0;
    g_seerdon_hp_stage3_said = 0;
    g_seerdon_hp_stage4_said = 0;
    g_seerdon_hp_stage5_said = 0;
    g_seerdon_bonus3_awarded = 0;
    Script_SetFlag(0x15, 1);
    Script_SetFlag(0x16, 1);
    Script_SetFlag(0x17, 1);
    Script_SetFlag(0x18, 1);
    Script_SetFlag(0x1C, 1);
    Script_SetFlag(0x1D, 1);
    Script_SetFlag(0x20, 1);
    Script_SetFlag(0x21, 1);
    Script_SetFlag(0x23, 1);
    Script_SetFlag(0x24, 1);
    Script_SetFlag(0x25, 1);
    Script_SetFlag(0x28, 1);
    Script_SetFlag(0x29, 1);
    Script_SetFlag(0x2A, 1);
    Script_SetFlag(0x2C, 1);
    Script_SetFlag(0x2D, 1);
    Script_SetFlag(0x2E, 1);
    Script_SetFlag(0x2F, 1);
    Script_SetFlag(0x30, 1);
    Script_SetFlag(0x31, 1);
    Script_SetFlag(0x32, 1);
    Script_SetFlag(0x56, 1);
    Script_SetFlag(0x57, 1);
    Script_SetFlag(0x58, 1);
    Script_SetFlag(0x59, 1);
    Script_SetFlag(0x5A, 1);
    Script_SetFlag(0x5B, 1);
    Script_SetFlag(0x5C, 1);
    Script_SetFlag(0x5D, 1);
    Script_SetTimer(7, 4.0f);
    Script_SetVar70406c(7.5f);
    return 0;
}

s32 Mission_MoffSeerdon_Update(void) {
    extern s32 Script_SetFlag(s32, s32);
    extern s32 Script_GetCounter(s32);

    if (Script_GetCounter(0x1F) >= 5) {
        Script_FailMission();
        Script_SayDelayed(0x17C, 0.3f);
        return 0;
    }
    if (Script_GetCounter(0x1E) >= 0xD) {
        Script_FailMission();
        Script_SayDelayed(0x17D, 0.3f);
        return 0;
    }
    if (Script_GetFlag(0x66) == 1) {
        Script_SetBonusBit(4);
        Script_WinMission();
        Script_SayDelayed(0x1E1, 0.3f);
        return 0;
    }
    if (Script_GetCounter(0xA) >= 0x1A && Script_GetCounter(0x1D) >= 0xE && g_seerdon_bonus3_awarded == 0) {
        g_seerdon_bonus3_awarded = 1;
        Script_SetBonusBit(3);
    }
    if (Script_GetCounter(0xA) >= 0x1A && Script_GetFlag(0x1A) == 0) {
        Script_SetFlag(0x1A, 1);
    }
    if (Script_GetFlag(0x1A) == 1) {
        if (Script_GetFlag(0x6C) == 1 && Script_GetFlag(0x33) == 0) {
            Script_SetFlag(0x33, 1);
        }
        if (Script_GetFlag(0xD) == 1 && Script_GetFlag(0x34) == 0) {
            Script_SetFlag(0x34, 1);
        }
        if (Script_GetFlag(0x10) == 1 && Script_GetFlag(0x35) == 0) {
            Script_SetFlag(0x35, 1);
        }
        if (Script_GetFlag(0x13) == 1 && Script_GetFlag(0x36) == 0) {
            Script_SetFlag(0x36, 1);
        }
    }
    if (Script_GetFlag(1) == 1 && Script_GetFlag(2) == 1 && Script_GetFlag(0x43) == 0) {
        Script_SetFlag(0x43, 1);
    }
    if (Script_GetFlag(3) == 1 && Script_GetFlag(0x55) == 1 && Script_GetFlag(0x44) == 0) {
        Script_SetFlag(0x44, 1);
    }
    if (Script_GetFlag(4) == 1 && Script_GetFlag(0x45) == 0) {
        Script_SetFlag(0x45, 1);
    }
    if (Script_GetCounter(4) == 2 && Script_GetFlag(0x46) == 0) {
        Script_SetFlag(0x46, 1);
    }
    if (Script_GetCounter(5) == 2 && Script_GetFlag(0x47) == 0) {
        Script_SetFlag(0x47, 1);
    }
    if (Script_GetCounter(6) == 1 && Script_GetFlag(0x48) == 0) {
        Script_SetFlag(0x48, 1);
    }
    if (Script_GetCounter(7) == 5 && Script_GetFlag(0x49) == 0) {
        Script_SetFlag(0x49, 1);
    }
    if (Script_GetCounter(8) == 1 && Script_GetFlag(0x4A) == 0) {
        Script_SetFlag(0x4A, 1);
    }
    if (Script_GetCounter(9) == 1 && Script_GetFlag(0x4B) == 0) {
        Script_SetFlag(0x4B, 1);
    }
    if (Script_GetCounter(0xB) == 6 && Script_GetFlag(0x4C) == 0) {
        Script_SetFlag(0x4C, 1);
    }
    if (Script_GetCounter(0xC) == 2 && Script_GetFlag(0x4D) == 0) {
        Script_SetFlag(0x4D, 1);
    }
    if (Script_GetCounter(0xD) == 1 && Script_GetFlag(0x4E) == 0) {
        Script_SetFlag(0x4E, 1);
    }
    if (Script_GetCounter(0xE) == 3 && Script_GetFlag(0x4F) == 0) {
        Script_SetFlag(0x4F, 1);
    }
    if (g_seerdon_dialogue_cooldown == 1 && Script_GetTimer(7) >= 6.0f) {
        g_seerdon_dialogue_cooldown = 0;
    }
    if (g_seerdon_dialogue_cooldown == 0) {
        if (g_seerdon_intro_cue_said == 0) {
            g_seerdon_intro_cue_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 4.0f);
            Script_SayDelayed(0x100, 0.3f);
            return 0;
        }
        if (Script_GetFlag(0xF) == 1 && g_seerdon_bacta_alert_said == 0) {
            g_seerdon_bacta_alert_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 3.0f);
            Script_SayDelayed(0x29B, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1E) == 2 && g_seerdon_loss2_warned == 0) {
            g_seerdon_loss2_warned = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x2AA, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1E) == 7 && g_seerdon_loss7_warned == 0) {
            g_seerdon_loss7_warned = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x2A9, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1E) == 0xA && g_seerdon_loss10_warned == 0) {
            g_seerdon_loss10_warned = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x2A8, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1F) >= 2 && g_seerdon_tank_loss2_warned == 0) {
            g_seerdon_tank_loss2_warned = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x179, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0xA) >= 0x1A && Script_GetCounter(0x1D) >= 0xE && Script_GetCounter(0x14) >= 4 && Script_GetFlag(0x65) == 0 && g_seerdon_boss_cutscene_done == 0) {
            g_seerdon_boss_cutscene_done = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetBonusBit(1);
            Script_SetBonusBit(2);
            Script_SetFlag(0x65, 1);
            Script_PlayCutscene("MOFF_SEERDON_CAMERA");
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1D7, 0.3f);
            Script_PlayJingle(4);
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 1);
            return 0;
        }
        if (Script_GetFlag(0x65) == 1 && g_seerdon_boss_taunt_said == 0) {
            g_seerdon_boss_taunt_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x17A, 0.3f);
            Script_SayDelayed(0x1D8, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x3EA && g_seerdon_hp_stage1_said == 0) {
            g_seerdon_hp_stage1_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1D9, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x322 && g_seerdon_hp_stage2_said == 0) {
            g_seerdon_hp_stage2_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1DA, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x25A && g_seerdon_hp_stage3_said == 0) {
            g_seerdon_hp_stage3_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1DC, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x192 && g_seerdon_hp_stage4_said == 0) {
            g_seerdon_hp_stage4_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1DE, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0xCA && g_seerdon_hp_stage5_said == 0) {
            g_seerdon_hp_stage5_said = 1;
            g_seerdon_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x1DD, 0.3f);
            return 0;
        }
    }
    return 0;
}

s32 Mission_MoffSeerdon_Start(void) {
    return 0;
}

s32 Mission_MoffSeerdon_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x1E);
    Script_SetByte7041de(0x3B - (temp_s0 + Script_GetCounter(0x1F)));
    return 0;
}
