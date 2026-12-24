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

extern s32 osRecvMesg();
extern void osYieldThread();
extern s32 D_80104500;
void func_80007bac(void) {
    do {
        osRecvMesg(&D_80104500, 0, 1);
        osYieldThread();
        (*(s32 (**)())((s8 *)(&D_80104500) + (-0x30)))();
    } while (1);
}
