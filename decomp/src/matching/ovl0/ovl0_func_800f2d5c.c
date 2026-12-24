/* @rodata_f32 0x41e80000=ovl0_D_8009a814 0x42000000=ovl0_D_8009a818 0x40c00000=ovl0_D_8009a81c,ovl0_D_8009a820 */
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

extern s32 ovl0_func_800b8c60(const char *, s32);
extern s32 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern void ovl0_func_800b8f2c(s32, s32);
extern void ovl0_func_800b8f7c(s32);
extern f32 ovl0_func_800b8fac(s32);
extern f32 ovl0_func_800b8fc8(s32, f32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b9150(const char *);
extern f32 ovl0_func_800b916c(const char *);
extern s32 ovl0_func_800b942c(const char *);
extern void ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664(s32);
extern const char ovl0_D_8009a7f4[];
extern const char ovl0_D_8009a800[];
extern s32 ovl0_D_800fd280;
extern s32 ovl0_D_800fd284;
extern s32 ovl0_D_800fd288;
extern s32 ovl0_D_800fd28c;
extern s32 ovl0_D_800fd290;
extern s32 ovl0_D_800fd294;
extern s32 ovl0_D_800fd298;
s32 ovl0_func_800f2d5c(void) {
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
    if (ovl0_func_800b8fac(2) >= 29.0f && ovl0_func_800b916c(ovl0_D_8009a7f4) >= 32.0f && ovl0_func_800b942c(ovl0_D_8009a7f4) > 0) {
        ovl0_func_800b8c60(ovl0_D_8009a7f4, 0x1E);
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
            ovl0_func_800b9150(ovl0_D_8009a800);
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
