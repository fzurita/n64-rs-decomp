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

extern s32 func_8007d2fc();
extern s32 func_80081380();
extern s32 func_800813c8();
extern u8 D_80095660;
void func_8007e0f8(s32 arg0, s32 arg1) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007d2fc(arg0, arg1, 0);
        func_800813c8();
    }
}
