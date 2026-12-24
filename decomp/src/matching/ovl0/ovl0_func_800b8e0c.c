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
s32 ovl0_func_800b8e0c(s32 arg0, u8 arg1) {
    if (arg0 != 0) {
        s32 old = D_80129470[arg0 - 1];
        D_80129470[arg0 - 1] = arg1;
        return old;
    }
    return 1;
}
