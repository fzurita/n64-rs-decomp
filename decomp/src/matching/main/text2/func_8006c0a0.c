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

typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    s16 f_0x8;
} UnkArgs;

extern void func_80058c38(s32, f32, f32, s32);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80069844(void);

void func_8006c0a0(s32 arg0, s16 arg1, f32 arg2, u8 arg3) {
    UnkArgs args;
    if (arg0 != 0) {
        func_80058c38(arg0, arg2, arg2 + arg2, 0);
    }
    if (arg3 != 0) {
        args.f_0x8 = arg1;
        args.f_0x4 = arg2;
        args.f_0x0 = 0.6f;
        func_800373bc(func_80069844, &args, 4, 10);
    }
}
