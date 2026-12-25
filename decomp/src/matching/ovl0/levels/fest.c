/* Merged Pure-C TU: ovl0/levels/fest (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fece0;
extern s32 ovl0_D_800fece4;
extern s32 ovl0_D_800fece8;
extern s32 ovl0_D_800fecec;
extern f32 ovl0_D_800fecf0;
extern s32 ovl0_D_800fecf4;
extern s32 ovl0_D_800fecf8;
extern s32 ovl0_D_800fecfc;
extern s32 ovl0_D_800fed00;
extern s32 ovl0_D_800fed04;
extern s32 ovl0_D_800fed08;
extern s32 ovl0_D_800fed0c;
extern s32 ovl0_D_800fed10;
extern s32 ovl0_D_800fed14;
extern s32 ovl0_D_800fed18;
extern s32 ovl0_D_800fed1c;
extern s32 ovl0_D_800fed20;
extern s32 ovl0_D_800fed24;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern void Script_SetBonusBit(s32);
extern f32 ovl0_func_800b8fac(s32);
extern f32 ovl0_func_800b8fc8(s32, f32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(const char *);
extern f32 Script_DistanceToActor(const char *);
extern void Script_StopSpeech(void);
extern void Script_PlayJingle(s32);
extern void Script_QueueBoxSong(const char *, s32);
extern s32 ovl0_func_800b907c();
void ovl0_func_800f854c(f32 arg0);
void ovl0_func_800f86f8(void);
void ovl0_func_800f8730(void);
void ovl0_func_800f8768(void);

s32 ovl0_func_800f7d90(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SetByte7041c0();
    extern s32 Script_SetObjectiveBit();

    ovl0_D_800fecf4 = 0;
    ovl0_D_800fecf8 = 0;
    ovl0_D_800fecfc = 0;
    ovl0_D_800fed00 = 0;
    ovl0_D_800fed04 = 0;
    ovl0_D_800fed08 = 0;
    ovl0_D_800fed0c = 0;
    ovl0_D_800fed10 = 0;
    ovl0_D_800fed14 = 0;
    ovl0_D_800fed18 = 0;
    ovl0_D_800fed1c = 0;
    ovl0_D_800fed20 = 0;
    ovl0_D_800fed24 = 0;
    ovl0_D_800fece0 = 0;
    ovl0_D_800fece4 = 0;
    ovl0_D_800fece8 = 3;
    ovl0_D_800fecec = 3;
    ovl0_D_800fecf0 = 0.0f;
    Script_SetObjectiveBit(1, 2);
    Script_SetByte7041c0(0, 0);
    Script_SetByte7041c0(1, 0);
    Script_SetFlag(0xC, 1);
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f86f8, 0x37, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8730, 0, 0, 0xB, 4);
    ovl0_func_800b90fc(&ovl0_func_800f8768, 0x5C, 1, 0, 0);
    return 0;
}

s32 Mission_Fest_Update(f32 arg0) {
    extern s32 Script_SetFlag(s32, s32);
    extern s32 Script_GetCounter(s32);
    extern s32 Script_SetByte7041c0(s32, u8);
    extern void Script_SetObjectiveBit(s32, s32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(0x56) >= 3) {
        Script_FailMission();
        Script_SayDelayed(0x16B, 1.0f);
        return 0;
    }
    if (Script_GetCounter(0x57) == 1) {
        Script_FailMission();
        Script_SayDelayed(0x5D, 1.0f);
        Script_SayDelayed(0x55, 0.3f);
        return 0;
    }
    if (Script_GetFlag(0x16) == 1 && ovl0_D_800fecfc == 1 && ovl0_D_800fecf8 == 1) {
        Script_WinMission();
        Script_PlayJingle(0);
        ovl0_D_800fece4 = 1;
        Script_SetBonusBit(1);
        Script_SetBonusBit(4);
        Script_SetObjectiveBit(0, 2);
        Script_PlayCutscene("HeavyLifterShuttleCamera");
        Script_SayDelayed(0x24A, 1.0f);
        return 0;
    }
    if (Script_GetFlag(0x7C) == 1 && ovl0_D_800fecfc == 1 && ovl0_D_800fecf4 == 1) {
        Script_WinMission();
        Script_SetObjectiveBit(0, 2);
        Script_SetBonusBit(2);
        Script_SayDelayed(0x21E, 1.0f);
        return 0;
    }
    if (Script_GetFlag(0x16) == 1 && Script_GetFlag(0x46) == 0) {
        Script_SetFlag(0x46, 1);
        Script_SetFlag(0x57, 1);
        Script_SetFlag(0x58, 1);
        Script_SetFlag(0x59, 1);
    }
    if (Script_GetFlag(0x3D) == 0) {
        Script_SetFlag(0x3E, 0);
    }
    if (Script_GetFlag(0x7B) == 1 && ovl0_D_800fed1c == 0) {
        ovl0_D_800fed1c = 1;
        Script_SetByte7041c0(0, 1);
    }
    if (Script_GetFlag(0x7D) == 1 && ovl0_D_800fed20 == 0) {
        ovl0_D_800fed20 = 1;
        Script_SetByte7041c0(1, 1);
    }
    if (Script_DistanceToActor("AT_PT_01") <= 16.0f || Script_DistanceToActor("AT_PT_02") <= 16.0f || Script_DistanceToActor("AT_PT_03") <= 16.0f) {
        if (ovl0_D_800fed18 == 0) {
            ovl0_D_800fed18 = 1;
            Script_SetBonusBit(1);
        }
    }
    if (ovl0_D_800fed24 == 1) {
        if (ovl0_func_800b8fac(7) >= 12.0f) {
            ovl0_D_800fed24 = 0;
        }
    }
    if (ovl0_D_800fed24 == 0) {
        if (Script_GetFlag(0x16) == 1 && ovl0_D_800fecfc == 0) {
            ovl0_D_800fecfc = 1;
            ovl0_D_800fecf4 = 1;
            ovl0_D_800fed24 = 1;
            Script_PlayJingle(0);
            ovl0_D_800fece4 = 1;
            Script_SetBonusBit(1);
            Script_SetBonusBit(4);
            Script_SetObjectiveBit(0, 2);
            Script_PlayCutscene("HeavyLifterShuttleCamera");
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x24A, 1.0f);
            Script_SayDelayed(0x16C, 0.3f);
            Script_SetFlag(0x74, 1);
            return 0;
        }
        if (Script_GetFlag(0x7C) == 1 && ovl0_D_800fecfc == 0) {
            ovl0_D_800fecf8 = 1;
            ovl0_D_800fecfc = 1;
            ovl0_D_800fed24 = 1;
            Script_SetObjectiveBit(0, 2);
            Script_SetBonusBit(2);
            ovl0_func_800b8fc8(7, 9.0f);
            Script_SayDelayed(0x21E, 1.0f);
            return 0;
        }
        if (Script_GetFlag(0x7D) == 1 && ovl0_D_800fed00 == 0) {
            ovl0_D_800fed00 = 1;
            ovl0_D_800fed24 = 1;
            Script_PlayJingle(3);
            ovl0_func_800b8fc8(7, 9.0f);
            Script_PlayCutscene("FacilityCamera");
            Script_StopSpeech();
            Script_SayDelayed(0x21D, 1.0f);
            return 0;
        }
        if (ovl0_D_800fed04 == 0) {
            ovl0_D_800fed04 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8fc8(7, 6.0f);
            Script_SayDelayed(0x108, 0.3f);
            Script_SayDelayed(0x42, 0.3f);
            Script_SayDelayed(0x9B, 0.3f);
            Script_SayDelayed(0x25D, 0.3f);
            Script_SayDelayed(0x2D, 0.3f);
            return 0;
        }
        if (Script_GetFlag(1) == 0 && Script_GetFlag(2) == 1 && ovl0_D_800fed08 == 0) {
            ovl0_D_800fed08 = 1;
            ovl0_D_800fed24 = 1;
            Script_SetBonusBit(1);
            ovl0_func_800b8fc8(7, 3.0f);
            Script_SayDelayed(0x169, 1.0f);
            return 0;
        }
        if (Script_GetFlag(1) == 1 && ovl0_D_800fed0c == 0) {
            ovl0_D_800fed0c = 1;
            ovl0_D_800fed24 = 1;
            Script_SetBonusBit(3);
            ovl0_func_800b8fc8(7, 8.0f);
            Script_SayDelayed(0x248, 0.5f);
            Script_AddCounter(0x2C, 2);
            return 0;
        }
        if (Script_GetCounter(0x2C) == 2 && ovl0_D_800fed10 == 0) {
            ovl0_D_800fed10 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8fc8(7, 7.0f);
            Script_SayDelayed(0x16A, 0.0f);
            return 0;
        }
        if (ovl0_D_800fed08 == 1 && ovl0_D_800fed14 == 0) {
            ovl0_D_800fed14 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x92, 7.0f);
            Script_SayDelayed(0x247, 1.0f);
            return 0;
        }
    }
    ovl0_func_800f854c(arg0);
    return 0;
}

void ovl0_func_800f854c(f32 arg0) {
    if (ovl0_D_800fece0 == 0 && Script_GetFlag(1) == 1) {
        if (Script_GetFlag(0x64) == 0 || Script_GetFlag(0x7D) == 1) {
            ovl0_D_800fece8 = 0;
            ovl0_D_800fece0 = 1;
            if (ovl0_D_800fecec != 2) {
                ovl0_D_800fecec = 0;
                Script_QueueBoxSong("MUSICRNG_LevelSettings", 0);
            }
        }
    }
    if (ovl0_D_800fece4 == 1) {
        ovl0_D_800fece4 = 2;
        ovl0_D_800fece8 = 1;
        if (ovl0_D_800fecec != 2) {
            ovl0_D_800fecec = 1;
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 1);
        }
    }
    if (Script_GetFlag(0x7C) == 0 && Script_GetFlag(0x7D) == 1) {
        if (Script_GetFlag(0x6F) != 0) {
            if (ovl0_D_800fecec != 2) {
                ovl0_D_800fecec = 2;
                Script_QueueBoxSong("MUSICRNG_LevelSettings", 2);
            }
            ovl0_D_800fecf0 = 6.0f;
            return;
        }
        if (ovl0_D_800fecec == 2) {
            ovl0_D_800fecf0 -= arg0;
            if (ovl0_D_800fecf0 <= 0.0f) {
                ovl0_D_800fecec = ovl0_D_800fece8;
                Script_QueueBoxSong("MUSICRNG_LevelSettings", ovl0_D_800fece8);
            }
        }
    } else if (ovl0_D_800fecec == 2) {
        ovl0_D_800fecec = ovl0_D_800fece8;
        Script_QueueBoxSong("MUSICRNG_LevelSettings", ovl0_D_800fece8);
    }
}

void ovl0_func_800f86f8(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xAD, 0.0f);
    Script_SayDelayed(0x11A, 0.0f);
}

void ovl0_func_800f8730(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1F8, 0.0f);
    Script_SayDelayed(0x11B, 0.0f);
}

void ovl0_func_800f8768(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2F2, 2.0f);
}

s32 ovl0_func_800f8788(void) {
    return 0;
}

s32 ovl0_func_800f8790(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x56);
    ovl0_func_800b907c(7 - (temp_s0 + Script_GetCounter(0x58)));
    return 0;
}
