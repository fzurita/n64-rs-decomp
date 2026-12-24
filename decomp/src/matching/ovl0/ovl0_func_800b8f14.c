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

extern u8 D_8012a598[];
s32 ovl0_func_800b8f14(s32 arg0, u8 arg1) {
    s32 old = D_8012a598[arg0];
    D_8012a598[arg0] = arg1;
    return old;
}
