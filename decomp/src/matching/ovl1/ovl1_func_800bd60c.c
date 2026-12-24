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

extern void ovl1_func_8009a3f4(u8, u8, u32, u8);
extern u32 ovl1_func_8009bdf0(u8);
extern void ovl1_func_8009f7d4(void);
extern u32 ovl1_func_800bcfb8(s32);
extern s32 D_80092d20[];

s32 ovl1_func_800bd60c(u8 *arg0, s32 arg1, s32 arg2) {
    u32 res;

    ovl1_func_8009a3f4(arg1, (u8)D_80092d20[arg2], ovl1_func_800bcfb8(arg2), arg2);
    do {
        res = ovl1_func_8009bdf0(arg2);
    } while (res == 0xFFFFFF);
    ovl1_func_8009f7d4();
    if (res != 0xFFFFFE) {
        arg0[1] = (u8)res;
        return 1;
    }
    return 0;
}
