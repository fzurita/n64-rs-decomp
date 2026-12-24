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

extern u16 ovl0_func_800a7a58(s32, s32, u16, s32, f32, f32, s32);
u16 ovl0_func_800a8c18(s32 arg0, s32 arg1, u16 arg2, s32 arg3, f32 arg4, f32 arg5) {
    return ovl0_func_800a7a58(arg0, arg1, arg2, arg3, arg4, arg5, 0);
}
