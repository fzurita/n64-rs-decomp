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

extern s32 ovl0_func_800ebd1c(s32, u8, u8, u8, s32, s32);
s32 ovl0_func_800b90fc(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    return ovl0_func_800ebd1c(arg0, arg1, arg2, arg3, arg4, 0) & 0xFF;
}
