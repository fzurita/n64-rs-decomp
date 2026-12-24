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

extern u8 D_80129470[];
extern s32 D_80128c30[];

void func_8005a334(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg0 != 0) {
        D_80129470[arg0 - 1] = arg1;
    }
    if (arg2 != 0) {
        D_80128c30[arg2 - 1] += arg3;
    }
    if (arg4 != 0) {
        D_80128c30[arg4 - 1] += arg5;
    }
}
