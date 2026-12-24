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

extern s32 func_80081380();
extern s32 func_800813c8();
extern u8 D_80095660;
s32 func_80086458(void *arg0) {
    s32 var_s0;

    var_s0 = -1;
    if (D_80095660 != 0) {
        func_80081380();
        if ((*(s32 *)((s8 *)(arg0) + (8))) & 0x10000) {
            var_s0 = (*(s32 *)((s8 *)(arg0) + (0x34)));
        }
        func_800813c8();
    }
    return var_s0;
}
