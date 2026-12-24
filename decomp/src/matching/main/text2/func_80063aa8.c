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

extern s32 func_800077ec();
extern s32 D_80093c60;
void func_80063aa8(void) {
    if (D_80093c60 != -1) {
        func_800077ec(D_80093c60);
    }
    D_80093c60 = -1;
}
