typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9004(void);
extern s32 ovl0_func_800b9038(void);
extern s32 ovl0_func_800b9130(void *, f32);
extern void ovl0_func_800b95c4(s32);
extern f32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_func_800f57f0();
extern void ovl0_func_800f5810(void);
extern void ovl0_func_800f5834(void);
extern void ovl0_func_800f5858(void);
extern s32 ovl0_D_800fec50;
extern s32 ovl0_D_800fec54;
extern s32 ovl0_D_800fec58;
extern s32 ovl0_D_800fec5c;
extern s32 ovl0_D_800fec60;
extern s32 ovl0_D_800fec64;
extern s32 ovl0_D_800fec68;
extern s32 ovl0_D_800fec6c;
s32 ovl0_func_800f52e0(void) {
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
