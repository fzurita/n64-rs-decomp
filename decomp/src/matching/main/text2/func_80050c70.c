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

extern u8 func_8001780c(s32, s32, s32, s32, s32 *);
u8 func_80050c70(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp18;
    return func_8001780c(arg0, 0, arg2, arg3, &sp18);
}
