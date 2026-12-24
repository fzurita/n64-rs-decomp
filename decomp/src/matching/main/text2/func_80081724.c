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

extern f32 func_80081a50();
extern s32 D_8013527c;
void func_80081724(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_a1;

    temp_a1 = D_8013527c + (arg0 * 0x68);
    func_80081a50(temp_a1 + 0x42, temp_a1 + 0x40, arg1, arg2, arg3, temp_a1 + 0x44, arg4, temp_a1 + 0x46);
}
