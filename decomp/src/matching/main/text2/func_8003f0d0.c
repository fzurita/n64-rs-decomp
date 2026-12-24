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

extern s32 func_8003f13c(void *, s32);
extern void *func_80061320(s32);
extern void *func_8009f9f8(void);
extern s32 D_800fe60c;
extern u8 D_80121709;
extern s32 D_801281c8;
s32 func_8003f0d0(s32 arg0) {
    void *var_a0;
    if (D_80121709 == 0) {
        if (!(D_800fe60c & 8)) {
            var_a0 = func_80061320(0);
        } else {
            var_a0 = &D_801281c8;
        }
    } else {
        var_a0 = func_8009f9f8();
    }
    return func_8003f13c(var_a0, arg0);
}
