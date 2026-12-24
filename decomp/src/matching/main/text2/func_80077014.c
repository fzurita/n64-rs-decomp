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

extern u8 D_80094144[];
s32 func_80077014(u8 arg0) {
    u8 i = 0;
    while (1) {
        u8 c = D_80094144[i];
        if (c == 0xFF) {
            return 0;
        }
        if (c == arg0) {
            return 1;
        }
        i++;
    }
}
