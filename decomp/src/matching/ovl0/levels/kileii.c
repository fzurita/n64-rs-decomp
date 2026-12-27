/* Merged Pure-C TU: ovl0/levels/kileii (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 k_kileii_cut_cam_2;
extern s32 k_kileii_cut_cam_1;
extern s32 k_kileii_cut_cam_1c;
extern s32 k_kileii_cut_camera_shuttle_01;
extern s32 k_kileii_cut_wedge_cam_1;
extern s32 g_kileii_cam1_done;
extern s32 g_kileii_cam1c_done;
extern s32 g_kileii_cam2_done;
extern s32 g_kileii_shuttle_cam_done;
extern s32 g_kileii_wedge_cam_done;

extern s32 Script_SetFlag(s32, u8);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern s32 Script_GetCounter(s32);
extern void Script_SetBonusBit(s32);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(void *);
extern void Script_SayDelayed(s32, f32);
extern void Script_PlayJingle(s32);
extern void Script_SetVar70406c(f32);

s32 Mission_KileII_Update(void) {
    s32 obj1Done;
    s32 obj2Done;
    s32 obj3Done;
    s32 flag2A;
    s32 flag3A;
    s32 flag1B;
    s32 flag3B;
    s32 flag1C;
    s32 flag2C;

    obj1Done = Script_GetFlag(0x61);
    if ((obj1Done == 1) && (Script_GetFlag(0x62) == 0) && (Script_GetFlag(0x63) == 0) && (g_kileii_cam2_done == 0)) {
        g_kileii_cam2_done = obj1Done;
        Script_PlayCutscene(&k_kileii_cut_cam_2);
        Script_SetFlag(0x3D, 1);
        Script_SayDelayed(0x8A, 0.5f);
        Script_SayDelayed(0x11A, 0.5f);
    }
    if (Script_GetFlag(0x61) == 0) {
        obj2Done = Script_GetFlag(0x62);
        if ((obj2Done == 1) && (Script_GetFlag(0x63) == 0) && (g_kileii_cam1_done == 0)) {
            g_kileii_cam1_done = obj2Done;
            Script_PlayCutscene(&k_kileii_cut_cam_1);
            Script_SetFlag(0x40, 1);
            Script_SayDelayed(0x2A6, 0.5f);
            Script_SayDelayed(0x8B, 3.0f);
        }
    }
    if ((Script_GetFlag(0x61) == 0) && (Script_GetFlag(0x62) == 0)) {
        obj3Done = Script_GetFlag(0x63);
        if ((obj3Done == 1) && (g_kileii_cam1c_done == 0)) {
            g_kileii_cam1c_done = obj3Done;
            Script_PlayCutscene(&k_kileii_cut_cam_1c);
            Script_SetFlag(0x43, 1);
            Script_SayDelayed(0x2A6, 0.5f);
            Script_SayDelayed(0x8A, 3.0f);
        }
    }
    if ((Script_GetCounter(0x14) >= 0x15) && (Script_GetFlag(0x61) == 0)) {
        Script_SetFlag(0x61, 1);
        Script_AddCounter(0x63, 1);
        Script_SetBonusBit(2);
        Script_SetFlag(0x78, 1);
    }
    if ((Script_GetCounter(0x1E) >= 0xA) && (Script_GetFlag(0x62) == 0)) {
        Script_SetFlag(0x62, 1);
        Script_AddCounter(0x63, 1);
        Script_SetBonusBit(1);
        Script_SetFlag(0x79, 1);
    }
    if ((Script_GetCounter(0x28) >= 6) && (Script_GetFlag(0x63) == 0)) {
        Script_SetFlag(0x63, 1);
        Script_AddCounter(0x63, 1);
        Script_SetBonusBit(3);
        Script_SetFlag(0x7A, 1);
    }
    if ((Script_GetCounter(0x28) >= 6) && (Script_GetCounter(0x1E) >= 0xA) && (Script_GetFlag(0x6A) == 0) && (g_kileii_shuttle_cam_done == 0)) {
        g_kileii_shuttle_cam_done = 1;
        Script_SetFlag(0x29, 1);
        Script_PlayCutscene(&k_kileii_cut_camera_shuttle_01);
        Script_PlayJingle(3);
    }
    if (Script_GetCounter(0x14) >= 0x13) {
        flag2A = Script_GetFlag(0x62);
        if (flag2A == 1) {
            flag3A = Script_GetFlag(0x63);
            if ((flag3A == flag2A) && (g_kileii_wedge_cam_done == 0)) {
                g_kileii_wedge_cam_done = flag3A;
                Script_SetFlag(0x32, 1);
                Script_PlayCutscene(&k_kileii_cut_wedge_cam_1);
                Script_SayDelayed(0x23D, 0.0f);
                Script_SayDelayed(0x155, 0.5f);
                Script_SayDelayed(0x89, 0.0f);
                Script_SayDelayed(0x103, 0.0f);
                Script_SayDelayed(0x156, 0.5f);
                Script_SayDelayed(0x149, 0.5f);
            }
        }
    }
    flag1B = Script_GetFlag(0x61);
    if ((flag1B == 1) && (Script_GetCounter(0x1E) >= 8)) {
        flag3B = Script_GetFlag(0x63);
        if ((flag3B == flag1B) && (g_kileii_wedge_cam_done == 0)) {
            g_kileii_wedge_cam_done = flag3B;
            Script_SetFlag(0x32, 1);
            Script_PlayCutscene(&k_kileii_cut_wedge_cam_1);
            Script_SayDelayed(0x23D, 0.0f);
            Script_SayDelayed(0x155, 0.5f);
            Script_SayDelayed(0x89, 0.0f);
            Script_SayDelayed(0x103, 0.0f);
            Script_SayDelayed(0x156, 0.5f);
            Script_SayDelayed(0x149, 0.5f);
        }
    }
    flag1C = Script_GetFlag(0x61);
    if (flag1C == 1) {
        flag2C = Script_GetFlag(0x62);
        if ((flag2C == flag1C) && (Script_GetCounter(0x28) >= 4) && (g_kileii_wedge_cam_done == 0)) {
            g_kileii_wedge_cam_done = flag2C;
            Script_SetFlag(0x32, 1);
            Script_PlayCutscene(&k_kileii_cut_wedge_cam_1);
            Script_SayDelayed(0x23D, 0.0f);
            Script_SayDelayed(0x155, 0.5f);
            Script_SayDelayed(0x89, 0.0f);
            Script_SayDelayed(0x103, 0.0f);
            Script_SayDelayed(0x156, 0.5f);
            Script_SayDelayed(0x149, 0.5f);
        }
    }
    if (Script_GetCounter(0x63) >= 3) {
        Script_WinMission();
    }
    return 0;
}

s32 Mission_KileII_Init(void) {
    g_kileii_cam1_done = 0;
    g_kileii_cam1c_done = 0;
    g_kileii_cam2_done = 0;
    g_kileii_shuttle_cam_done = 0;
    g_kileii_wedge_cam_done = 0;
    Script_SetVar70406c(7.5f);
    return 0;
}

s32 Mission_KileII_Start(void) {
    return 0;
}
