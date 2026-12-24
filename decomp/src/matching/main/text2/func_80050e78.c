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

extern s32 func_80050e9c();
void func_80050e78(void **arg0) {
    func_80050e9c((*(s32 *)((s8 *)(*arg0) + (0x10))));
}
