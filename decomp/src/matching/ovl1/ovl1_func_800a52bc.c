/* @rodata_f32 0x437f0000=ovl1_D_80096d74 0x4f000000=ovl1_D_80096d78 */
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

typedef struct FadeSub {
    u8 pad00[0x2F];
    u8 alpha;
} FadeSub;

typedef struct FadeObj {
    u8 pad00[0x0C];
    FadeSub *sub;
} FadeObj;

extern FadeObj *ovl1_D_800bdb9c;
extern u8 ovl1_D_800bdba0;
extern f32 ovl1_D_800bfa54;

s32 ovl1_func_800a52bc(s32 arg0, s32 arg1, f32 arg2) {
    if (ovl1_D_800bdb9c != NULL) {
        f32 val = (ovl1_D_800bfa54 * arg2) + (f32)ovl1_D_800bdb9c->sub->alpha;
        if (val >= 255.0f) {
            ovl1_D_800bdb9c->sub->alpha = 255;
            ovl1_D_800bdba0++;
            if (ovl1_D_800bdba0 >= 7) {
                return 1;
            }
        } else {
            ovl1_D_800bdb9c->sub->alpha = (u8)val;
        }
    }
    return 0;
}
