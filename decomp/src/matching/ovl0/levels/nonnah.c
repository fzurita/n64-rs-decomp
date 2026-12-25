/* Merged Pure-C TU: ovl0/levels/nonnah (23 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fd2b4;
extern s32 ovl0_D_800fd2b8;
extern s32 ovl0_D_800fd2bc;
extern s32 ovl0_D_800fd2b0;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 ovl0_func_800b8e34(void *, s32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern f32 ovl0_func_800b8fac(s32);
extern s32 ovl0_func_800b8fc8(s32, f32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern s16 ovl0_func_800b909c(s32);
extern void Script_QueueBoxSong(const char *, s32);
extern s32 Script_AddDeferredCall(void *, f32);
extern void Script_PlayJingle(s32);
extern s32 ovl0_func_800b907c();
void ovl0_func_800f428c(void);
void ovl0_func_800f42ac(void);
void ovl0_func_800f42cc(void);
void ovl0_func_800f42ec(void);
void ovl0_func_800f430c(void);
void ovl0_func_800f432c(void);
void ovl0_func_800f434c(void);
void ovl0_func_800f436c(void);
void ovl0_func_800f43b0(void);
void ovl0_func_800f43f4(void);
void ovl0_func_800f4438(void);
void ovl0_func_800f4470(void);
void ovl0_func_800f44b4(void);
void ovl0_func_800f44f8(void);
void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera04_Etc(void);
void ovl0_func_800f455c(void);
void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera05_Etc(void);
void ovl0_func_800f45c0(void);
void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera06_Etc(void);

s32 ovl0_func_800f3890(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SetObjectiveBit();

    ovl0_D_800fd2b4 = 0;
    ovl0_D_800fd2b8 = 0;
    ovl0_D_800fd2bc = 0;
    ovl0_func_800b95b8(7.5f);
    Script_SetFlag(0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f428c, 0, 0, 0x3D, 1);
    ovl0_func_800b90fc(&ovl0_func_800f42ac, 4, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f42cc, 5, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f42ec, 6, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f430c, 0x40, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f432c, 0x41, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f434c, 0x42, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f436c, 1, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f43b0, 2, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f43f4, 3, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4438, 0x3D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4470, 0x3E, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f44b4, 0x3F, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f44f8, 0, 0, 0xB, 4);
    ovl0_func_800b90fc(&ovl0_func_800f455c, 0, 0, 0xC, 4);
    ovl0_func_800b90fc(&ovl0_func_800f45c0, 0, 0, 0xD, 4);
    Script_SetObjectiveBit(1, 3);
    return 0;
}
static const char s_musicrng[] = "MUSICRNG_LevelSettings";


s32 Mission_Nonnah_Update(void) {
    extern s32 Script_SetFlag(s32, s32);
    extern s32 Script_GetCounter(s32);
    extern void Script_SetObjectiveBit(s32, s32);
    extern void Script_PlayCutscene(const char *);
    extern s32 Script_SayDelayed(s32, f32);

    if (Script_GetFlag(0x65) == 1 && ovl0_func_800b8fac(7) >= 6.0f) {
        Script_SetFlag(0x65, 0);
    }
    if (Script_GetFlag(0x65) == 0) {
        if (Script_GetFlag(1) == 1 && Script_GetFlag(0x63) == 0 && Script_GetFlag(7) == 1 && Script_GetFlag(0x64) == 0) {
            Script_SetFlag(0x64, 1);
            Script_SetFlag(0x65, 1);
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x55, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x64) == 1) {
            Script_FailMission();
        }
        if (Script_GetFlag(2) == 1 && Script_GetFlag(0x63) == 0 && Script_GetFlag(8) == 1 && Script_GetFlag(0x64) == 0) {
            Script_SetFlag(0x64, 1);
            Script_SetFlag(0x65, 1);
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x55, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x64) == 1) {
            Script_FailMission();
        } else if (Script_GetFlag(3) == 1 && Script_GetFlag(0x63) == 0 && Script_GetFlag(9) == 1 && Script_GetFlag(0x64) == 0) {
            Script_SetFlag(0x64, 1);
            Script_SetFlag(0x65, 1);
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x55, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x64) == 1) {
            Script_FailMission();
        }
        if (Script_GetCounter(0x28) > 0 && Script_GetFlag(0x6D) == 0) {
            Script_SetFlag(0x6D, 1);
            Script_SetFlag(0x65, 1);
            ovl0_func_800b8fc8(7, 0.0f);
            Script_SayDelayed(0x56, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x6D) == 1) {
            Script_FailMission();
        }
    }
    if (Script_GetFlag(0x80) == 1 && Script_GetFlag(0x7F) == 0) {
        Script_SetFlag(0x7F, 1);
        Script_SetFlag(ovl0_func_800b909c(3) + 1, 1);
    }
    if (Script_GetFlag(0x3B) == 0 && ovl0_func_800b8fac(1) >= 100.0f) {
        if (Script_GetFlag(1) == 1 && Script_GetFlag(7) == 0) {
            Script_SetFlag(0x15, 1);
            Script_SetFlag(0x3B, 1);
            Script_SetObjectiveBit(0, 3);
        }
        if (Script_GetFlag(2) == 1 && Script_GetFlag(8) == 0) {
            Script_SetFlag(0x16, 1);
            Script_SetFlag(0x3B, 1);
            Script_SetObjectiveBit(0, 3);
        }
        if (Script_GetFlag(3) == 1 && Script_GetFlag(9) == 0) {
            Script_SetFlag(0x17, 1);
            Script_SetFlag(0x3B, 1);
            Script_SetObjectiveBit(0, 3);
        }
    }
    if (Script_GetFlag(0x3C) == 0 && ovl0_func_800b8fac(2) >= 60.0f) {
        if (Script_GetFlag(1) == 1) {
            Script_SetFlag(0xB, 1);
            Script_SetFlag(0x3C, 1);
        }
        if (Script_GetFlag(2) == 1) {
            Script_SetFlag(0xC, 1);
            Script_SetFlag(0x3C, 1);
        }
        if (Script_GetFlag(3) == 1) {
            Script_SetFlag(0xD, 1);
            Script_SetFlag(0x3C, 1);
        }
    }
    if (Script_GetFlag(0x63) == 1 && Script_GetFlag(1) == 1 && ovl0_D_800fd2b4 == 0) {
        ovl0_D_800fd2b4 = 1;
        Script_PlayCutscene("Camera_01");
        Script_SetBonusBit(2);
        ovl0_func_800b8e34(&ovl0_D_800fd2b0, 0);
        Script_QueueBoxSong(s_musicrng, 0);
    }
    if (Script_GetFlag(0x63) == 1 && Script_GetFlag(2) == 1 && ovl0_D_800fd2b8 == 0) {
        ovl0_D_800fd2b8 = 1;
        Script_PlayCutscene("Camera_02");
        Script_SetBonusBit(2);
        ovl0_func_800b8e34(&ovl0_D_800fd2b0, 0);
        Script_QueueBoxSong(s_musicrng, 0);
    }
    if (Script_GetFlag(0x63) == 1 && Script_GetFlag(3) == 1 && ovl0_D_800fd2bc == 0) {
        ovl0_D_800fd2bc = 1;
        Script_PlayCutscene("Camera_03");
        Script_SetBonusBit(2);
        ovl0_func_800b8e34(&ovl0_D_800fd2b0, 0);
        Script_QueueBoxSong(s_musicrng, 0);
    }
    if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(1) == 1 && Script_GetFlag(4) == 1 && Script_GetFlag(0x63) == 1) {
        ovl0_func_800b8fc8(1, 0.0f);
        ovl0_func_800b8fc8(2, 0.0f);
        Script_SetFlag(0x1F, 1);
    }
    if (Script_GetFlag(4) == 1 && Script_GetFlag(0x66) == 0) {
        Script_SetFlag(0x66, 1);
        Script_SetBonusBit(1);
    }
    if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(2) == 1 && Script_GetFlag(5) == 1 && Script_GetFlag(0x63) == 1) {
        ovl0_func_800b8fc8(1, 0.0f);
        ovl0_func_800b8fc8(2, 0.0f);
        Script_SetFlag(0x1F, 1);
    }
    if (Script_GetFlag(5) == 1 && Script_GetFlag(0x66) == 0) {
        Script_SetFlag(0x66, 1);
        Script_SetBonusBit(1);
    }
    if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(3) == 1 && Script_GetFlag(6) == 1 && Script_GetFlag(0x63) == 1) {
        ovl0_func_800b8fc8(1, 0.0f);
        ovl0_func_800b8fc8(2, 0.0f);
        Script_SetFlag(0x1F, 1);
    }
    if (Script_GetFlag(6) == 1 && Script_GetFlag(0x66) == 0) {
        Script_SetFlag(0x66, 1);
        Script_SetBonusBit(1);
    }
    if (Script_GetFlag(0x1F) == 1 && Script_GetFlag(0x20) == 1 && Script_GetFlag(0x21) == 1 && Script_GetFlag(0x63) == 1) {
        Script_WinMission();
    }
    return 0;
}

void ovl0_func_800f428c(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0xA4, 0);
}

void ovl0_func_800f42ac(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x139, 0);
}

void ovl0_func_800f42cc(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x139, 0);
}

void ovl0_func_800f42ec(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x139, 0);
}

void ovl0_func_800f430c(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F5, 0);
}

void ovl0_func_800f432c(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F5, 0);
}

void ovl0_func_800f434c(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F5, 0);
}

void ovl0_func_800f436c(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x138, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_SayDelayed(0x10D, 1.0f);
}

void ovl0_func_800f43b0(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x138, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_SayDelayed(0x10D, 1.0f);
}

void ovl0_func_800f43f4(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x138, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_SayDelayed(0x10D, 1.0f);
}

void ovl0_func_800f4438(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x53, 3.0f);
    Script_SayDelayed(0x25, 0.5f);
    Script_SetFlag(0x6E, 1);
}

void ovl0_func_800f4470(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x53, 0.0f);
    Script_SayDelayed(0x25, 0.0f);
    Script_SetFlag(0x6F, 1);
}

void ovl0_func_800f44b4(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x53, 0.0f);
    Script_SayDelayed(0x25, 0.0f);
    Script_SetFlag(0x70, 1);
}

void ovl0_func_800f44f8(void) {
    Script_AddDeferredCall(&Mission_Nonnah_Say11d_Say1e3_CutsceneCamera04_Etc, 1.5f);
}

void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera04_Etc(void) {
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x11D, 0.0f);
    Script_SayDelayed(0x1E3, 0.5f);
    Script_PlayCutscene("Camera_04");
    Script_PlayJingle(3);
}

void ovl0_func_800f455c(void) {
    Script_AddDeferredCall(&Mission_Nonnah_Say11d_Say1e3_CutsceneCamera05_Etc, 1.5f);
}

void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera05_Etc(void) {
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x11D, 0.0f);
    Script_SayDelayed(0x1E3, 0.5f);
    Script_PlayCutscene("Camera_05");
    Script_PlayJingle(3);
}

void ovl0_func_800f45c0(void) {
    Script_AddDeferredCall(&Mission_Nonnah_Say11d_Say1e3_CutsceneCamera06_Etc, 1.5f);
}

void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera06_Etc(void) {
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x11D, 0.0f);
    Script_SayDelayed(0x1E3, 0.5f);
    Script_PlayCutscene("Camera_06");
    Script_PlayJingle(3);
}

s32 ovl0_func_800f4624(void) {
    return 0;
}

s32 ovl0_func_800f462c(void) {
    extern s32 Script_GetCounter();

    ovl0_func_800b907c(1 - Script_GetCounter(0x28));
    return 0;
}
