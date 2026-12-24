/* @rodata_f32 0x3f800000=ovl1_D_800994b0,ovl1_D_800994bc,ovl1_D_800994c0 0x3fa2c711=ovl1_D_800994b4 0x3f000000=ovl1_D_800994b8,ovl1_D_800994cc 0x437e0000=ovl1_D_800994c4 0x4f000000=ovl1_D_800994c8 */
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

extern f32 func_8005ad34(f32);
extern void func_800779e4(s32, u8, u8);
extern u8 ovl1_func_800afa1c(void *);
extern void ovl1_func_800bba10(void *, s32, s32);

extern u8 ovl1_D_800c0950;
extern u8 ovl1_D_800c0952;
extern f32 ovl1_D_800c0954;
extern f32 ovl1_D_800c0958;
extern f32 ovl1_D_800c095c;

void ovl1_func_800af81c(void *menu, f32 dt) {
    f32 t = 1.0f;
    u8 i;

    if (ovl1_D_800c0958 != 0.0f) {
        ovl1_D_800c0954 += (ovl1_D_800c0958 * dt) / 1.2717f;
        if (ovl1_D_800c0954 <= 0.0f || ovl1_D_800c0954 >= 1.0f) {
            ovl1_D_800c0958 = 0.0f;
            ovl1_D_800c0954 = 0.0f;
        }
        t = func_8005ad34((ovl1_D_800c0954 > 0.5f)
            ? (1.0f - ((1.0f - ovl1_D_800c0954) * 2.0f))
            : (1.0f - (ovl1_D_800c0954 * 2.0f)));
        for (i = 0; i < 4; i++) {
            func_800779e4(5, i, (u8)(t * 254.0f));
        }
        if ((ovl1_D_800c0954 > 0.5f && ovl1_D_800c0958 > 0.0f) ||
            (ovl1_D_800c0954 < 0.5f && ovl1_D_800c0958 < 0.0f)) {
            if (!ovl1_D_800c0950) {
                ovl1_D_800c0952 = ovl1_func_800afa1c(menu);
                ovl1_func_800bba10(menu, 0xF, 0);
                ovl1_D_800c0950 = 1;
            }
        }
    }
    ovl1_D_800c095c = t;
}
