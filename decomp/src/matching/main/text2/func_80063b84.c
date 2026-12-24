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

extern u8 D_8012b150;
s32 func_80063b84(s32 arg0) {
    switch (arg0) {
    case 6:
    case 9:
        return 1;
    case 8:
        D_8012b150 = 1;
        return 2;
    default:
        return 0;
    }
}
