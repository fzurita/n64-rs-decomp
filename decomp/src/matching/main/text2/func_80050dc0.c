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

extern s32 func_80051224();
extern s32 func_80051250();
void func_80050dc0(void **arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 != NULL) {
        func_80051250((*(s32 *)((s8 *)(*arg0) + (0x10))), arg2, arg3);
        return;
    }
    func_80051224(arg1, arg2, arg3);
}
