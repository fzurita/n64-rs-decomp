/* Merged Pure-C TU: ovl0/levels/corellia (33 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fec40;
extern s32 ovl0_D_800fec44;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 Script_DamageActor();
extern s32 Script_GetFlag();
extern s32 Script_FailMission();
extern s32 Script_WinMission();
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 ovl0_func_800b907c(s32);
void ovl0_func_800f4af4(void);
void Mission_Corellia_Count1_Flag6_Flag27_Etc(void);
void ovl0_func_800f4bb0(void);
void ovl0_func_800f4bd0(void);
void ovl0_func_800f4c0c(void);
void ovl0_func_800f4c78(void);
void ovl0_func_800f4cb0(void);
void ovl0_func_800f4cd0(void);
void ovl0_func_800f4cfc(void);
void Mission_Corellia_Later_Say4_Say236_Etc(void);
void Mission_Corellia_CutsceneCameraCM1_Countf_Flag8_Etc(void);
void ovl0_func_800f4dec(void);
void ovl0_func_800f4e08(void);
void ovl0_func_800f4e28(void);
void ovl0_func_800f4e48(void);
void ovl0_func_800f4e74(void);
void ovl0_func_800f4eb0(void);
void ovl0_func_800f4f00(void);
void ovl0_func_800f4f20(void);
void Mission_Corellia_Flag13_Flag14_Count17_Etc(void);
void ovl0_func_800f4fac(void);
void ovl0_func_800f4fe4(void);
void ovl0_func_800f5004(void);
void ovl0_func_800f5024(void);
void ovl0_func_800f505c(void);
void Mission_Corellia_DamageTechCenterMain(void);
void Mission_Corellia_DamageGVTBLDGmain_e0ab4(void);
void ovl0_func_800f50c8(void);

s32 ovl0_func_800f4660(void) {
    extern s32 Script_SetObjectiveBit();

    ovl0_D_800fec40 = 0;
    ovl0_D_800fec44 = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f4f20, 0, 0, 0x19, 2);
    ovl0_func_800b90fc(&ovl0_func_800f4fe4, 0x1A, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5024, 0x1C, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4f00, 0, 0, 0x12, 2);
    ovl0_func_800b90fc(&ovl0_func_800f4cd0, 0, 0, 5, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4af4, 0, 0, 0x1D, 6);
    ovl0_func_800b90fc(&ovl0_func_800f4bd0, 0, 0, 3, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4c78, 0, 0, 4, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4cb0, 0, 0, 0xA, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4e74, 0, 0, 0xE, 4);
    ovl0_func_800b90fc(&ovl0_func_800f4eb0, 0x11, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4cfc, 0, 0, 0x13, 8);
    ovl0_func_800b90fc(&ovl0_func_800f4fac, 0, 0, 0x15, 2);
    ovl0_func_800b90fc(&ovl0_func_800f505c, 0x24, 1, 0, 0);
    ovl0_func_800b90fc(&Mission_Corellia_DamageTechCenterMain, 0x25, 1, 0, 0);
    ovl0_func_800b90fc(&Mission_Corellia_DamageGVTBLDGmain_e0ab4, 0x26, 1, 0, 0);
    Script_SetObjectiveBit(1, 1);
    Script_SetObjectiveBit(1, 2);
    Script_SetObjectiveBit(1, 3);
    Script_SetObjectiveBit(1, 4);
    ovl0_func_800b90fc(&ovl0_func_800f50c8, 0, 0, 0x6F, 3);
    return 0;
}

s32 Mission_Corellia_Update(void) {
    extern s32 Script_GetCounter();
    extern s32 Script_SetBonusBit();
    extern s32 Script_SayDelayed(s32, f32);

    if ((Script_GetFlag(4) > 0) && (ovl0_D_800fec40 == 0)) {
        ovl0_D_800fec40 = 1;
        Script_FailMission();
        Script_DamageActor("Han_Solo_Stationary", 0x1869F);
        Script_DamageActor("Rieekan_Shuttle_Stationary", 0x1869F);
        Script_SayDelayed(0x140, 0.0f);
        Script_SayDelayed(0x14B, 0.5f);
    }
    if ((Script_GetFlag(0x12) > 0) && (ovl0_D_800fec40 == 0)) {
        ovl0_D_800fec40 = 1;
        Script_FailMission();
        Script_SayDelayed(0x237, 0.0f);
        Script_SayDelayed(6, 0.0f);
        Script_SayDelayed(0x5D, 0.5f);
    }
    if (Script_GetCounter(0x16) > 0) {
        Script_SetBonusBit(2);
        Script_SetBonusBit(3);
        Script_SetBonusBit(4);
        Script_WinMission();
        Script_SayDelayed(7, 0.0f);
    }
    if ((Script_GetFlag(0x15) > 0) && (ovl0_D_800fec40 == 0)) {
        ovl0_D_800fec40 = 1;
        Script_FailMission();
        Script_SayDelayed(0x56, 0.0f);
        Script_SayDelayed(0x5D, 0.5f);
    }
    return 0;
}
static const char s_cam_gvt_bldg[] = "Camera_Gvt_Bldg";
static const char s_cam_cm_1[] = "Camera_CM_1";
static const char s_cam_solo_new[] = "Camera_Solo_New";
static const char s_cam_hl_shuttle[] = "Camera_HL_Shuttle";
static const char s_gvt_bldg_main[] = "GVT_BLDG_main";
static const char s_tech_center_main[] = "Tech_Center_Main";


void Mission_Corellia_Flagb_Flagc_CutsceneCameraSoloNew_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_PlayCutscene(void *);
    extern s32 Script_SayDelayed(s32, f32);

    Script_SetFlag(0xB, 1);
    Script_SetFlag(0xC, 1);
    Script_PlayCutscene(s_cam_solo_new);
    Script_SayDelayed(0x1E8, 0.0f);
    Script_SayDelayed(0x1E6, 0.0f);
    Script_SayDelayed(0x156, 0.0f);
    Script_SayDelayed(0x8D, 1.0f);
    Script_SayDelayed(1, 0.0f);
    Script_SayDelayed(0x13D, 0.0f);
    Script_SayDelayed(0x8E, 0.0f);
    Script_AddDeferredCall(&ovl0_func_800f4e28, 15.0f);
    Script_AddDeferredCall(&ovl0_func_800f4e08, 16.0f);
    Script_AddDeferredCall(&ovl0_func_800f5004, 20.0f);
    Script_SetFlag(0x6F, 0);
    Script_AddDeferredCall(&ovl0_func_800f4dec, 6.0f);
}

void ovl0_func_800f4af4(void) {
    Script_AddDeferredCall(&Mission_Corellia_Count1_Flag6_Flag27_Etc, 3.0f);
}

void Mission_Corellia_Count1_Flag6_Flag27_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_AddCounter(s32, s32);
    extern s32 Script_SetObjectiveBit(s32, s32);
    extern s32 Script_SetBonusBit(s32);
    extern s32 Script_PlayCutscene(void *);
    extern f32 Script_SayDelayed(s32, f32);

    Script_AddCounter(1, 6);
    Script_SetFlag(6, 1);
    Script_SetFlag(0x27, 1);
    Script_PlayCutscene(s_cam_gvt_bldg);
    Script_SayDelayed(0x5A, 0.5f);
    Script_SayDelayed(0x235, 0.0f);
    Script_AddCounter(0xD, 1);
    Script_AddDeferredCall(&ovl0_func_800f4bb0, 2.0f);
    Script_SetBonusBit(1);
    Script_SetObjectiveBit(0, 2);
    Script_SetFlag(0x6E, 1);
}

void ovl0_func_800f4bb0(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(6, 0);
}

void ovl0_func_800f4bd0(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x101, 0.0f);
    Script_AddDeferredCall(&ovl0_func_800f4c0c, 6.0f);
    Script_SetFlag(0x21, 1);
}

void ovl0_func_800f4c0c(void) {
    extern s32 Script_AddCounter();
    extern s32 Script_SetObjectiveBit();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SetObjectiveBit(0, 1);
    Script_SayDelayed(0x28D, 0.0f);
    Script_SayDelayed(0x11A, 0.2f);
    Script_SayDelayed(0x103, 0.0f);
    Script_SayDelayed(0x1EF, 0.0f);
    Script_AddCounter(0xC, 1);
}

void ovl0_func_800f4c78(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x275, 0.0f);
    Script_SayDelayed(0x234, 0.0f);
}

void ovl0_func_800f4cb0(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x233, 0);
}

void ovl0_func_800f4cd0(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x13C, 0.0f);
    Script_SayDelayed(0x5B, 2.5f);
}

void ovl0_func_800f4cfc(void) {
    Script_AddDeferredCall(&Mission_Corellia_Later_Say4_Say236_Etc, 3.0f);
}

void Mission_Corellia_Later_Say4_Say236_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_SetObjectiveBit(s32, s32);
    extern s32 Script_SayDelayed(s32, f32);

    Script_AddDeferredCall(&Mission_Corellia_CutsceneCameraCM1_Countf_Flag8_Etc, 5.0f);
    Script_SayDelayed(4, 0.5f);
    Script_SayDelayed(0x236, 0.5f);
    Script_SetObjectiveBit(0, 3);
    Script_SetFlag(0x28, 1);
}

void Mission_Corellia_CutsceneCameraCM1_Countf_Flag8_Etc(void) {
    extern s32 Script_SetFlag(s32, u8);
    extern s32 Script_AddCounter(s32, s32);
    extern s32 Script_PlayCutscene(void *);
    extern void Script_PlayJingle(s32);

    Script_PlayCutscene(s_cam_cm_1);
    Script_AddCounter(0xF, 1);
    Script_SetFlag(8, 1);
    Script_AddDeferredCall(&ovl0_func_800f4e48, 8.0f);
    Script_SetFlag(0x6E, 0);
    Script_SetFlag(0x6F, 1);
    Script_PlayJingle(3);
}

void ovl0_func_800f4dec(void) {
    extern void Script_PlayJingle();

    Script_PlayJingle(5);
}

void ovl0_func_800f4e08(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x1F, 1);
}

void ovl0_func_800f4e28(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x10, 1);
}

void ovl0_func_800f4e48(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(9, 1);
    Script_SetFlag(8, 0);
}

void ovl0_func_800f4e74(void) {
    extern s32 Script_AddCounter(s32, s32);
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x5C, 0.0f);
    Script_AddCounter(0x11, 1);
    Script_AddDeferredCall(&Mission_Corellia_Flagb_Flagc_CutsceneCameraSoloNew_Etc, 5.0f);
}

void ovl0_func_800f4eb0(void) {
    extern s32 Script_AddCounter();
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(3, 0.0f);
    Script_SayDelayed(2, 0.0f);
    Script_SayDelayed(0x8F, 0.0f);
    Script_AddCounter(0x14, 1);
}

void ovl0_func_800f4f00(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x11, 1);
}

void ovl0_func_800f4f20(void) {
    Script_AddDeferredCall(&Mission_Corellia_Flag13_Flag14_Count17_Etc, 3.0f);
}

void Mission_Corellia_Flag13_Flag14_Count17_Etc(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_AddCounter();
    extern s32 Script_PlayCutscene();
    extern f32 Script_SayDelayed();

    Script_SetFlag(0x13, 1);
    Script_SetFlag(0x14, 1);
    Script_AddCounter(0x17, 1);
    Script_PlayCutscene(s_cam_hl_shuttle);
    Script_SayDelayed(5, 0);
    Script_AddCounter(6, 1);
    Script_SetFlag(0x6F, 1);
}

void ovl0_func_800f4fac(void) {
    extern s32 Script_AddCounter();
    extern s32 Script_SetObjectiveBit();
    extern f32 Script_SayDelayed();

    Script_AddCounter(0x18, 1);
    Script_SayDelayed(0x29E, 0);
    Script_SetObjectiveBit(0, 4);
}

void ovl0_func_800f4fe4(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2F3, 2.0f);
}

void ovl0_func_800f5004(void) {
    extern f32 Script_SayDelayed();

    Script_SayDelayed(0x29F, 0);
}

void ovl0_func_800f5024(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x126, 0.0f);
    Script_SayDelayed(0x127, 0.0f);
}

void ovl0_func_800f505c(void) {
    Script_DamageActor(s_gvt_bldg_main, 0x3A98);
}

void Mission_Corellia_DamageTechCenterMain(void) {
    Script_DamageActor(s_tech_center_main, 0x32C8);
}

void Mission_Corellia_DamageGVTBLDGmain_e0ab4(void) {
    Script_DamageActor(s_gvt_bldg_main, 0x3A98);
}

void ovl0_func_800f50c8(void) {
    extern s32 Script_SetFlag();

    Script_SetFlag(0x6F, 0);
}

s32 ovl0_func_800f50e8(void) {
    return 0;
}

s32 ovl0_func_800f50f0(void) {
    extern s32 Script_GetCounter(s32);

    ovl0_D_800fec44 = Script_GetCounter(0x1B) + Script_GetCounter(0x1C);
    ovl0_func_800b907c(0x64 - ovl0_D_800fec44);
    return 0;
}
