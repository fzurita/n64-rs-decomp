/* Merged Pure-C TU: ovl0/levels/calamari (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fed90;
extern f32 ovl0_D_800fed94;
extern s32 ovl0_D_800fed98;
extern s32 ovl0_D_800fed9c;
extern s32 ovl0_D_800feda0;
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b8de0();
extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern void ovl0_func_800b95c4();
extern s32 ovl0_func_800b962c(const char *, s32);
extern s32 ovl0_func_800b8e0c();
extern s32 ovl0_func_800b907c();
void ovl0_func_800f9e50(f32 arg0);
void ovl0_func_800f9f78(void);
void ovl0_func_800f9fa0(void);
void ovl0_func_800f9fc8(void);
void ovl0_func_800f9fe4(void);
void ovl0_func_800fa01c(void);
void ovl0_func_800fa038(void);
void ovl0_func_800fa058(void);
void ovl0_func_800fa078(void);

s32 ovl0_func_800f9aa0(void) {
    ovl0_D_800fed98 = 0;
    ovl0_D_800fed9c = 0;
    ovl0_D_800feda0 = 0;
    ovl0_D_800fed90 = 0;
    ovl0_D_800fed94 = 0.0f;
    ovl0_func_800b90fc(&ovl0_func_800f9f78, 0, 0, 2, 1);
    ovl0_func_800b90fc(&ovl0_func_800f9fa0, 0, 0, 2, 2);
    ovl0_func_800b90fc(&ovl0_func_800f9fc8, 0, 0, 3, 5);
    ovl0_func_800b90fc(&ovl0_func_800f9fe4, 0x12, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa01c, 0, 0, 1, 8);
    ovl0_func_800b90fc(&ovl0_func_800fa038, 0, 0, 1, 5);
    ovl0_func_800b90fc(&ovl0_func_800fa058, 0, 0, 1, 2);
    ovl0_func_800b90fc(&ovl0_func_800fa078, 0, 0, 0x78, 1);
    ovl0_func_800b90fc(&ovl0_func_800fa078, 0, 0, 0x79, 1);
    ovl0_func_800b90fc(&ovl0_func_800fa078, 0, 0, 0x7A, 1);
    return 0;
}

s32 ovl0_func_800f9c1c(f32 arg0) {
    extern s32 ovl0_func_800b8ee8();
    extern f32 ovl0_func_800b916c();
    extern s32 ovl0_func_800b95e8(s32, f32);
s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_v0;

    temp_s0 = ovl0_func_800b8ee8(0xA);
    temp_s1 = ovl0_func_800b8ee8(0xB);
    temp_s0_2 = temp_s0 + temp_s1 + ovl0_func_800b8ee8(0xC);
    if (ovl0_D_800fed98 == 0) {
        if ((ovl0_func_800b8ee8(1) >= 0x19) && (ovl0_func_800b8de0() == 0)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9004();
            ovl0_func_800b95c4(0x250);
        }
        if (ovl0_func_800b8ee8(1) >= 0x12) {
            temp_v0 = ovl0_func_800b8de0();
            if (temp_v0 == 1) {
                ovl0_D_800fed98 = temp_v0;
                ovl0_func_800b9004();
                ovl0_func_800b95c4(0x250);
            }
        }
        if ((ovl0_func_800b8ee8(1) >= 0xB) && (ovl0_func_800b8de0() == 2)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9004();
            ovl0_func_800b95c4(0x250);
        }
        if ((ovl0_func_800b8ee8(1) >= 9) && (ovl0_func_800b8de0() == 3)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9004();
            ovl0_func_800b95c4(0x250);
        }
        if ((ovl0_func_800b8ee8(2) >= 3) && (temp_s0_2 == 0x14)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9038();
            ovl0_func_800b8f7c(2);
        }
        if ((ovl0_D_800fed9c == 0) && (ovl0_func_800b916c("Dev_South") <= 15.0f)) {
            ovl0_D_800fed9c = 1;
            ovl0_func_800b95e8(0x270, 0.0f);
            ovl0_func_800b95e8(0x2AE, 1.0f);
        }
        if ((ovl0_D_800feda0 == 0) && (temp_s0_2 < 0x14) && (ovl0_func_800b8ee8(2) == 3)) {
            ovl0_D_800feda0 = 1;
            ovl0_func_800b95e8(0x24F, 2.0f);
            ovl0_func_800b95e8(0x2AD, 2.0f);
        }
    }
    ovl0_func_800f9e50(arg0);
    return 0;
}

void ovl0_func_800f9e50(f32 arg0) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern f32 ovl0_func_800b916c(const char *);
f32 d;
    if (ovl0_func_800b8ee8(0x78) == 0) {
        d = ovl0_func_800b916c("Dev_South");
    } else if (ovl0_func_800b8ee8(0x79) == 0) {
        d = ovl0_func_800b916c("Dev_North");
    } else if (ovl0_func_800b8ee8(0x7A) == 0) {
        d = ovl0_func_800b916c("Dev_East");
    } else {
        if (ovl0_D_800fed90 != 2) {
            ovl0_D_800fed90 = 2;
            ovl0_func_800b962c("MUSICRNG_LevelSettings", 2);
        }
        return;
    }
    if (d < 30.0f) {
        if (ovl0_D_800fed90 != 1) {
            ovl0_D_800fed90 = 1;
            ovl0_func_800b962c("MUSICRNG_LevelSettings", 1);
        }
        ovl0_D_800fed94 = 6.0f;
    } else if (ovl0_D_800fed90 == 1) {
        ovl0_D_800fed94 -= arg0;
        if (ovl0_D_800fed94 <= 0.0f) {
            ovl0_D_800fed90 = 0;
            ovl0_func_800b962c("MUSICRNG_LevelSettings", 0);
        }
    }
}

void ovl0_func_800f9f78(void) {
    ovl0_func_800b95c4(0x1FC);
    ovl0_func_800b8e0c(7, 1);
}

void ovl0_func_800f9fa0(void) {
    ovl0_func_800b95c4(0x1EB);
    ovl0_func_800b8e0c(6, 1);
}

void ovl0_func_800f9fc8(void) {
    ovl0_func_800b95c4(0x230);
}

void ovl0_func_800f9fe4(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x2AF, 0.0f);
    ovl0_func_800b95e8(0x2B0, 0.0f);
}

void ovl0_func_800fa01c(void) {
    ovl0_func_800b95c4(0x48);
}

void ovl0_func_800fa038(void) {
    extern f32 ovl0_func_800b95e8();

    ovl0_func_800b95e8(0x293, 0);
}

void ovl0_func_800fa058(void) {
    extern f32 ovl0_func_800b95e8();

    ovl0_func_800b95e8(0xBA, 0);
}

void ovl0_func_800fa078(void) {
    ovl0_D_800fed94 = 0.0f;
}

s32 ovl0_func_800fa084(void) {
    return 0;
}

s32 ovl0_func_800fa08c(void) {
    extern s32 ovl0_func_800b8ee8();

    s32 temp_s0;

    temp_s0 = ovl0_func_800b8ee8(1);
    ovl0_func_800b907c(0x5C - (temp_s0 + ovl0_func_800b8ee8(5)));
    return 0;
}
