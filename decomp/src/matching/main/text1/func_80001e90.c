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

extern void func_80001f1c(void *);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void func_80025e20(void);
extern void osStartThread(void *);
extern u32 func_8000040c(void *, void *);
extern u8 D_0002286b[];
extern u8 D_00046fa0[];
extern s32 D_800fedf0;
extern s32 D_800fee08;
extern s32 D_80101ac8;
extern u8 D_8010c0bc;
void func_80001e90(void) {
    u32 r = func_8000040c(&D_800fedf0, D_0002286b);
    if ((r << 1) & 1U) { D_8010c0bc = 1; } else if ((r << 2) & 1U) { D_8010c0bc = 2; }
    func_8000040c(&D_800fedf0, D_00046fa0);
    func_80025e20();
    D_8010c0bc = 0;
    osCreateThread(&D_800fee08, 0, func_80001f1c, NULL, &D_80101ac8, 10);
    osStartThread(&D_800fee08);
}
