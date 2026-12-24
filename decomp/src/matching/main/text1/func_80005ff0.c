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

extern s32 func_800076a8();
extern s32 D_801042a0;
extern s32 D_801042a4;
extern s32 D_801042a8;
extern s32 D_801042ac;
s32 func_80005ff0(void) {
    s32 sp10[6];

    if (D_801042a0 != D_801042a4) {
        if (D_801042a8 == 0) {
            func_800076a8(D_801042ac, D_801042ac, sp10, 0);
        }
        return 1;
    }
    return 0;
}
