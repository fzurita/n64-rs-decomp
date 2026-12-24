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

extern u16 func_80018dbc(u16, s32, u16, s32);
u16 func_8001d344(u16 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
    u16 flags = 0;
    if (arg2 != 0x10) {
        flags = 1;
    }
    if (arg4 != 0) {
        flags |= 0x4000;
    }
    if (arg3 != 0) {
        flags |= 0x8000;
    }
    return func_80018dbc(arg0, arg1, flags, arg4);
}
