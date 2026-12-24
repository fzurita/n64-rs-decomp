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

extern s32 func_80035cac();
void func_800675cc(u16 arg0) {
    s32 temp_a0;

    temp_a0 = arg0;
    if (temp_a0 != 0xFFFF) {
        func_80035cac(temp_a0, 0xC, 0);
    }
}
