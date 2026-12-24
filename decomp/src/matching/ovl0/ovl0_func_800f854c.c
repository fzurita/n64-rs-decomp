/* @rodata_f32 0x40c00000=ovl0_D_8009ab88 */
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
extern void ovl0_func_800b962c(const char *, s32);
extern const char ovl0_D_8009ab70[];
extern s32 ovl0_D_800fece0;
extern s32 ovl0_D_800fece4;
extern s32 ovl0_D_800fece8;
extern s32 ovl0_D_800fecec;
extern f32 ovl0_D_800fecf0;
void ovl0_func_800f854c(f32 arg0) {
    if (ovl0_D_800fece0 == 0 && ovl0_func_800b8e68(1) == 1) {
        if (ovl0_func_800b8e68(0x64) == 0 || ovl0_func_800b8e68(0x7D) == 1) {
            ovl0_D_800fece8 = 0;
            ovl0_D_800fece0 = 1;
            if (ovl0_D_800fecec != 2) {
                ovl0_D_800fecec = 0;
                ovl0_func_800b962c(ovl0_D_8009ab70, 0);
            }
        }
    }
    if (ovl0_D_800fece4 == 1) {
        ovl0_D_800fece4 = 2;
        ovl0_D_800fece8 = 1;
        if (ovl0_D_800fecec != 2) {
            ovl0_D_800fecec = 1;
            ovl0_func_800b962c(ovl0_D_8009ab70, 1);
        }
    }
    if (ovl0_func_800b8e68(0x7C) == 0 && ovl0_func_800b8e68(0x7D) == 1) {
        if (ovl0_func_800b8e68(0x6F) != 0) {
            if (ovl0_D_800fecec != 2) {
                ovl0_D_800fecec = 2;
                ovl0_func_800b962c(ovl0_D_8009ab70, 2);
            }
            ovl0_D_800fecf0 = 6.0f;
            return;
        }
        if (ovl0_D_800fecec == 2) {
            ovl0_D_800fecf0 -= arg0;
            if (ovl0_D_800fecf0 <= 0.0f) {
                ovl0_D_800fecec = ovl0_D_800fece8;
                ovl0_func_800b962c(ovl0_D_8009ab70, ovl0_D_800fece8);
            }
        }
    } else if (ovl0_D_800fecec == 2) {
        ovl0_D_800fecec = ovl0_D_800fece8;
        ovl0_func_800b962c(ovl0_D_8009ab70, ovl0_D_800fece8);
    }
}
