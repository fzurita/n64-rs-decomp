/* Merged Pure-C TU: ovl0/levels/nonnah (23 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_nonnah_site1_cutscene_done;
extern s32 g_nonnah_site2_cutscene_done;
extern s32 g_nonnah_site3_cutscene_done;
extern s32 k_nonnah_nop_actor_name;
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_SetFlags(void *, s32);
extern s32 Script_GetFlag(s32);
extern void Script_SetBonusBit(s32);
extern f32 Script_GetTimer(s32);
extern s32 Script_SetTimer(s32, f32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern s16 Script_Random(s32);
extern void Script_QueueBoxSong(const char *, s32);
extern s32 Script_AddDeferredCall(void *, f32);
extern void Script_PlayJingle(s32);
extern s32 Script_SetByte7041de();
void Mission_Nonnah_OnShuttleUnderFire(void);
void Mission_Nonnah_OnSite1Attacked(void);
void Mission_Nonnah_OnSite2Attacked(void);
void Mission_Nonnah_OnSite3Attacked(void);
void Mission_Nonnah_OnSite1Reinforcements(void);
void Mission_Nonnah_OnSite2Reinforcements(void);
void Mission_Nonnah_OnSite3Reinforcements(void);
void Mission_Nonnah_OnSite1Approach(void);
void Mission_Nonnah_OnSite2Approach(void);
void Mission_Nonnah_OnSite3Approach(void);
void Mission_Nonnah_OnSite1Secured(void);
void Mission_Nonnah_OnSite2Secured(void);
void Mission_Nonnah_OnSite3Secured(void);
void Mission_Nonnah_ScheduleSite1Cutscene(void);
void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera04_Etc(void);
void Mission_Nonnah_ScheduleSite2Cutscene(void);
void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera05_Etc(void);
void Mission_Nonnah_ScheduleSite3Cutscene(void);
void Mission_Nonnah_Say11d_Say1e3_CutsceneCamera06_Etc(void);

s32 Mission_Nonnah_Init(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SetObjectiveBit();

    g_nonnah_site1_cutscene_done = 0;
    g_nonnah_site2_cutscene_done = 0;
    g_nonnah_site3_cutscene_done = 0;
    Script_SetVar70406c(7.5f);
    Script_SetFlag(0x20, 1);
    Script_AddEvent(&Mission_Nonnah_OnShuttleUnderFire, 0, 0, 0x3D, 1);
    Script_AddEvent(&Mission_Nonnah_OnSite1Attacked, 4, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite2Attacked, 5, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite3Attacked, 6, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite1Reinforcements, 0x40, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite2Reinforcements, 0x41, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite3Reinforcements, 0x42, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite1Approach, 1, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite2Approach, 2, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite3Approach, 3, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite1Secured, 0x3D, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite2Secured, 0x3E, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_OnSite3Secured, 0x3F, 1, 0, 0);
    Script_AddEvent(&Mission_Nonnah_ScheduleSite1Cutscene, 0, 0, 0xB, 4);
    Script_AddEvent(&Mission_Nonnah_ScheduleSite2Cutscene, 0, 0, 0xC, 4);
    Script_AddEvent(&Mission_Nonnah_ScheduleSite3Cutscene, 0, 0, 0xD, 4);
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

    if (Script_GetFlag(0x65) == 1 && Script_GetTimer(7) >= 6.0f) {
        Script_SetFlag(0x65, 0);
    }
    if (Script_GetFlag(0x65) == 0) {
        if (Script_GetFlag(1) == 1 && Script_GetFlag(0x63) == 0 && Script_GetFlag(7) == 1 && Script_GetFlag(0x64) == 0) {
            Script_SetFlag(0x64, 1);
            Script_SetFlag(0x65, 1);
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x55, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x64) == 1) {
            Script_FailMission();
        }
        if (Script_GetFlag(2) == 1 && Script_GetFlag(0x63) == 0 && Script_GetFlag(8) == 1 && Script_GetFlag(0x64) == 0) {
            Script_SetFlag(0x64, 1);
            Script_SetFlag(0x65, 1);
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x55, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x64) == 1) {
            Script_FailMission();
        } else if (Script_GetFlag(3) == 1 && Script_GetFlag(0x63) == 0 && Script_GetFlag(9) == 1 && Script_GetFlag(0x64) == 0) {
            Script_SetFlag(0x64, 1);
            Script_SetFlag(0x65, 1);
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x55, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x64) == 1) {
            Script_FailMission();
        }
        if (Script_GetCounter(0x28) > 0 && Script_GetFlag(0x6D) == 0) {
            Script_SetFlag(0x6D, 1);
            Script_SetFlag(0x65, 1);
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x56, 0.0f);
            return 0;
        }
        if (Script_GetFlag(0x6D) == 1) {
            Script_FailMission();
        }
    }
    if (Script_GetFlag(0x80) == 1 && Script_GetFlag(0x7F) == 0) {
        Script_SetFlag(0x7F, 1);
        Script_SetFlag(Script_Random(3) + 1, 1);
    }
    if (Script_GetFlag(0x3B) == 0 && Script_GetTimer(1) >= 100.0f) {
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
    if (Script_GetFlag(0x3C) == 0 && Script_GetTimer(2) >= 60.0f) {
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
    if (Script_GetFlag(0x63) == 1 && Script_GetFlag(1) == 1 && g_nonnah_site1_cutscene_done == 0) {
        g_nonnah_site1_cutscene_done = 1;
        Script_PlayCutscene("Camera_01");
        Script_SetBonusBit(2);
        Script_SetFlags(&k_nonnah_nop_actor_name, 0);
        Script_QueueBoxSong(s_musicrng, 0);
    }
    if (Script_GetFlag(0x63) == 1 && Script_GetFlag(2) == 1 && g_nonnah_site2_cutscene_done == 0) {
        g_nonnah_site2_cutscene_done = 1;
        Script_PlayCutscene("Camera_02");
        Script_SetBonusBit(2);
        Script_SetFlags(&k_nonnah_nop_actor_name, 0);
        Script_QueueBoxSong(s_musicrng, 0);
    }
    if (Script_GetFlag(0x63) == 1 && Script_GetFlag(3) == 1 && g_nonnah_site3_cutscene_done == 0) {
        g_nonnah_site3_cutscene_done = 1;
        Script_PlayCutscene("Camera_03");
        Script_SetBonusBit(2);
        Script_SetFlags(&k_nonnah_nop_actor_name, 0);
        Script_QueueBoxSong(s_musicrng, 0);
    }
    if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(1) == 1 && Script_GetFlag(4) == 1 && Script_GetFlag(0x63) == 1) {
        Script_SetTimer(1, 0.0f);
        Script_SetTimer(2, 0.0f);
        Script_SetFlag(0x1F, 1);
    }
    if (Script_GetFlag(4) == 1 && Script_GetFlag(0x66) == 0) {
        Script_SetFlag(0x66, 1);
        Script_SetBonusBit(1);
    }
    if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(2) == 1 && Script_GetFlag(5) == 1 && Script_GetFlag(0x63) == 1) {
        Script_SetTimer(1, 0.0f);
        Script_SetTimer(2, 0.0f);
        Script_SetFlag(0x1F, 1);
    }
    if (Script_GetFlag(5) == 1 && Script_GetFlag(0x66) == 0) {
        Script_SetFlag(0x66, 1);
        Script_SetBonusBit(1);
    }
    if (Script_GetFlag(0x1F) == 0 && Script_GetFlag(3) == 1 && Script_GetFlag(6) == 1 && Script_GetFlag(0x63) == 1) {
        Script_SetTimer(1, 0.0f);
        Script_SetTimer(2, 0.0f);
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

void Mission_Nonnah_OnShuttleUnderFire(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0xA4, 0);
}

void Mission_Nonnah_OnSite1Attacked(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x139, 0);
}

void Mission_Nonnah_OnSite2Attacked(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x139, 0);
}

void Mission_Nonnah_OnSite3Attacked(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x139, 0);
}

void Mission_Nonnah_OnSite1Reinforcements(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F5, 0);
}

void Mission_Nonnah_OnSite2Reinforcements(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F5, 0);
}

void Mission_Nonnah_OnSite3Reinforcements(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x1F5, 0);
}

void Mission_Nonnah_OnSite1Approach(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x138, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_SayDelayed(0x10D, 1.0f);
}

void Mission_Nonnah_OnSite2Approach(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x138, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_SayDelayed(0x10D, 1.0f);
}

void Mission_Nonnah_OnSite3Approach(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x138, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_SayDelayed(0x10D, 1.0f);
}

void Mission_Nonnah_OnSite1Secured(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x53, 3.0f);
    Script_SayDelayed(0x25, 0.5f);
    Script_SetFlag(0x6E, 1);
}

void Mission_Nonnah_OnSite2Secured(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x53, 0.0f);
    Script_SayDelayed(0x25, 0.0f);
    Script_SetFlag(0x6F, 1);
}

void Mission_Nonnah_OnSite3Secured(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x53, 0.0f);
    Script_SayDelayed(0x25, 0.0f);
    Script_SetFlag(0x70, 1);
}

void Mission_Nonnah_ScheduleSite1Cutscene(void) {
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

void Mission_Nonnah_ScheduleSite2Cutscene(void) {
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

void Mission_Nonnah_ScheduleSite3Cutscene(void) {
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

s32 Mission_Nonnah_Start(void) {
    return 0;
}

s32 Mission_Nonnah_End(void) {
    extern s32 Script_GetCounter();

    Script_SetByte7041de(1 - Script_GetCounter(0x28));
    return 0;
}
