/* @rodata_f32 0x42c80000=ovl0_D_800979e8 */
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

extern void *func_8003750c(s32);
extern void *func_8003eed8(s32);
extern f32 ovl0_func_800e3c88(s32);
f32 ovl0_func_800b94f4(s32 arg0) {
    void *p = func_8003eed8(arg0);
    if (p != NULL && *(u16 *)((s8 *)p + 6) != 0xFFFF) {
        s32 x = *(s32 *)((s8 *)func_8003750c(*(u16 *)((s8 *)p + 6)) + 0x10);
        if (x != 0) return ovl0_func_800e3c88(x);
    }
    return 100.0f;
}
