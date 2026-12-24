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
s32 ovl0_func_800b8e68(s32 arg0) {
    if (arg0 != 0) {
        return D_80129470[arg0 - 1];
    }
    return 1;
}
