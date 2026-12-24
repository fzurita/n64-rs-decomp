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

extern u16 ovl2_func_80096d50();
extern u8 ovl2_D_800a1afe;

void ovl2_func_8009f858(u8 *arg0, u8 arg1) {
    u8 i;
    u8 bronze = 1;
    u8 silver = 1;
    u8 gold = 1;

    for (i = 0; i < 16; i++) {
        u8 v = arg0[i];
        if (v < 3) {
            gold = 0;
        }
        if (v < 2) {
            silver = 0;
        }
        if (v == 0) {
            bronze = 0;
        }
    }
    ovl2_D_800a1afe = 0;
    if (bronze) {
        ovl2_D_800a1afe = 1;
    }
    if (silver) {
        ovl2_D_800a1afe = 2;
    }
    if (gold) {
        ovl2_D_800a1afe = 3;
    }
    ovl2_func_80096d50(3, 2, arg1);
}
