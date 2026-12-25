/* Merged Pure-C TU: ovl0/levels/bonus3 (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_8009ad50;
extern s32 ovl0_D_8009ad60;
extern s32 ovl0_D_8009ad6c;
extern s32 ovl0_D_800fedd4;
extern s32 ovl0_D_800feddc;
extern s32 ovl0_D_800fedd0;
extern s32 ovl0_D_800fedd8;
extern s32 ovl0_D_8009ad80;
extern s32 ovl0_D_8009ad90;
extern s32 ovl0_D_8009ada4;
extern s32 ovl0_D_8009adbc;
extern s32 ovl0_D_8009add0;
extern s32 ovl0_D_8009ade8;

extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b9004(void);
extern s32 ovl0_func_800b9038(void);
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b942c(void *);
extern s32 ovl0_func_800b8c60();
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b8e0c(s32, u8);
extern f32 ovl0_func_800b937c(void *, void *);
extern void ovl0_func_800b962c(void *, s32);
void ovl0_func_800facbc(void);
void ovl0_func_800face0(void);
void ovl0_func_800fadf8(void);
void ovl0_func_800fae1c(void);
void ovl0_func_800faed4(void);
void ovl0_func_800faf14(void);
void ovl0_func_800faf74(void);
void ovl0_func_800fafa0(void);
void ovl0_func_800fafcc(void);

s32 ovl0_func_800fab50(void) {
    extern s32 ovl0_func_800b8ee8(s32);
    extern s32 ovl0_func_800b8f7c(s32);
    extern s32 ovl0_func_800b9150(void *);
    extern s32 ovl0_func_800b95e8(s32, f32);
    extern void ovl0_func_800b9664(s32);

    s32 temp_v0;

    if ((ovl0_func_800b942c(&ovl0_D_8009ad50) < 0x41) && (ovl0_D_800fedd4 == 0)) {
        ovl0_func_800b9004();
        ovl0_D_800fedd4 = 1;
        ovl0_func_800b9150(&ovl0_D_8009ad60);
        ovl0_func_800b95e8(0x11, 0.0f);
        ovl0_func_800b95e8(6, 0.0f);
        ovl0_func_800b9130(&ovl0_func_800facbc, 5.0f);
    }
    temp_v0 = ovl0_func_800b8e68(7);
    if ((temp_v0 == 1) && (ovl0_D_800fedd4 == 0)) {
        ovl0_func_800b9004();
        ovl0_D_800fedd4 = temp_v0;
        ovl0_func_800b9150(&ovl0_D_8009ad60);
        ovl0_func_800b95e8(0x11, 0.0f);
        ovl0_func_800b95e8(6, 0.0f);
        ovl0_func_800b9130(&ovl0_func_800face0, 5.0f);
    }
    if ((ovl0_func_800b8ee8(4) == 8) && (ovl0_D_800feddc == 0)) {
        ovl0_func_800b9038();
        ovl0_func_800b9150(&ovl0_D_8009ad6c);
        ovl0_func_800b95e8(0x2BE, 0.0f);
        ovl0_func_800b95e8(0x2BF, 1.0f);
        ovl0_func_800b8f7c(3);
        ovl0_func_800b9664(7);
        ovl0_D_800feddc = 1;
    }
    return 0;
}

void ovl0_func_800facbc(void) {
    ovl0_func_800b8c60(&ovl0_D_8009ad50, 0x42);
}

void ovl0_func_800face0(void) {
    ovl0_func_800b8c60(&ovl0_D_8009ad50, 0x321);
}

s32 ovl0_func_800fad04(void) {
    extern f32 ovl0_func_800b95e8();

    ovl0_D_800fedd4 = 0;
    ovl0_D_800fedd8 = 0;
    ovl0_D_800feddc = 0;
    ovl0_D_800fedd0 = 0;
    ovl0_func_800b90fc(&ovl0_func_800fadf8, 0, 0, 2, 3);
    ovl0_func_800b90fc(&ovl0_func_800faf74, 0, 0, 3, 4);
    ovl0_func_800b90fc(&ovl0_func_800faed4, 0, 0, 3, 6);
    ovl0_func_800b90fc(&ovl0_func_800fafcc, 6, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fafa0, 0, 0, 4, 4);
    ovl0_func_800b95e8(0x2BC, 0);
    return 0;
}

s32 ovl0_func_800fade8(void) {
    return 0;
}

s32 ovl0_func_800fadf0(void) {
    return 0;
}

void ovl0_func_800fadf8(void) {
    ovl0_func_800b9130(&ovl0_func_800fae1c, 3.0f);
}

void ovl0_func_800fae1c(void) {
    extern s32 ovl0_func_800b8f7c(s32);
    extern s32 ovl0_func_800b9150(void *);
    extern f32 ovl0_func_800b95e8(s32, f32);
    extern void ovl0_func_800b9664(s32);

    ovl0_func_800b9150(&ovl0_D_8009ad80);
    ovl0_func_800b95e8(0x126, 1.5f);
    ovl0_func_800b95e8(0x127, 0.0f);
    ovl0_func_800b95e8(0x137, 2.0f);
    ovl0_func_800b8f7c(2);
    ovl0_func_800b937c(&ovl0_D_8009ad90, &ovl0_D_8009ada4);
    ovl0_func_800b937c(&ovl0_D_8009adbc, &ovl0_D_8009ada4);
    ovl0_D_800fedd8 = 1;
    ovl0_func_800b8e0c(0x78, 1);
    ovl0_D_800fedd0 = 2;
    ovl0_func_800b962c(&ovl0_D_8009add0, 2);
    ovl0_func_800b9664(4);
}

void ovl0_func_800faed4(void) {
    ovl0_func_800b9130(&ovl0_func_800faf14, 5.0f);
    ovl0_D_800fedd0 = 1;
    ovl0_func_800b962c(&ovl0_D_8009add0, 1);
}

void ovl0_func_800faf14(void) {
    extern s32 ovl0_func_800b8f7c();
    extern s32 ovl0_func_800b9150();
    extern s32 ovl0_func_800b95e8(s32, f32);
    extern void ovl0_func_800b9664();

    ovl0_func_800b9150(&ovl0_D_8009ade8);
    ovl0_func_800b95e8(0x2BD, 1.0f);
    ovl0_func_800b95e8(0x11A, 0.0f);
    ovl0_func_800b95e8(0x11B, 0.0f);
    ovl0_func_800b8f7c(1);
    ovl0_func_800b9664(3);
}

void ovl0_func_800faf74(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x21C, 0.5f);
    ovl0_func_800b95e8(0x13E, 0.0f);
}

void ovl0_func_800fafa0(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x230, 0.5f);
    ovl0_func_800b95e8(0x13A, 0.0f);
}

void ovl0_func_800fafcc(void) {
    extern s32 ovl0_func_800b8ee8();
    extern f32 ovl0_func_800b95e8();

    if ((ovl0_D_800fedd8 == 0) && (ovl0_func_800b8ee8(3) == 6)) {
        ovl0_D_800fedd8 = 1;
        ovl0_func_800b95e8(0x226, 0);
    }
}
