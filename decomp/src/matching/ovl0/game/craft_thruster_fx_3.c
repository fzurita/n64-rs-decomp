/* Merged Pure-C TU: ovl0/game/craft_thruster_fx_3 (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fd2a0;
extern s32 ovl0_D_800fec30;
extern s32 ovl0_D_800fec34;
extern s32 ovl0_func_800b90fc();
extern void ovl0_func_800b962c(void *, s32);
extern s32 ovl0_func_800b907c();
extern s32 ovl0_func_800b8e68(s32);
extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
void ovl0_func_800f3698(void);
void ovl0_func_800f36b8(void);
void ovl0_func_800f36f4(void);
void ovl0_func_800f3714(void);
void ovl0_func_800f3734(void);
void ovl0_func_800f3758(void);
void ovl0_func_800f3778(void);

s32 ovl0_func_800f3560(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_D_800fec30 = 0;
    ovl0_D_800fec34 = 0;
    ovl0_D_800fd2a0 = 1;
    ovl0_func_800b95e8(0x2F, 2.0f);
    ovl0_func_800b95e8(0x100, 0.0f);
    ovl0_func_800b90fc(&ovl0_func_800f3698, 0, 0, 0xD, 2);
    ovl0_func_800b90fc(&ovl0_func_800f3758, 0, 0, 0xD, 3);
    ovl0_func_800b90fc(&ovl0_func_800f36b8, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f36f4, 0, 0, 0xA, 1);
    ovl0_func_800b90fc(&ovl0_func_800f3714, 0, 0, 0x32, 1);
    ovl0_func_800b90fc(&ovl0_func_800f3734, 5, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f3778, 0xE, 1, 0, 0);
    ovl0_D_800fec30 = 0;
    ovl0_D_800fec34 = 0;
    return 0;
}

void ovl0_func_800f3698(void) {
    extern f32 ovl0_func_800b95e8();

    ovl0_func_800b95e8(0xB, 0);
}

void ovl0_func_800f36b8(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x4C, 0.0f);
    ovl0_func_800b95e8(0x29C, 3.0f);
    ovl0_func_800b962c("MUSICRNG_ConvoyStart", 0);
}

void ovl0_func_800f36f4(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x21C, 1.0f);
}

void ovl0_func_800f3714(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x4D, 0.5f);
}

void ovl0_func_800f3734(void) {
    extern f32 ovl0_func_800b95e8();

    ovl0_func_800b95e8(0x1F8, 0x3E99999A);
}

void ovl0_func_800f3758(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x22C, 0.5f);
}

void ovl0_func_800f3778(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x21C, 0.0f);
    ovl0_func_800b95e8(0x4D, 2.0f);
}

s32 ovl0_func_800f37a4(void) {
    return 0;
}

s32 ovl0_func_800f37ac(void) {
    extern s32 ovl0_func_800b8ee8();

    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = ovl0_func_800b8ee8(0x28);
    temp_s1 = ovl0_func_800b8ee8(0xD);
    ovl0_func_800b907c(0x13 - (temp_s0 + temp_s1 + ovl0_func_800b8ee8(0x29)));
    return 0;
}

s32 ovl0_func_800f3808(void) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b95e8(s32, f32);

    s32 temp_v0;

    if (ovl0_D_800fec30 == 0) {
        if (ovl0_func_800b8ee8(0xD) >= 5) {
            ovl0_func_800b9004();
            ovl0_func_800b95e8(0x50, 1.0f);
            ovl0_D_800fec30 = 1;
        }
        temp_v0 = ovl0_func_800b8e68(6);
        if (temp_v0 == 1) {
            ovl0_D_800fec30 = temp_v0;
            ovl0_func_800b9038();
            ovl0_func_800b8f7c(1);
        }
    }
    return 0;
}
