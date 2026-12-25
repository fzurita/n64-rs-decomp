/* Merged Pure-C TU: ovl0/levels/chandrila (17 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 ovl0_D_800fed30;
extern s32 ovl0_D_800fed34;
extern s32 ovl0_D_800fed38;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern f32 ovl0_func_800b916c(const char *);
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b8e0c();
extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern s32 ovl0_func_800b907c();
void ovl0_func_800f8a84(f32 arg0);
void ovl0_func_800f8b70(void);
void ovl0_func_800f8bb4(void);
void ovl0_func_800f8be4(void);
void ovl0_func_800f8c08(void);
void ovl0_func_800f8c60(void);
void ovl0_func_800f8c84(void);
void ovl0_func_800f8cb8(void);
void ovl0_func_800f8ce0(void);
void ovl0_func_800f8d14(void);
void ovl0_func_800f8d4c(void);
void ovl0_func_800f8d80(void);
void ovl0_func_800f8db8(void);

s32 ovl0_func_800f87e0(void) {
    ovl0_D_800fed30 = 0.0f;
    ovl0_D_800fed34 = 0;
    ovl0_D_800fed38 = 1;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f8b70, 0xB, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8bb4, 0, 0, 0xA, 2);
    ovl0_func_800b90fc(&ovl0_func_800f8be4, 0x3D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8d4c, 0x61, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8d14, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8cb8, 0, 0, 0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f8c60, 0, 0, 0x28, 3);
    ovl0_func_800b90fc(&ovl0_func_800f8d80, 0x4D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8db8, 0x5C, 1, 0, 0);
    return 0;
}

s32 ovl0_func_800f892c(f32 arg0) {
    extern s32 ovl0_func_800b8ee8();
    extern s32 ovl0_func_800b95e8(s32, f32);

    if (ovl0_func_800b8e68(0x51) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.0f);
    }
    if (ovl0_func_800b8ee8(0x14) >= 7) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.0f);
    }
    if (ovl0_func_800b8ee8(0x1F) >= 3) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.0f);
    }
    if (ovl0_func_800b8ee8(0xA) >= 4) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x1D0, 0.0f);
    }
    if ((ovl0_func_800b8ee8(0x20) > 0) && (ovl0_func_800b8ee8(0x1E) >= 3) && (ovl0_func_800b8e68(0x61) == 1)) {
        ovl0_func_800b9038();
    }
    if (ovl0_D_800fed38 != 0) {
        ovl0_func_800f8a84(arg0);
    }
    return 0;
}
static const char s_city_cam_01[] = "City_Cam_01";
static const char s_musicrng[] = "MUSICRNG_LevelSettings";
static const char s_camera_at_st[] = "Camera_AT_ST";
static const char s_city_cam_02[] = "City_Cam_02";
static const char s_train_engine[] = "Train_Engine";


void ovl0_func_800f8a84(f32 arg0) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b962c(const char *, s32);
f32 d;
    if (ovl0_func_800b8ee8(0x78) == 0) {
        d = ovl0_func_800b916c("Train_Cargo_02");
    } else if (ovl0_func_800b8ee8(0x79) == 0) {
        d = ovl0_func_800b916c("Train_Cargo_01");
    } else {
        d = ovl0_func_800b916c(s_train_engine);
    }
    if (d < 20.0f) {
        if (ovl0_D_800fed34 == 0) {
            ovl0_D_800fed34 = 1;
            ovl0_func_800b962c(s_musicrng, 1);
        }
        ovl0_D_800fed30 = 10.0f;
    } else if (ovl0_D_800fed34 != 0) {
        ovl0_D_800fed30 -= arg0;
        if (ovl0_D_800fed30 <= 0.0f) {
            ovl0_D_800fed34 = 0;
            ovl0_func_800b962c(s_musicrng, 0);
        }
    }
}

void ovl0_func_800f8b70(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x37, 0.0f);
    ovl0_func_800b95e8(0x11A, 0.0f);
    ovl0_func_800b95e8(0xBF, 1.5f);
}

void ovl0_func_800f8bb4(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x38, 0.0f);
    ovl0_func_800b95e8(0x11A, 0.20000000298023224f);
}

void ovl0_func_800f8be4(void) {
    ovl0_func_800b9130(&ovl0_func_800f8c08, 1.5f);
}

void ovl0_func_800f8c08(void) {
    extern s32 ovl0_func_800b9150();
    extern f32 ovl0_func_800b95e8();
    extern void ovl0_func_800b962c();
    extern void ovl0_func_800b9664();
ovl0_func_800b9150(s_city_cam_01);
    ovl0_func_800b95e8(0x1D1, 0);
    ovl0_func_800b9664(4);
    ovl0_func_800b8e0c(0x78, 1);
    ovl0_D_800fed38 = 0;
    ovl0_func_800b962c(s_musicrng, 0);
}

void ovl0_func_800f8c60(void) {
    ovl0_func_800b9130(&ovl0_func_800f8c84, 1.5f);
}

void ovl0_func_800f8c84(void) {
    extern s32 ovl0_func_800b9150(void *);
    extern f32 ovl0_func_800b95e8(s32, f32);
    extern void ovl0_func_800b9664(s32);

    ovl0_func_800b9150(s_camera_at_st);
    ovl0_func_800b95e8(0x2CA, 5.0f);
    ovl0_func_800b9664(3);
}

void ovl0_func_800f8cb8(void) {
    ovl0_func_800b9130(&ovl0_func_800f8ce0, 0.20000000298023224f);
}

void ovl0_func_800f8ce0(void) {
    extern s32 ovl0_func_800b9150();
    extern f32 ovl0_func_800b95e8();
    extern void ovl0_func_800b9664();

    ovl0_func_800b9150(s_city_cam_02);
    ovl0_func_800b95e8(0x2A5, 0);
    ovl0_func_800b9664(4);
}

void ovl0_func_800f8d14(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x1E6, 0.0f);
    ovl0_func_800b95e8(0x256, 0.0f);
}

void ovl0_func_800f8d4c(void) {
ovl0_func_800b9244(s_train_engine, 0.0f, 0, 2.0f);
    ovl0_func_800b8f7c(1);
}

void ovl0_func_800f8d80(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0xAB, 0.0f);
    ovl0_func_800b95e8(0x11B, 0.0f);
}

void ovl0_func_800f8db8(void) {
    extern f32 ovl0_func_800b95e8();

    ovl0_func_800b95e8(0x296, 0);
}

s32 ovl0_func_800f8dd8(void) {
    return 0;
}

s32 ovl0_func_800f8de0(void) {
    extern s32 ovl0_func_800b8ee8();

    ovl0_func_800b907c(4 - ovl0_func_800b8ee8(0xA));
    return 0;
}
