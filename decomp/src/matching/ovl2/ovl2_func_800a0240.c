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

extern s32 func_8003ca98();
extern s32 func_8004db40();
extern s32 func_8005c334();
void ovl2_func_800a0240(void) {
    func_8005c334();
    func_8004db40();
    func_8003ca98();
}
