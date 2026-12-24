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

extern s32 func_80081380();
extern s32 func_800813c8();
extern s32 func_8008376c();
extern u8 D_80095660;
void func_8008d988(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (D_80095660 != 0) {
        func_80081380();
        if (arg2 & 0xFF) {
            func_8008376c(arg0 & 0xFF, arg1 & 0xFFFF, 0x15, 0, 0);
        }
        if (arg3 & 0xFF) {
            func_8008376c(arg0 & 0xFF, arg1 & 0xFFFF, 0x16, 0, 0);
        }
        func_800813c8();
    }
}
