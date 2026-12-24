/* @rodata_f32 0x41f00000=ovl0_D_8009acd4 0x40c00000=ovl0_D_8009acd8 */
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

extern s32 ovl0_func_800b8ee8(s32);
extern f32 ovl0_func_800b916c(const char *);
extern s32 ovl0_func_800b962c(const char *, s32);
extern const char ovl0_D_8009ac90[];
extern const char ovl0_D_8009aca4[];
extern const char ovl0_D_8009acb0[];
extern const char ovl0_D_8009acbc[];
extern s32 ovl0_D_800fed90;
extern f32 ovl0_D_800fed94;
void ovl0_func_800f9e50(f32 arg0) {
    f32 d;
    if (ovl0_func_800b8ee8(0x78) == 0) {
        d = ovl0_func_800b916c(ovl0_D_8009ac90);
    } else if (ovl0_func_800b8ee8(0x79) == 0) {
        d = ovl0_func_800b916c(ovl0_D_8009aca4);
    } else if (ovl0_func_800b8ee8(0x7A) == 0) {
        d = ovl0_func_800b916c(ovl0_D_8009acb0);
    } else {
        if (ovl0_D_800fed90 != 2) {
            ovl0_D_800fed90 = 2;
            ovl0_func_800b962c(ovl0_D_8009acbc, 2);
        }
        return;
    }
    if (d < 30.0f) {
        if (ovl0_D_800fed90 != 1) {
            ovl0_D_800fed90 = 1;
            ovl0_func_800b962c(ovl0_D_8009acbc, 1);
        }
        ovl0_D_800fed94 = 6.0f;
    } else if (ovl0_D_800fed90 == 1) {
        ovl0_D_800fed94 -= arg0;
        if (ovl0_D_800fed94 <= 0.0f) {
            ovl0_D_800fed90 = 0;
            ovl0_func_800b962c(ovl0_D_8009acbc, 0);
        }
    }
}
