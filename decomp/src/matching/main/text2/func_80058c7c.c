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

extern s32 func_800373bc();
extern f32 func_80058688();
void func_80058c7c(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    sp10[0] = arg0;
    sp10[1] = arg1;
    sp10[2] = arg2;
    func_800373bc(&func_80058688, sp10, 1, 0xA);
}
