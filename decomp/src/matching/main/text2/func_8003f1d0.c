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

extern void func_8003e6f8(void *);
extern void *func_80061320(s32);
extern s32 D_800fe60c;
extern s32 D_801281c8;
void func_8003f1d0(void) {
    void *var_v0;
    if (!(D_800fe60c & 8)) {
        var_v0 = func_80061320(0);
    } else {
        var_v0 = &D_801281c8;
    }
    func_8003e6f8(var_v0);
}
