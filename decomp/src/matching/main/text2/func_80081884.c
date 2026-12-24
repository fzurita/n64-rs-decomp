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

extern s32 D_801352d8;
extern s32 D_8013537c;
void func_80081884(void) {
    if (D_801352d8 != 0) {
        ((s32 (*)(s32)) D_8013537c)(D_801352d8);
        D_801352d8 = 0;
    }
}
