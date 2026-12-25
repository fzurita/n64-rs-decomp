/* Merged Pure-C TU: ovl0/game/craft_thruster_fx_2 (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fd280;
extern s32 ovl0_D_800fd284;
extern s32 ovl0_D_800fd288;
extern s32 ovl0_D_800fd28c;
extern s32 ovl0_D_800fd290;
extern s32 ovl0_D_800fd294;
extern s32 ovl0_D_800fd298;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 ovl0_func_800b8c60(const char *, s32);
extern s32 ovl0_func_800b8e68(s32);
extern void ovl0_func_800b8f7c(s32);
extern f32 ovl0_func_800b8fac(s32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b9150(const char *);
extern f32 ovl0_func_800b916c(const char *);
extern s32 ovl0_func_800b942c(const char *);
extern void ovl0_func_800b9664(s32);
extern s32 ovl0_func_800b8e8c();
extern s32 ovl0_func_800b907c();
void ovl0_func_800f34ac(void);
void ovl0_func_800f34f4(void);

s32 ovl0_func_800f2c50(void) {
    extern s32 ovl0_func_800b8e0c();
    extern s32 ovl0_func_800b8f2c();
    extern f32 ovl0_func_800b8fc8();

    ovl0_D_800fd280 = 0;
    ovl0_D_800fd284 = 0;
    ovl0_D_800fd288 = 0;
    ovl0_D_800fd28c = 0;
    ovl0_D_800fd290 = 0;
    ovl0_D_800fd294 = 0;
    ovl0_D_800fd298 = 0;
    ovl0_func_800b8e0c(0x61, 1);
    ovl0_func_800b8e0c(0x62, 1);
    ovl0_func_800b8e0c(5, 1);
    ovl0_func_800b90fc(&ovl0_func_800f34f4, 0, 0, 1, 0x15);
    ovl0_func_800b90fc(&ovl0_func_800f34ac, 0, 0, 0x14, 1);
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b8e0c(0x3C, 1);
    ovl0_func_800b8fc8(2, 0);
    ovl0_func_800b8f2c(1, 1);
    ovl0_func_800b8f2c(1, 2);
    ovl0_func_800b8f2c(1, 3);
    ovl0_func_800b8f2c(1, 4);
    return 0;
}

s32 ovl0_func_800f2d5c(void) {
    extern s32 ovl0_func_800b8e0c(s32, s32);
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b8f2c(s32, s32);
    extern f32 ovl0_func_800b8fc8(s32, f32);
    extern void ovl0_func_800b95e8(s32, f32);

    if (ovl0_func_800b8ee8(2) >= 3) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x229, 0.3f);
        return 0;
    }
    if (ovl0_func_800b8ee8(3) >= 9) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x22A, 0.3f);
        return 0;
    }
    if (ovl0_func_800b8ee8(0xA) >= 6) {
        ovl0_func_800b8f7c(3);
        ovl0_func_800b8f7c(4);
        ovl0_func_800b9038();
        return 0;
    }
    if (ovl0_func_800b8fac(2) >= 29.0f && ovl0_func_800b916c("ROGUE_10") >= 32.0f && ovl0_func_800b942c("ROGUE_10") > 0) {
        ovl0_func_800b8c60("ROGUE_10", 0x1E);
    }
    if (ovl0_func_800b8fac(6) >= 6.0f && ovl0_func_800b8e68(0x3C) == 1 && ovl0_D_800fd294 == 1) {
        ovl0_func_800b8e0c(0x3C, 0);
        ovl0_func_800b8e0c(0x3D, 1);
    }
    if (ovl0_func_800b8e68(0x1F) == 1 && ovl0_func_800b8e68(0x18) == 1 && ovl0_func_800b8e68(0x19) == 1 && ovl0_func_800b8e68(0x33) == 0) {
        ovl0_func_800b8e0c(0x33, 1);
    }
    if (ovl0_func_800b8e68(0x26) == 1 && ovl0_func_800b8e68(0x27) == 1 && ovl0_func_800b8e68(0x1B) == 1 && ovl0_func_800b8e68(0x1C) == 1 && ovl0_func_800b8e68(0x1D) == 1 && ovl0_func_800b8e68(0x34) == 0) {
        ovl0_func_800b8e0c(0x34, 1);
    }
    if (ovl0_func_800b8e68(0x20) == 1 && ovl0_func_800b8e68(0x21) == 1 && ovl0_func_800b8e68(0x28) == 1 && ovl0_func_800b8e68(0x29) == 1 && ovl0_func_800b8e68(0x2A) == 1 && ovl0_func_800b8e68(0x2B) == 1 && ovl0_func_800b8e68(0x35) == 0) {
        ovl0_func_800b8e0c(0x35, 1);
    }
    if (ovl0_func_800b8e68(0x22) == 1 && ovl0_func_800b8e68(0x23) == 1 && ovl0_func_800b8e68(0x2D) == 1 && ovl0_func_800b8e68(0x2E) == 1 && ovl0_func_800b8e68(0x2F) == 1 && ovl0_func_800b8e68(0x36) == 0) {
        ovl0_func_800b8e0c(0x36, 1);
    }
    if (ovl0_func_800b8e68(0x24) == 1 && ovl0_func_800b8e68(0x25) == 1 && ovl0_func_800b8e68(0x37) == 0) {
        ovl0_func_800b8e0c(0x37, 1);
    }
    if (ovl0_func_800b8e68(0x18) == 1 && ovl0_func_800b8e68(0x19) == 1 && ovl0_func_800b8e68(0x1A) == 0) {
        ovl0_func_800b8e0c(0x1A, 1);
    }
    if (ovl0_func_800b8e68(0x1B) == 1 && ovl0_func_800b8e68(0x1C) == 1 && ovl0_func_800b8e68(0x1D) == 1 && ovl0_func_800b8e68(0x1E) == 0) {
        ovl0_func_800b8e0c(0x1E, 1);
    }
    if (ovl0_func_800b8e68(0x28) == 1 && ovl0_func_800b8e68(0x29) == 1 && ovl0_func_800b8e68(0x2A) == 1 && ovl0_func_800b8e68(0x2B) == 1 && ovl0_func_800b8e68(0x2C) == 0) {
        ovl0_func_800b8e0c(0x2C, 1);
    }
    if (ovl0_func_800b8e68(0x2D) == 1 && ovl0_func_800b8e68(0x2E) == 1 && ovl0_func_800b8e68(0x2F) == 1 && ovl0_func_800b8e68(0x30) == 0) {
        ovl0_func_800b8e0c(0x30, 1);
    }
    if (ovl0_D_800fd298 == 1 && ovl0_func_800b8fac(7) >= 6.0f) {
        ovl0_D_800fd298 = 0;
    }
    if (ovl0_D_800fd298 == 0) {
        if (ovl0_D_800fd280 == 0) {
            ovl0_D_800fd280 = 1;
            ovl0_D_800fd298 = 1;
            ovl0_func_800b8fc8(7, 5.0f);
            return 0;
        }
        if (ovl0_D_800fd280 == 1 && ovl0_D_800fd284 == 0) {
            ovl0_D_800fd284 = 1;
            ovl0_D_800fd298 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x224, 0.3f);
            return 0;
        }
        if (ovl0_D_800fd284 == 1 && ovl0_D_800fd288 == 0) {
            ovl0_D_800fd288 = 1;
            ovl0_D_800fd298 = 1;
            ovl0_func_800b8fc8(7, 5.0f);
            ovl0_func_800b8f2c(0, 1);
            ovl0_func_800b8f2c(0, 2);
            return 0;
        }
        if (ovl0_func_800b8e68(0x1F) == 0 && ovl0_func_800b8e68(5) == 0 && ovl0_func_800b8e68(0x1A) == 0 && ovl0_D_800fd28c == 0) {
            ovl0_D_800fd28c = 1;
            ovl0_D_800fd298 = 1;
            ovl0_func_800b8fc8(7, 1.0f);
            ovl0_func_800b95e8(0x225, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8e68(0x16) == 1 && ovl0_D_800fd290 == 0) {
            ovl0_D_800fd290 = 1;
            ovl0_D_800fd298 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1F0, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8ee8(1) >= 0x15 && ovl0_D_800fd294 == 0) {
            ovl0_D_800fd294 = 1;
            ovl0_D_800fd298 = 1;
            ovl0_func_800b8f7c(1);
            ovl0_func_800b8f7c(2);
            ovl0_func_800b9150("CameraPosition_01");
            ovl0_func_800b8fc8(6, 0.0f);
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x228, 2.0f);
            ovl0_func_800b8f2c(0, 3);
            ovl0_func_800b8f2c(0, 4);
            ovl0_func_800b9664(4);
        }
        return 0;
    }
    return 0;
}

void ovl0_func_800f34ac(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x26E, 0.3f);
    ovl0_func_800b95e8(0x148, 0.3f);
    ovl0_func_800b95e8(0x270, 0.3f);
}

void ovl0_func_800f34f4(void) {
    ovl0_func_800b8e8c(0x73, 6);
}

s32 ovl0_func_800f3514(void) {
    return 0;
}

s32 ovl0_func_800f351c(void) {
    extern s32 ovl0_func_800b8ee8();

    s32 temp_s0;

    temp_s0 = ovl0_func_800b8ee8(2);
    ovl0_func_800b907c(0x33 - (temp_s0 + ovl0_func_800b8ee8(3)));
    return 0;
}
