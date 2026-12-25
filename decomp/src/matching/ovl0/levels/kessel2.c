/* Merged Pure-C TU: ovl0/levels/kessel2 (44 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fecc0;
extern s32 ovl0_D_800fecc4;
extern s32 ovl0_D_800fecc8;
extern s32 ovl0_D_800feccc;
extern s32 ovl0_D_800fecd0;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_SetBonusBit();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern f32 ovl0_func_800b94f4();
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_PlayCutscene();
extern s32 ovl0_func_800b907c(s32);
void ovl0_func_800f6ef4(void);
void ovl0_func_800f6f8c(void);
void ovl0_func_800f6fb8(void);
void Mission_Kessel2_Say13_Say252_Later_Etc(void);
void Mission_Kessel2_Flag20_CutsceneCameraGen_Flage(void);
void ovl0_func_800f708c(void);
void Mission_Kessel2_Say14_Count6_Bonus2_Etc(void);
void ovl0_func_800f711c(void);
void ovl0_func_800f715c(void);
void ovl0_func_800f719c(void);
void ovl0_func_800f71d0(void);
void ovl0_func_800f71f0(void);
void ovl0_func_800f7224(void);
void ovl0_func_800f7250(void);
void ovl0_func_800f727c(void);
void ovl0_func_800f72a0(void);
void ovl0_func_800f72d0(void);
void ovl0_func_800f7300(void);
void ovl0_func_800f7330(void);
void ovl0_func_800f7360(void);
void ovl0_func_800f7380(void);
void ovl0_func_800f73b0(void);
void ovl0_func_800f73e0(void);
void ovl0_func_800f7410(void);
void ovl0_func_800f7440(void);
void ovl0_func_800f7470(void);
void ovl0_func_800f7490(void);
void ovl0_func_800f74c0(void);
void ovl0_func_800f74f0(void);
void ovl0_func_800f7520(void);
void ovl0_func_800f7550(void);
void ovl0_func_800f7580(void);
void ovl0_func_800f75a0(void);
void ovl0_func_800f75d0(void);
void ovl0_func_800f7600(void);
void ovl0_func_800f7630(void);
void ovl0_func_800f7660(void);
void ovl0_func_800f7690(void);
void ovl0_func_800f76b0(void);
void ovl0_func_800f76d0(void);

s32 ovl0_func_800f6b70(void) {
    extern s32 Script_SetObjectiveBit();

    ovl0_D_800fecc0 = 0;
    ovl0_D_800fecc4 = 0;
    ovl0_D_800fecc8 = 0;
    ovl0_D_800feccc = 0;
    ovl0_D_800fecd0 = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f6ef4, 0, 0, 1, 1);
    ovl0_func_800b90fc(&ovl0_func_800f6f8c, 0, 0, 2, 1);
    ovl0_func_800b90fc(&ovl0_func_800f6fb8, 0, 0, 3, 1);
    ovl0_func_800b90fc(&ovl0_func_800f708c, 0, 0, 4, 1);
    ovl0_func_800b90fc(&ovl0_func_800f711c, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f715c, 8, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f719c, 9, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f71d0, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f71f0, 0xB, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f7250, 0, 0, 8, 1);
    ovl0_func_800b90fc(&ovl0_func_800f7224, 0, 0, 7, 3);
    ovl0_func_800b90fc(&ovl0_func_800f727c, 0, 0, 7, 3);
    ovl0_func_800b90fc(&ovl0_func_800f7380, 0, 0, 0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f7490, 0, 0, 0xB, 3);
    ovl0_func_800b90fc(&ovl0_func_800f75a0, 0, 0, 0xE, 3);
    ovl0_func_800b90fc(&ovl0_func_800f76b0, 0x23, 1, 0, 0);
    Script_SetObjectiveBit(1, 2);
    ovl0_func_800b90fc(&ovl0_func_800f76d0, 2, 1, 0, 0);
    return 0;
}

s32 Mission_Kessel2_Update(void) {
    extern s32 Script_GetFlag();
    extern s32 Script_GetCounter();
    extern f32 Script_SayDelayed();

    if ((ovl0_D_800fecc0 == 0) && (Script_GetCounter(5) > 0)) {
        ovl0_D_800fecc0 = 1;
        Script_FailMission();
        Script_SayDelayed(0x164, 0);
    }
    if (Script_GetFlag(0xD) > 0) {
        Script_WinMission();
        Script_SetBonusBit(1);
    }
    if ((ovl0_func_800b94f4("Evac_Shuttle") < 35.0f) && (ovl0_D_800fecc4 == 0)) {
        ovl0_D_800fecc4 = 1;
        Script_SayDelayed(0xB, 0);
    }
    if ((ovl0_func_800b94f4("Evac_Shuttle") < 15.0f) && (ovl0_D_800fecc8 == 0)) {
        ovl0_D_800fecc8 = 1;
        Script_SayDelayed(0x1A, 0);
    }
    if ((ovl0_func_800b94f4("Evac_Shuttle") < 2.0f) && (ovl0_D_800feccc == 0)) {
        ovl0_D_800feccc = 1;
        Script_SayDelayed(0x1C, 0);
    }
    return 0;
}

void ovl0_func_800f6ef4(void) {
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

void ovl0_func_800f6f8c(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x26D, 1.5f);
    Script_SayDelayed(0x12, 0.0f);
}

void ovl0_func_800f6fb8(void) {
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

void ovl0_func_800f708c(void) {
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

void ovl0_func_800f711c(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    Script_SayDelayed(0x16, 0.0f);
    Script_SayDelayed(0x2EB, 2.0f);
    Script_SetFlag(0x79, 1);
    Script_PlayJingle(5);
}

void ovl0_func_800f715c(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);
    extern void Script_PlayJingle(s32);

    Script_SayDelayed(0x16, 0.0f);
    Script_SayDelayed(0x2EB, 2.0f);
    Script_SetFlag(0x7A, 1);
    Script_PlayJingle(5);
}

void ovl0_func_800f719c(void) {
    extern s32 Script_SetFlag();
    extern f32 Script_SayDelayed();
    extern void Script_PlayJingle();

    Script_SayDelayed(0x16, 0);
    Script_SetFlag(0x7B, 1);
    Script_PlayJingle(5);
}

void ovl0_func_800f71d0(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x17, 0);
}

void ovl0_func_800f71f0(void) {
    extern s32 Script_SetFlag();
    extern f32 Script_SayDelayed();
    extern void Script_PlayJingle();

    Script_SayDelayed(0x18, 0);
    Script_SetFlag(0x7C, 1);
    Script_PlayJingle(7);
}

void ovl0_func_800f7224(void) {
    extern f32 Script_SayDelayed();

    if (ovl0_D_800fecc0 == 0) {
        Script_SayDelayed(7, 0);
    }
}

void ovl0_func_800f7250(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xB, 0.0f);
    Script_SayDelayed(0x1B, 1.0f);
}

void ovl0_func_800f727c(void) {
    Script_AddDeferredCall(&ovl0_func_800f72a0, 1.0f);
}

void ovl0_func_800f72a0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x10, 1);
    Script_AddDeferredCall(&ovl0_func_800f72d0, 1.0f);
}

void ovl0_func_800f72d0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x13, 1);
    Script_AddDeferredCall(&ovl0_func_800f7300, 13.0f);
}

void ovl0_func_800f7300(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x11, 1);
    Script_AddDeferredCall(&ovl0_func_800f7330, 1.0f);
}

void ovl0_func_800f7330(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x12, 1);
    Script_AddDeferredCall(&ovl0_func_800f7360, 15.0f);
}

void ovl0_func_800f7360(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x14, 1);
}

void ovl0_func_800f7380(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&ovl0_func_800f73b0, 1.0f);
    Script_SayDelayed(0x274, 0.0f);
}

void ovl0_func_800f73b0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x14, 1);
    Script_AddDeferredCall(&ovl0_func_800f73e0, 1.0f);
}

void ovl0_func_800f73e0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x17, 1);
    Script_AddDeferredCall(&ovl0_func_800f7410, 15.0f);
}

void ovl0_func_800f7410(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x15, 1);
    Script_AddDeferredCall(&ovl0_func_800f7440, 1.0f);
}

void ovl0_func_800f7440(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x16, 1);
    Script_AddDeferredCall(&ovl0_func_800f7470, 22.0f);
}

void ovl0_func_800f7470(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x15, 1);
}

void ovl0_func_800f7490(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&ovl0_func_800f74c0, 1.0f);
    Script_SayDelayed(7, 0.0f);
}

void ovl0_func_800f74c0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x18, 1);
    Script_AddDeferredCall(&ovl0_func_800f74f0, 1.0f);
}

void ovl0_func_800f74f0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1B, 1);
    Script_AddDeferredCall(&ovl0_func_800f7520, 15.0f);
}

void ovl0_func_800f7520(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x19, 1);
    Script_AddDeferredCall(&ovl0_func_800f7550, 1.0f);
}

void ovl0_func_800f7550(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1A, 1);
    Script_AddDeferredCall(&ovl0_func_800f7580, 19.0f);
}

void ovl0_func_800f7580(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x16, 1);
}

void ovl0_func_800f75a0(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&ovl0_func_800f75d0, 1.0f);
    Script_SayDelayed(7, 0.0f);
}

void ovl0_func_800f75d0(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1C, 1);
    Script_AddDeferredCall(&ovl0_func_800f7600, 1.0f);
}

void ovl0_func_800f7600(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1F, 1);
    Script_AddDeferredCall(&ovl0_func_800f7630, 30.0f);
}

void ovl0_func_800f7630(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1D, 1);
    Script_AddDeferredCall(&ovl0_func_800f7660, 1.0f);
}

void ovl0_func_800f7660(void) {
    extern s32 Script_AddCounter(s32, s32);

    Script_AddCounter(0x1E, 1);
    Script_AddDeferredCall(&ovl0_func_800f7690, 38.0f);
}

void ovl0_func_800f7690(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x17, 1);
}

void ovl0_func_800f76b0(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x299, 0);
}

void ovl0_func_800f76d0(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x78, 1);
}

s32 ovl0_func_800f76f0(void) {
    return 0;
}

s32 ovl0_func_800f76f8(void) {
    extern s32 Script_GetCounter(s32);

    ovl0_D_800fecd0 = Script_GetCounter(0x25) + Script_GetCounter(0x26);
    ovl0_func_800b907c(0x26 - ovl0_D_800fecd0);
    return 0;
}
