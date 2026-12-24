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

extern f32 func_80013e38();
void func_8005f6bc(s32 *arg0, s32 arg1) {
    func_80013e38(arg0 + 0xA, *arg0 + 0x4C, arg1);
}
