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

extern s32 func_8000227c();
extern s32 func_8007a2b0();
extern s32 ovl0_D_800fe090;
s32 ovl0_func_800ebb2c(void) {
    s32 *var_s0;
    s32 temp_a0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &ovl0_D_800fe090;
    do {
        temp_a0 = *var_s0;
        if (temp_a0 != 0) {
            func_8000227c(temp_a0);
        }
        *var_s0 = 0;
        var_s1 += 1;
        var_s0 += 9;
    } while (var_s1 < 0x10);
    func_8007a2b0();
    return 1;
}
