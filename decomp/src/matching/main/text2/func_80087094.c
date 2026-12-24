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

extern s32 func_800840f0();
void func_80087094(u32 *arg0, s32 arg1) {
    *arg0 = (u32) (((u32) (*arg0 << 0x10) / func_800840f0(arg1)) * 0x3E8) >> 5;
}
