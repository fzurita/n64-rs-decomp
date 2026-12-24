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

extern s32 ovl1_func_800a3760(void *, void *, s32, s32);
extern s32 ovl1_func_800a4e44(void *, void *, u16);
extern s32 ovl1_func_800a4f8c(void *, void *);

void ovl1_func_800a4da0(void *arg0, s32 arg1, s32 arg2) {
    u8 sp10[120];

    ovl1_func_800a3760(arg0, sp10, arg1, arg2);
    ovl1_func_800a4e44(arg0, sp10, *(u16 *)((s8 *)arg0 + 0xA));
    ovl1_func_800a4f8c(arg0, sp10);
}
