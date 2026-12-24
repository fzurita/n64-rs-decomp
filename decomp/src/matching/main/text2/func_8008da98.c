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

extern s32 func_8007e170();
extern s32 func_80081380();
extern s32 func_800813c8();
extern s32 func_80086a24();
extern s32 func_8008a8e4();
extern u8 D_80095660;
void func_8008da98(void) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007e170();
        func_80086a24();
        func_8008a8e4(0);
        func_800813c8();
    }
}
