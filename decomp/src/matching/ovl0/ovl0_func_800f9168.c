/* @rodata_f32 0x40c00000=ovl0_D_8009ac80 0x3e99999a=ovl0_D_8009ac84 */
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
extern s32 ovl0_func_800b8ee8(s32);
extern void ovl0_func_800b8f7c(s32);
extern f32 ovl0_func_800b8fac(s32);
extern f32 ovl0_func_800b8fc8(s32, f32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b9150(const char *);
extern s32 ovl0_func_800b942c(const char *);
extern void ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b962c(const char *, s32);
extern void ovl0_func_800b9664(s32);
extern const char ovl0_D_8009ac44[];
extern const char ovl0_D_8009ac58[];
extern const char ovl0_D_8009ac70[];
extern s32 ovl0_D_800fed50;
extern s32 ovl0_D_800fed54;
extern s32 ovl0_D_800fed58;
extern s32 ovl0_D_800fed5c;
extern s32 ovl0_D_800fed60;
extern s32 ovl0_D_800fed64;
extern s32 ovl0_D_800fed68;
extern s32 ovl0_D_800fed6c;
extern s32 ovl0_D_800fed70;
extern s32 ovl0_D_800fed74;
extern s32 ovl0_D_800fed78;
extern s32 ovl0_D_800fed7c;
extern s32 ovl0_D_800fed80;
extern s32 ovl0_D_800fed84;
extern s32 ovl0_D_800fed88;
s32 ovl0_func_800f9168(void) {
    if (ovl0_func_800b8ee8(0x1F) >= 5) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x17C, 0.3f);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x1E) >= 0xD) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x17D, 0.3f);
        return 0;
    }
    if (ovl0_func_800b8e68(0x66) == 1) {
        ovl0_func_800b8f7c(4);
        ovl0_func_800b9038();
        ovl0_func_800b95e8(0x1E1, 0.3f);
        return 0;
    }
    if (ovl0_func_800b8ee8(0xA) >= 0x1A && ovl0_func_800b8ee8(0x1D) >= 0xE && ovl0_D_800fed88 == 0) {
        ovl0_D_800fed88 = 1;
        ovl0_func_800b8f7c(3);
    }
    if (ovl0_func_800b8ee8(0xA) >= 0x1A && ovl0_func_800b8e68(0x1A) == 0) {
        ovl0_func_800b8e0c(0x1A, 1);
    }
    if (ovl0_func_800b8e68(0x1A) == 1) {
        if (ovl0_func_800b8e68(0x6C) == 1 && ovl0_func_800b8e68(0x33) == 0) {
            ovl0_func_800b8e0c(0x33, 1);
        }
        if (ovl0_func_800b8e68(0xD) == 1 && ovl0_func_800b8e68(0x34) == 0) {
            ovl0_func_800b8e0c(0x34, 1);
        }
        if (ovl0_func_800b8e68(0x10) == 1 && ovl0_func_800b8e68(0x35) == 0) {
            ovl0_func_800b8e0c(0x35, 1);
        }
        if (ovl0_func_800b8e68(0x13) == 1 && ovl0_func_800b8e68(0x36) == 0) {
            ovl0_func_800b8e0c(0x36, 1);
        }
    }
    if (ovl0_func_800b8e68(1) == 1 && ovl0_func_800b8e68(2) == 1 && ovl0_func_800b8e68(0x43) == 0) {
        ovl0_func_800b8e0c(0x43, 1);
    }
    if (ovl0_func_800b8e68(3) == 1 && ovl0_func_800b8e68(0x55) == 1 && ovl0_func_800b8e68(0x44) == 0) {
        ovl0_func_800b8e0c(0x44, 1);
    }
    if (ovl0_func_800b8e68(4) == 1 && ovl0_func_800b8e68(0x45) == 0) {
        ovl0_func_800b8e0c(0x45, 1);
    }
    if (ovl0_func_800b8ee8(4) == 2 && ovl0_func_800b8e68(0x46) == 0) {
        ovl0_func_800b8e0c(0x46, 1);
    }
    if (ovl0_func_800b8ee8(5) == 2 && ovl0_func_800b8e68(0x47) == 0) {
        ovl0_func_800b8e0c(0x47, 1);
    }
    if (ovl0_func_800b8ee8(6) == 1 && ovl0_func_800b8e68(0x48) == 0) {
        ovl0_func_800b8e0c(0x48, 1);
    }
    if (ovl0_func_800b8ee8(7) == 5 && ovl0_func_800b8e68(0x49) == 0) {
        ovl0_func_800b8e0c(0x49, 1);
    }
    if (ovl0_func_800b8ee8(8) == 1 && ovl0_func_800b8e68(0x4A) == 0) {
        ovl0_func_800b8e0c(0x4A, 1);
    }
    if (ovl0_func_800b8ee8(9) == 1 && ovl0_func_800b8e68(0x4B) == 0) {
        ovl0_func_800b8e0c(0x4B, 1);
    }
    if (ovl0_func_800b8ee8(0xB) == 6 && ovl0_func_800b8e68(0x4C) == 0) {
        ovl0_func_800b8e0c(0x4C, 1);
    }
    if (ovl0_func_800b8ee8(0xC) == 2 && ovl0_func_800b8e68(0x4D) == 0) {
        ovl0_func_800b8e0c(0x4D, 1);
    }
    if (ovl0_func_800b8ee8(0xD) == 1 && ovl0_func_800b8e68(0x4E) == 0) {
        ovl0_func_800b8e0c(0x4E, 1);
    }
    if (ovl0_func_800b8ee8(0xE) == 3 && ovl0_func_800b8e68(0x4F) == 0) {
        ovl0_func_800b8e0c(0x4F, 1);
    }
    if (ovl0_D_800fed50 == 1 && ovl0_func_800b8fac(7) >= 6.0f) {
        ovl0_D_800fed50 = 0;
    }
    if (ovl0_D_800fed50 == 0) {
        if (ovl0_D_800fed54 == 0) {
            ovl0_D_800fed54 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 4.0f);
            ovl0_func_800b95e8(0x100, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8e68(0xF) == 1 && ovl0_D_800fed58 == 0) {
            ovl0_D_800fed58 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 3.0f);
            ovl0_func_800b95e8(0x29B, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8ee8(0x1E) == 2 && ovl0_D_800fed5c == 0) {
            ovl0_D_800fed5c = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x2AA, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8ee8(0x1E) == 7 && ovl0_D_800fed60 == 0) {
            ovl0_D_800fed60 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x2A9, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8ee8(0x1E) == 0xA && ovl0_D_800fed64 == 0) {
            ovl0_D_800fed64 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x2A8, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8ee8(0x1F) >= 2 && ovl0_D_800fed68 == 0) {
            ovl0_D_800fed68 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x179, 0.3f);
            return 0;
        }
        if (ovl0_func_800b8ee8(0xA) >= 0x1A && ovl0_func_800b8ee8(0x1D) >= 0xE && ovl0_func_800b8ee8(0x14) >= 4 && ovl0_func_800b8e68(0x65) == 0 && ovl0_D_800fed6c == 0) {
            ovl0_D_800fed6c = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8f7c(1);
            ovl0_func_800b8f7c(2);
            ovl0_func_800b8e0c(0x65, 1);
            ovl0_func_800b9150(ovl0_D_8009ac44);
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1D7, 0.3f);
            ovl0_func_800b9664(4);
            ovl0_func_800b962c(ovl0_D_8009ac58, 1);
            return 0;
        }
        if (ovl0_func_800b8e68(0x65) == 1 && ovl0_D_800fed70 == 0) {
            ovl0_D_800fed70 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x17A, 0.3f);
            ovl0_func_800b95e8(0x1D8, 0.3f);
            return 0;
        }
        if (ovl0_func_800b942c(ovl0_D_8009ac70) < 0x3EA && ovl0_D_800fed74 == 0) {
            ovl0_D_800fed74 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1D9, 0.3f);
            return 0;
        }
        if (ovl0_func_800b942c(ovl0_D_8009ac70) < 0x322 && ovl0_D_800fed78 == 0) {
            ovl0_D_800fed78 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1DA, 0.3f);
            return 0;
        }
        if (ovl0_func_800b942c(ovl0_D_8009ac70) < 0x25A && ovl0_D_800fed7c == 0) {
            ovl0_D_800fed7c = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1DC, 0.3f);
            return 0;
        }
        if (ovl0_func_800b942c(ovl0_D_8009ac70) < 0x192 && ovl0_D_800fed80 == 0) {
            ovl0_D_800fed80 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1DE, 0.3f);
            return 0;
        }
        if (ovl0_func_800b942c(ovl0_D_8009ac70) < 0xCA && ovl0_D_800fed84 == 0) {
            ovl0_D_800fed84 = 1;
            ovl0_D_800fed50 = 1;
            ovl0_func_800b8fc8(7, 0.0f);
            ovl0_func_800b95e8(0x1DD, 0.3f);
            return 0;
        }
    }
    return 0;
}
