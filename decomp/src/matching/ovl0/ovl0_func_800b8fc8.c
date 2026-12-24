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

extern f32 ovl0_D_800fe5e8[];
f32 ovl0_func_800b8fc8(s32 arg0, f32 arg1) {
    f32 old = ovl0_D_800fe5e8[arg0];
    ovl0_D_800fe5e8[arg0] = arg1;
    return old;
}
