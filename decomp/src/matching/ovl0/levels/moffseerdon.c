/* Merged Pure-C TU: ovl0/levels/moffseerdon (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fed50;
extern s32 ovl0_D_800fed54;
extern s32 ovl0_D_800fed58;
extern s32 ovl0_D_800fed5c;
extern s32 ovl0_D_800fed60;
extern s32 ovl0_D_800fed64;
extern s32 ovl0_D_800fed68;
extern s32 ovl0_D_800fed6c;
extern s32 ovl0_D_800fed70;
extern s32 ovl0_D_800fed74;
extern s32 ovl0_D_800fed78;
extern s32 ovl0_D_800fed7c;
extern s32 ovl0_D_800fed80;
extern s32 ovl0_D_800fed84;
extern s32 ovl0_D_800fed88;
extern f32 ovl0_func_800b8fc8(s32, f32);
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern f32 ovl0_func_800b8fac(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(const char *);
extern s32 Script_GetActorHealth(const char *);
extern void Script_SayDelayed(s32, f32);
extern void Script_QueueBoxSong(const char *, s32);
extern void Script_PlayJingle(s32);
extern s32 ovl0_func_800b907c();

s32 ovl0_func_800f8f60(void) {
    extern u8 Script_SetFlag(s32, s32);

    ovl0_D_800fed50 = 0;
    ovl0_D_800fed54 = 0;
    ovl0_D_800fed58 = 0;
    ovl0_D_800fed5c = 0;
    ovl0_D_800fed60 = 0;
    ovl0_D_800fed64 = 0;
    ovl0_D_800fed68 = 0;
    ovl0_D_800fed6c = 0;
    ovl0_D_800fed70 = 0;
    ovl0_D_800fed74 = 0;
    ovl0_D_800fed78 = 0;
    ovl0_D_800fed7c = 0;
    ovl0_D_800fed80 = 0;
    ovl0_D_800fed84 = 0;
    ovl0_D_800fed88 = 0;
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
    ovl0_func_800b8fc8(7, 4.0f);
    ovl0_func_800b95b8(7.5f);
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
    if (Script_GetCounter(0xA) >= 0x1A && Script_GetCounter(0x1D) >= 0xE && ovl0_D_800fed88 == 0) {
        ovl0_D_800fed88 = 1;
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
    if (ovl0_D_800fed50 == 1 && ovl0_func_800b8fac(7) >= 6.0f) {
        ovl0_D_800fed50 = 0;
    }
    if (ovl0_D_800fed50 == 0) {
        if (ovl0_D_800fed54 == 0) {
            ovl0_D_800fed54 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 4.0f);
            Script_SayDelayed(0x100, 0.3f);
            return 0;
        }
        if (Script_GetFlag(0xF) == 1 && ovl0_D_800fed58 == 0) {
            ovl0_D_800fed58 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 3.0f);
            Script_SayDelayed(0x29B, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1E) == 2 && ovl0_D_800fed5c == 0) {
            ovl0_D_800fed5c = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x2AA, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1E) == 7 && ovl0_D_800fed60 == 0) {
            ovl0_D_800fed60 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x2A9, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1E) == 0xA && ovl0_D_800fed64 == 0) {
            ovl0_D_800fed64 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x2A8, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0x1F) >= 2 && ovl0_D_800fed68 == 0) {
            ovl0_D_800fed68 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x179, 0.3f);
            return 0;
        }
        if (Script_GetCounter(0xA) >= 0x1A && Script_GetCounter(0x1D) >= 0xE && Script_GetCounter(0x14) >= 4 && Script_GetFlag(0x65) == 0 && ovl0_D_800fed6c == 0) {
            ovl0_D_800fed6c = 1;
            ovl0_D_800fed50 = 1;
            Script_SetBonusBit(1);
            Script_SetBonusBit(2);
            Script_SetFlag(0x65, 1);
            Script_PlayCutscene("MOFF_SEERDON_CAMERA");
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x1D7, 0.3f);
            Script_PlayJingle(4);
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 1);
            return 0;
        }
        if (Script_GetFlag(0x65) == 1 && ovl0_D_800fed70 == 0) {
            ovl0_D_800fed70 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x17A, 0.3f);
            Script_SayDelayed(0x1D8, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x3EA && ovl0_D_800fed74 == 0) {
            ovl0_D_800fed74 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x1D9, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x322 && ovl0_D_800fed78 == 0) {
            ovl0_D_800fed78 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x1DA, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x25A && ovl0_D_800fed7c == 0) {
            ovl0_D_800fed7c = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x1DC, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0x192 && ovl0_D_800fed80 == 0) {
            ovl0_D_800fed80 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x1DE, 0.3f);
            return 0;
        }
        if (Script_GetActorHealth("MOFF_SEERDON") < 0xCA && ovl0_D_800fed84 == 0) {
            ovl0_D_800fed84 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x1DD, 0.3f);
            return 0;
        }
    }
    return 0;
}

s32 ovl0_func_800f9a48(void) {
    return 0;
}

s32 ovl0_func_800f9a50(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x1E);
    ovl0_func_800b907c(0x3B - (temp_s0 + Script_GetCounter(0x1F)));
    return 0;
}
