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

extern void func_8006a6c8(u16, void *, void *, f32);
void func_8006c5f0(u16 arg0, void *arg1, f32 arg2) {
    f32 sp10[3];
    func_8006a6c8(arg0, sp10, arg1, arg2);
}
