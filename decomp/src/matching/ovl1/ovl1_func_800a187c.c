/* @rodata_f32 0x3e99999a=ovl1_D_800969f0 0x3f800000=ovl1_D_800969f4 */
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

extern u8 func_80079d10(s32);
extern u8 ovl1_D_800bee1b;
extern u8 ovl1_D_800bee1c;
extern s8 ovl1_D_800bee20;
extern f32 ovl1_D_800bee64;
extern f32 ovl1_D_800bee70;
extern s32 ovl1_D_800bf30c;

void ovl1_func_800a187c(void) {
    if ((ovl1_D_800bee1c != 0) && func_80079d10(ovl1_D_800bf30c)) {
        ovl1_D_800bee20 = 1;
        ovl1_D_800bee1c = 0;
    }
    if (ovl1_D_800bee20 == -1) {
        if (ovl1_D_800bee64 <= 0.3f) {
            ovl1_D_800bee64 = 0.3f;
            ovl1_D_800bee20 = 0;
        } else {
            ovl1_D_800bee64 -= ovl1_D_800bee70;
            if (ovl1_D_800bee64 <= 0.0f) {
                ovl1_D_800bee64 = 0.0f;
            }
        }
    } else if (ovl1_D_800bee20 == 1) {
        if (ovl1_D_800bee64 >= 1.0f) {
            ovl1_D_800bee64 = 1.0f;
            ovl1_D_800bee20 = 0;
            ovl1_D_800bee1b = 0;
        } else {
            ovl1_D_800bee64 += ovl1_D_800bee70;
            if (ovl1_D_800bee64 >= 1.0f) {
                ovl1_D_800bee64 = 1.0f;
            }
        }
    }
}
