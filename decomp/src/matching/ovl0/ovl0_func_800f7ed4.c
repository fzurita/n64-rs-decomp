/* @rodata_f32 0x41800000=ovl0_D_8009ab64 0x41400000=ovl0_D_8009ab68 0x3e99999a=ovl0_D_8009ab6c */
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

extern s32 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8eb8(s32, s32);
extern s32 ovl0_func_800b8ee8(s32);
extern s32 ovl0_func_800b8f14(s32, u8);
extern void ovl0_func_800b8f2c(s32, s32);
extern void ovl0_func_800b8f7c(s32);
extern f32 ovl0_func_800b8fac(s32);
extern f32 ovl0_func_800b8fc8(s32, f32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b9150(const char *);
extern f32 ovl0_func_800b916c(const char *);
extern void ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9610(void);
extern void ovl0_func_800b9664(s32);
extern s32 ovl0_func_800f854c(f32);
extern const char ovl0_D_8009ab14[];
extern const char ovl0_D_8009ab30[];
extern const char ovl0_D_8009ab3c[];
extern const char ovl0_D_8009ab48[];
extern const char ovl0_D_8009ab54[];
extern s32 ovl0_D_800fece4;
extern s32 ovl0_D_800fecf4;
extern s32 ovl0_D_800fecf8;
extern s32 ovl0_D_800fecfc;
extern s32 ovl0_D_800fed00;
extern s32 ovl0_D_800fed04;
extern s32 ovl0_D_800fed08;
extern s32 ovl0_D_800fed0c;
extern s32 ovl0_D_800fed10;
extern s32 ovl0_D_800fed14;
extern s32 ovl0_D_800fed18;
extern s32 ovl0_D_800fed1c;
extern s32 ovl0_D_800fed20;
extern s32 ovl0_D_800fed24;
s32 ovl0_func_800f7ed4(f32 arg0) {
    if (ovl0_func_800b8ee8(0x56) >= 3) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x16B, 1.0f);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x57) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 1.0f);
        ovl0_func_800b95e8(0x55, 0.3f);
        return 0;
    }
    if (ovl0_func_800b8e68(0x16) == 1 && ovl0_D_800fecfc == 1 && ovl0_D_800fecf8 == 1) {
        ovl0_func_800b9038();
        ovl0_func_800b9664(0);
        ovl0_D_800fece4 = 1;
        ovl0_func_800b8f7c(1);
        ovl0_func_800b8f7c(4);
        ovl0_func_800b8f2c(0, 2);
        ovl0_func_800b9150(ovl0_D_8009ab14);
        ovl0_func_800b95e8(0x24A, 1.0f);
        return 0;
    }
    if (ovl0_func_800b8e68(0x7C) == 1 && ovl0_D_800fecfc == 1 && ovl0_D_800fecf4 == 1) {
        ovl0_func_800b9038();
        ovl0_func_800b8f2c(0, 2);
        ovl0_func_800b8f7c(2);
        ovl0_func_800b95e8(0x21E, 1.0f);
        return 0;
    }
    if (ovl0_func_800b8e68(0x16) == 1 && ovl0_func_800b8e68(0x46) == 0) {
        ovl0_func_800b8e0c(0x46, 1);
        ovl0_func_800b8e0c(0x57, 1);
        ovl0_func_800b8e0c(0x58, 1);
        ovl0_func_800b8e0c(0x59, 1);
    }
    if (ovl0_func_800b8e68(0x3D) == 0) {
        ovl0_func_800b8e0c(0x3E, 0);
    }
    if (ovl0_func_800b8e68(0x7B) == 1 && ovl0_D_800fed1c == 0) {
        ovl0_D_800fed1c = 1;
        ovl0_func_800b8f14(0, 1);
    }
    if (ovl0_func_800b8e68(0x7D) == 1 && ovl0_D_800fed20 == 0) {
        ovl0_D_800fed20 = 1;
        ovl0_func_800b8f14(1, 1);
    }
    if (ovl0_func_800b916c(ovl0_D_8009ab30) <= 16.0f || ovl0_func_800b916c(ovl0_D_8009ab3c) <= 16.0f || ovl0_func_800b916c(ovl0_D_8009ab48) <= 16.0f) {
        if (ovl0_D_800fed18 == 0) {
            ovl0_D_800fed18 = 1;
            ovl0_func_800b8f7c(1);
        }
    }
    if (ovl0_D_800fed24 == 1) {
        if (ovl0_func_800b8fac(7) >= 12.0f) {
            ovl0_D_800fed24 = 0;
        }
    }
    if (ovl0_D_800fed24 == 0) {
        if (ovl0_func_800b8e68(0x16) == 1 && ovl0_D_800fecfc == 0) {
            ovl0_D_800fecfc = 1;
            ovl0_D_800fecf4 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b9664(0);
            ovl0_D_800fece4 = 1;
            ovl0_func_800b8f7c(1);
            ovl0_func_800b8f7c(4);
            ovl0_func_800b8f2c(0, 2);
            ovl0_func_800b9150(ovl0_D_8009ab14);
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x24A, 1.0f);
            ovl0_func_800b95e8(0x16C, 0.3f);
            ovl0_func_800b8e0c(0x74, 1);
            return 0;
        }
        if (ovl0_func_800b8e68(0x7C) == 1 && ovl0_D_800fecfc == 0) {
            ovl0_D_800fecf8 = 1;
            ovl0_D_800fecfc = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8f2c(0, 2);
            ovl0_func_800b8f7c(2);
            ovl0_func_800b8fc8(7, 9.0f);
            ovl0_func_800b95e8(0x21E, 1.0f);
            return 0;
        }
        if (ovl0_func_800b8e68(0x7D) == 1 && ovl0_D_800fed00 == 0) {
            ovl0_D_800fed00 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b9664(3);
            ovl0_func_800b8fc8(7, 9.0f);
            ovl0_func_800b9150(ovl0_D_8009ab54);
            ovl0_func_800b9610();
            ovl0_func_800b95e8(0x21D, 1.0f);
            return 0;
        }
        if (ovl0_D_800fed04 == 0) {
            ovl0_D_800fed04 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8fc8(7, 6.0f);
            ovl0_func_800b95e8(0x108, 0.3f);
            ovl0_func_800b95e8(0x42, 0.3f);
            ovl0_func_800b95e8(0x9B, 0.3f);
            ovl0_func_800b95e8(0x25D, 0.3f);
            ovl0_func_800b95e8(0x2D, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8e68(1) == 0 && ovl0_func_800b8e68(2) == 1 && ovl0_D_800fed08 == 0) {
            ovl0_D_800fed08 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8f7c(1);
            ovl0_func_800b8fc8(7, 3.0f);
            ovl0_func_800b95e8(0x169, 1.0f);
            return 0;
        }
        if (ovl0_func_800b8e68(1) == 1 && ovl0_D_800fed0c == 0) {
            ovl0_D_800fed0c = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8f7c(3);
            ovl0_func_800b8fc8(7, 8.0f);
            ovl0_func_800b95e8(0x248, 0.5f);
            ovl0_func_800b8eb8(0x2C, 2);
            return 0;
        }
        if (ovl0_func_800b8ee8(0x2C) == 2 && ovl0_D_800fed10 == 0) {
            ovl0_D_800fed10 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8fc8(7, 7.0f);
            ovl0_func_800b95e8(0x16A, 0.0f);
            return 0;
        }
        if (ovl0_D_800fed08 == 1 && ovl0_D_800fed14 == 0) {
            ovl0_D_800fed14 = 1;
            ovl0_D_800fed24 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x92, 7.0f);
            ovl0_func_800b95e8(0x247, 1.0f);
            return 0;
        }
    }
    ovl0_func_800f854c(arg0);
    return 0;
}
