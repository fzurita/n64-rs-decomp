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

extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800fb1cc();
extern s32 ovl0_D_800fede0;
s32 ovl0_func_800fb180(void) {
    ovl0_func_800b90fc(&ovl0_func_800fb1cc, 1, 1, 0, 0);
    ovl0_D_800fede0 = 0;
    return 0;
}
