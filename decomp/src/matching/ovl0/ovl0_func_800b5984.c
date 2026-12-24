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

extern void func_80007d2c(u8 *, u8 *);
extern s32 func_800057b0(s32, u8 *);
extern s32 D_801288cc;

s32 ovl0_func_800b5984(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *last;
    s32 i;
    u8 saved;

    if (arg1 != NULL) {
        func_80007d2c(arg0, arg1);
    }
    last = arg0;
    for (i = 0; arg0[i] != '\0'; i++) {
        if (arg0[i] == '/') {
            last = &arg0[i + 1];
        }
    }
    saved = *last;
    *last = (u8)(arg2 + '0');
    if (func_800057b0(D_801288cc, arg0) != 1) {
        *last = saved;
        return 0;
    }
    return 1;
}
