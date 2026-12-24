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

extern s32 func_80050d5c();
extern s32 ovl0_D_800fdc80;
void ovl0_func_800b8b04(s32 arg0) {
    func_80050d5c((*(s32 *)(ovl0_D_800fdc80)), arg0);
}
