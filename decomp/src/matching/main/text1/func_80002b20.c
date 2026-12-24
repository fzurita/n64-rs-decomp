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

extern s32 D_8000031c;
s32 func_80002b20(s32 *arg0, s32 *arg1) {
    *arg0 = (s32)&D_8000031c;
    *arg1 = (s32)0x80000400 - (s32)&D_8000031c;
    return 1;
}
