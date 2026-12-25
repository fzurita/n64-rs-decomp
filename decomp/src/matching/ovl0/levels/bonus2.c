/* Merged Pure-C TU: ovl0/levels/bonus2 (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern s32 ovl0_func_800b9150();
extern void ovl0_func_800b962c();
extern s32 ovl0_func_800b8ee8();
extern s32 ovl0_func_800b907c();
extern s32 ovl0_func_800b8e0c();
extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b8eb8();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern f32 ovl0_func_800b9218();
void ovl0_func_800fa888(void);
void ovl0_func_800fa90c(void);
void ovl0_func_800fa95c(void);
void ovl0_func_800fa988(void);
void ovl0_func_800fa9b4(void);
void ovl0_func_800fa9e0(void);
void ovl0_func_800faa00(void);
void ovl0_func_800faa38(void);

s32 ovl0_func_800fa780(void) {
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800fa888, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa90c, 0xF, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa95c, 0x10, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa988, 0x11, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa9e0, 0x15, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800faa00, 0x16, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa9b4, 0x17, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800faa38, 0x18, 1, 0, 0);
    return 0;
}

void ovl0_func_800fa888(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b9150("Cam_01");
    ovl0_func_800b95e8(0x8D, 0.0f);
    ovl0_func_800b95e8(0x13D, 0.5f);
    ovl0_func_800b95e8(1, 0.0f);
    ovl0_func_800b95e8(2, 0.0f);
    ovl0_func_800b95e8(3, 0.0f);
    ovl0_func_800b95e8(0x13F, 0.0f);
    ovl0_func_800b962c("MUSICRNG_LevelSettings", 1);
}

void ovl0_func_800fa90c(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x2B4, 0.0f);
    ovl0_func_800b95e8(0x142, 0.0f);
    ovl0_func_800b95e8(0x1E6, 0.0f);
    ovl0_func_800b95e8(0x11A, 0.5f);
}

void ovl0_func_800fa95c(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x93, 0.0f);
    ovl0_func_800b95e8(0x96, 3.5f);
}

void ovl0_func_800fa988(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x1EB, 0.0f);
    ovl0_func_800b95e8(0x1AC, 2.5f);
}

void ovl0_func_800fa9b4(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x246, 0.0f);
    ovl0_func_800b95e8(0x11A, 0.5f);
}

void ovl0_func_800fa9e0(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x22E, 8.0f);
}

void ovl0_func_800faa00(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x1F7, 0.0f);
    ovl0_func_800b95e8(0x1F3, 0.0f);
}

void ovl0_func_800faa38(void) {
    extern f32 ovl0_func_800b95e8(s32, f32);

    ovl0_func_800b95e8(0x219, 8.0f);
}

s32 ovl0_func_800faa58(void) {
    return 0;
}

s32 ovl0_func_800faa60(void) {
    s32 temp_s0;

    temp_s0 = ovl0_func_800b8ee8(0x80);
    ovl0_func_800b907c(-(temp_s0 + ovl0_func_800b8ee8(0x80)));
    return 0;
}

s32 ovl0_func_800faaa0(void) {
    extern s32 ovl0_func_800b95e8(s32, f32);

    if (((f64) ovl0_func_800b9218() < -0.3) && (ovl0_func_800b8e68(0x64) == 0)) {
        ovl0_func_800b8e0c(0x64, 1);
        ovl0_func_800b8eb8(0x65, 1);
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x2B8, 0.0f);
        ovl0_func_800b95e8(0x1F0, 0.0f);
        return 0;
    }
    if (ovl0_func_800b8e68(0xA) == 1) {
        ovl0_func_800b9038();
    }
    return 0;
}
