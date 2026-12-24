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

extern void ovl1_func_800a576c(s32, s32, s32);

void ovl1_func_800a5624(s32 arg0, s32 arg1, s32 arg2) {
    ovl1_func_800a576c(arg0, arg1, arg2 + 0x20);
}
