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

extern s32 func_80035cac(u16, s32, s32 *);
s32 func_8003927c(u16 arg0) {
    s32 sp10 = 0;
    if (arg0 != 0xFFFF) {
        func_80035cac(arg0, 0x1000, &sp10);
        if (sp10 != 0) {
            return sp10;
        }
    }
    return 0;
}
