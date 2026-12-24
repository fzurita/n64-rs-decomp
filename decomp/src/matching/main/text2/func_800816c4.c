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

extern s32 D_8013527c;
void func_800816c4(s32 arg0, s16 arg1) {
    if ((u32) (arg1 & 0xFFFF) < 0x2001U) {
        (*(s16 *)((s8 *)(((arg0 * 0x68) + D_8013527c)) + (4))) = arg1;
        return;
    }
    (*(s16 *)((s8 *)(((arg0 * 0x68) + D_8013527c)) + (4))) = 0x2000;
}
