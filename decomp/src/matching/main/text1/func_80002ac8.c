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

extern s32 func_80002b70();
extern s32 D_80101af0;
s32 func_80002ac8(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 != 0)) {
        func_80002b70(&D_80101af0, 0, 0, arg0, arg0 + arg1, 1);
    } else {
        D_80101af0 = 0;
    }
    return 1;
}
