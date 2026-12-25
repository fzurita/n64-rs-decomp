/* Merged Pure-C TU: ovl0/levels/gerrardv (21 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_800fec50;
extern s32 ovl0_D_800fec54;
extern s32 ovl0_D_800fec58;
extern s32 ovl0_D_800fec5c;
extern s32 ovl0_D_800fec60;
extern s32 ovl0_D_800fec64;
extern s32 ovl0_D_800fec68;
extern s32 ovl0_D_800fec6c;
extern s32 ovl0_D_8009a960;
extern s32 ovl0_D_8009a96c;
extern s32 ovl0_D_8009a978;
extern s32 ovl0_D_8009a98c;
extern s32 ovl0_D_8009a998;
extern s32 ovl0_D_8009a9a4;
extern s32 ovl0_D_8009a9b4;

extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9004(void);
extern s32 ovl0_func_800b9038(void);
extern s32 ovl0_func_800b8e0c(s32, u8);
extern s32 ovl0_func_800b9150(void *);
extern void ovl0_func_800b9664(s32);
extern f32 ovl0_func_800b937c();
extern s32 ovl0_func_800b8c60();
extern s32 ovl0_func_800b907c();
void ovl0_func_800f5554(void);
void ovl0_func_800f5570(void);
void ovl0_func_800f55c0(void);
void ovl0_func_800f5610(void);
void ovl0_func_800f5630(void);
void ovl0_func_800f5650(void);
void ovl0_func_800f5670(void);
void ovl0_func_800f56f4(void);
void ovl0_func_800f5748(void);
void ovl0_func_800f577c(void);
void ovl0_func_800f57b0(void);
void ovl0_func_800f57d0(void);
void ovl0_func_800f57f0(void);
void ovl0_func_800f5800(void);
void ovl0_func_800f5810(void);
void ovl0_func_800f5834(void);
void ovl0_func_800f5858(void);

s32 ovl0_func_800f5140(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_D_800fec50 = 0;
    ovl0_D_800fec54 = 0;
    ovl0_D_800fec58 = 0;
    ovl0_D_800fec5c = 0;
    ovl0_D_800fec60 = 0;
    ovl0_D_800fec64 = 0;
    ovl0_D_800fec68 = 0;
    ovl0_D_800fec6c = 0;
    ovl0_func_800b90fc(&ovl0_func_800f5554, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5650, 0x1E, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f57d0, 2, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5670, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5570, 0, 0, 0xF, 1);
    ovl0_func_800b90fc(&ovl0_func_800f55c0, 0, 0, 0xF, 2);
    ovl0_func_800b90fc(&ovl0_func_800f5610, 0, 0, 0xF, 3);
    ovl0_func_800b90fc(&ovl0_func_800f5630, 0, 0, 0x1D, 2);
    ovl0_func_800b90fc(&ovl0_func_800f577c, 3, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f57b0, 4, 1, 0, 0);
    ovl0_func_800b9130(&ovl0_func_800f5800, 7.0f);
    ovl0_func_800b95e8(0x2A2, 2.0f);
    return 0;
}

s32 ovl0_func_800f52e0(void) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b95c4(s32);
    extern f32 ovl0_func_800b95e8(s32, f32);

    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;

    if (ovl0_func_800b8ee8(0x10) >= 3) {
        ovl0_func_800b9004();
    }
    if (ovl0_func_800b8ee8(0xF) >= 3) {
        ovl0_func_800b9004();
    }
    if ((ovl0_func_800b8ee8(0x1C) > 0) && (ovl0_D_800fec50 == 1)) {
        ovl0_func_800b9038();
        ovl0_func_800b8f7c(1);
        ovl0_func_800b8f7c(2);
    }
    temp_v0 = ovl0_func_800b8e68(0xC);
    if (temp_v0 == 1) {
        temp_v0_2 = ovl0_func_800b8e68(0x20);
        if ((temp_v0_2 == temp_v0) && (ovl0_D_800fec54 == 0)) {
            ovl0_D_800fec54 = temp_v0_2;
            ovl0_func_800b95e8(0x31, 2.0f);
            ovl0_func_800b95e8(0x143, 0.5f);
        }
    }
    if ((ovl0_func_800b8ee8(0x1D) >= 3) && (ovl0_func_800b8ee8(0x1E) >= 3) && (ovl0_D_800fec58 == 0)) {
        ovl0_D_800fec58 = 1;
        ovl0_func_800b95c4(7);
    }
    temp_v0_3 = ovl0_func_800b8e68(0x1A);
    if ((temp_v0_3 == 1) && (ovl0_D_800fec64 == 0)) {
        ovl0_D_800fec64 = temp_v0_3;
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0xC);
    }
    if (ovl0_func_800b8e68(0xC) == 0) {
        temp_v0_4 = ovl0_func_800b8ee8(0x1F);
        if ((temp_v0_4 == 1) && (ovl0_D_800fec5c == temp_v0_4)) {
            ovl0_func_800b95e8(0xB, 1.0f);
            ovl0_func_800b9130(&ovl0_func_800f57f0, 5.0f);
            ovl0_D_800fec5c = 0;
        }
    }
    if ((ovl0_func_800b8e68(0xC) == 0) && (ovl0_func_800b8ee8(0x1F) == 2) && (ovl0_D_800fec60 == 1)) {
        ovl0_D_800fec60 = 0;
        ovl0_func_800b9130(&ovl0_func_800f5810, 2.0f);
    }
    if ((ovl0_func_800b8e68(0xC) == 0) && (ovl0_func_800b8ee8(0x1F) == 3) && (ovl0_D_800fec68 == 0)) {
        ovl0_D_800fec68 = 1;
        ovl0_func_800b9130(&ovl0_func_800f5834, 2.0f);
    }
    if ((ovl0_func_800b8e68(0xC) == 0) && (ovl0_func_800b8ee8(0x1F) == 5) && (ovl0_D_800fec6c == 0)) {
        ovl0_D_800fec6c = 1;
        ovl0_func_800b9130(&ovl0_func_800f5858, 2.0f);
    }
    return 0;
}

void ovl0_func_800f5554(void) {
    extern void ovl0_func_800b95c4();

    ovl0_func_800b95c4(0xA);
}

void ovl0_func_800f5570(void) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b95e8(s32, f32);

    if (ovl0_func_800b8ee8(0x1E) >= 3) {
        ovl0_func_800b95e8(0xB, 1.0f);
    } else {
        ovl0_func_800b95e8(0xB, 1.0f);
        ovl0_func_800b95e8(0x2A1, 0.0f);
    }
}

void ovl0_func_800f55c0(void) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern void ovl0_func_800b95e8(s32, f32);

    if (ovl0_func_800b8ee8(0x1E) >= 3) {
        ovl0_func_800b95e8(0x33, 0.5f);
    } else {
        ovl0_func_800b95e8(0x33, 0.5f);
        ovl0_func_800b95e8(0x2A1, 0.0f);
    }
}

void ovl0_func_800f5610(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x34, 1.0f);
}

void ovl0_func_800f5630(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x28, 0.75f);
}

void ovl0_func_800f5650(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x27, 1.0f);
}

void ovl0_func_800f5670(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b9150(&ovl0_D_8009a960);
    ovl0_func_800b95e8(0x238, 0.0f);
    ovl0_func_800b95e8(0x30, 0.0f);
    ovl0_func_800b95e8(0x142, 0.0f);
    ovl0_func_800b9130(&ovl0_func_800f56f4, 2.0f);
    ovl0_func_800b9130(&ovl0_func_800f5748, 7.0f);
    ovl0_func_800b9664(3);
    ovl0_func_800b8e0c(0x6F, 1);
}

void ovl0_func_800f56f4(void) {
    ovl0_func_800b937c(&ovl0_D_8009a96c, &ovl0_D_8009a978);
    ovl0_func_800b937c(&ovl0_D_8009a98c, &ovl0_D_8009a978);
    ovl0_func_800b937c(&ovl0_D_8009a998, &ovl0_D_8009a978);
}

void ovl0_func_800f5748(void) {
    ovl0_func_800b8c60(&ovl0_D_8009a9a4, 2);
    ovl0_func_800b8c60(&ovl0_D_8009a9b4, 2);
}

void ovl0_func_800f577c(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_D_800fec50 = 1;
    ovl0_func_800b95e8(0x27, 2.0f);
    ovl0_func_800b8f7c(3);
}

void ovl0_func_800f57b0(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x32, 2.0f);
}

void ovl0_func_800f57d0(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0xFE, 1.0f);
}

void ovl0_func_800f57f0(void) {
    ovl0_D_800fec60 = 1;
}

void ovl0_func_800f5800(void) {
    ovl0_D_800fec5c = 1;
}

void ovl0_func_800f5810(void) {
    ovl0_func_800b8c60(&ovl0_D_8009a96c, 0xD3);
}

void ovl0_func_800f5834(void) {
    ovl0_func_800b8c60(&ovl0_D_8009a98c, 0xD3);
}

void ovl0_func_800f5858(void) {
    ovl0_func_800b8c60(&ovl0_D_8009a998, 0xD3);
}

s32 ovl0_func_800f587c(void) {
    return 0;
}

s32 ovl0_func_800f5884(void) {
    extern s32 ovl0_func_800b8ee8();

    s32 temp_s0;

    temp_s0 = ovl0_func_800b8ee8(0x28);
    ovl0_func_800b907c(6 - (temp_s0 + ovl0_func_800b8ee8(0xF)));
    return 0;
}
