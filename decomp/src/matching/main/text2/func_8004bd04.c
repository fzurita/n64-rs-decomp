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

extern s32 func_800020c0();
extern void func_8004b408();
s32 func_8004bd04(s32 arg0) {
    s32 temp_v0;

    temp_v0 = func_800020c0(0x34, 0);
    if (temp_v0 != 0) {
        func_8004b408(arg0, temp_v0, 0xFFFF);
    }
    return temp_v0;
}
