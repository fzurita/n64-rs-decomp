/* Merged Pure-C TU: ovl0/levels/kessel1 (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800feca0;
extern s32 ovl0_D_800feca4;
extern s32 ovl0_D_800feca8;
extern s32 ovl0_D_800fecac;
extern s32 ovl0_D_800fecb4;
extern s32 ovl0_D_800fecb0;
extern f32 ovl0_D_800fecb8;

extern s32 ovl0_func_800b907c();
extern u8 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b9150(void *);
extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern void ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664(s32);
extern void ovl0_func_800b962c();
extern s32 ovl0_func_800b90fc();
extern void ovl0_func_800b9648();
extern void ovl0_func_800b95c4();
void ovl0_func_800f68bc(f32 arg0);
void ovl0_func_800f6ab8(void);
void ovl0_func_800f6ad4(void);
void ovl0_func_800f6af0(void);
void ovl0_func_800f6b0c(void);
void ovl0_func_800f6b5c(void);
static const char s_musicrng[] = "MUSICRNG_LevelSettings";


s32 ovl0_func_800f6650(void) {
    extern s32 ovl0_func_800b8ee8();

    s32 temp_s0;

    temp_s0 = ovl0_func_800b8ee8(0x80);
    ovl0_func_800b907c(-(temp_s0 + ovl0_func_800b8ee8(0x80)));
    return 0;
}

s32 ovl0_func_800f6690(f32 arg0) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b8f2c(s32, s32);
    extern f32 ovl0_func_800b916c(void *);

    s32 temp_v0;
    s32 temp_v0_2;

    if ((ovl0_func_800b916c("train_1_engine") <= 15.0f) && (ovl0_D_800feca0 == 0)) {
        ovl0_D_800feca0 = 1;
        ovl0_func_800b8e0c(8, 1);
        ovl0_func_800b8f2c(0, 1);
        ovl0_func_800b95e8(0x15A, 0.0f);
        ovl0_func_800b95e8(0x266, 2.0f);
        ovl0_D_800fecb4 = 1;
    }
    if ((ovl0_func_800b916c("imp_trans2") <= 10.0f) && (ovl0_D_800feca4 == 0)) {
        ovl0_D_800feca4 = 1;
        ovl0_func_800b8e0c(6, 1);
        ovl0_func_800b95e8(0x158, 0.0f);
        ovl0_func_800b95e8(0x265, 2.0f);
        ovl0_func_800b95e8(0xE2, 0.0f);
    }
    temp_v0 = ovl0_func_800b8e68(5);
    if ((temp_v0 == 1) && (ovl0_D_800feca8 == 0)) {
        ovl0_D_800feca8 = temp_v0;
        ovl0_func_800b9004();
        ovl0_func_800b9150("camera1");
        ovl0_func_800b95e8(0x267, 0.0f);
        ovl0_func_800b9244("train_1_engine", 0.05f, 0, 5.0f);
        ovl0_func_800b9664(6);
    }
    temp_v0_2 = ovl0_func_800b8ee8(3);
    if ((temp_v0_2 == 1) && (ovl0_D_800feca8 == 0)) {
        ovl0_D_800feca8 = temp_v0_2;
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x15F, 0.0f);
        ovl0_func_800b95e8(0xFD, 2.0f);
    }
    if ((ovl0_func_800b8ee8(5) == 7) && (ovl0_D_800fecac == 0)) {
        ovl0_D_800fecac = 1;
        ovl0_func_800b9038();
        ovl0_func_800b8f7c(1);
        ovl0_func_800b8f7c(2);
        ovl0_func_800b9244("train_1_engine", 0.025f, 0, 5.0f);
        ovl0_func_800b95e8(0x11E, 1.0f);
        ovl0_func_800b95e8(0x277, 0.0f);
    }
    ovl0_func_800f68bc(arg0);
    return 0;
}

void ovl0_func_800f68bc(f32 arg0) {
    extern f32 ovl0_func_800b916c();

    f32 temp_f0;

    if (ovl0_D_800fecb4 != 0) {
        if (ovl0_func_800b916c("train_4_cargo") < 17.0f) {
            if (ovl0_D_800fecb0 == 0) {
                ovl0_D_800fecb0 = 1;
                ovl0_func_800b962c(s_musicrng, 1);
            }
            ovl0_D_800fecb8 = 5.0f;
            return;
        }
        if (ovl0_D_800fecb0 != 0) {
            temp_f0 = ovl0_D_800fecb8 - arg0;
            ovl0_D_800fecb8 = temp_f0;
            if (temp_f0 <= 0.0f) {
                ovl0_D_800fecb0 = 0;
                ovl0_func_800b962c(s_musicrng, 0);
            }
        }
    }
}

s32 ovl0_func_800f697c(void) {
    extern s32 ovl0_func_800b8f2c();

    ovl0_D_800feca0 = 0;
    ovl0_D_800feca4 = 0;
    ovl0_D_800feca8 = 0;
    ovl0_D_800fecac = 0;
    ovl0_D_800fecb0 = 0;
    ovl0_D_800fecb4 = 0;
    ovl0_D_800fecb8 = 0.0f;
    ovl0_func_800b90fc(&ovl0_func_800f6ab8, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6ad4, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6af0, 0xE, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6b0c, 0, 0, 5, 2);
    ovl0_func_800b8f2c(1, 1);
    ovl0_func_800f6b5c();
    return 0;
}

s32 ovl0_func_800f6a54(void) {
    ovl0_D_800fecb8 = 0.0f;
    ovl0_D_800fecb0 = 0;
    ovl0_func_800b9648(s_musicrng, 0);
    return 0;
}

s32 ovl0_func_800f6a8c(void) {
    extern s32 ovl0_func_800b8ee8();

    ovl0_func_800b907c(6 - ovl0_func_800b8ee8(6));
    return 0;
}

void ovl0_func_800f6ab8(void) {
    ovl0_func_800b95c4(0x107);
}

void ovl0_func_800f6ad4(void) {
    ovl0_func_800b95c4(0xCC);
}

void ovl0_func_800f6af0(void) {
    ovl0_func_800b95c4(0xE4);
}

void ovl0_func_800f6b0c(void) {
    ovl0_func_800b95e8(0x26C, 0.0f);
    ovl0_func_800b95e8(0x15C, 0.0f);
    ovl0_func_800b9244("train_1_engine", 0.5f, 0, 5.0f);
}

void ovl0_func_800f6b5c(void) {
    ovl0_D_800fecb0 = 0;
    ovl0_D_800fecb4 = 0;
}
