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

extern s8 D_801216e0[];
void func_80063504(void) {
    u8 i;
    for (i = 0; i < 1; i++) {
        D_801216e0[i] = 3;
    }
}
