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
    s32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    s16 f_0x24;
} UnkArgs;

extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_8006a238(void);

static inline u16 helper(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    UnkArgs args;
    args.f_0x0 = arg0;
    args.f_0xc = 1.0f;
    if (arg9 > 0.0f) {
        args.f_0xc = 1.0f / arg9;
    }
    args.f_0x10 = arg4;
    args.f_0x1c = arg7;
    args.f_0x4 = arg2;
    args.f_0x8 = arg3;
    args.f_0x14 = arg5;
    args.f_0x18 = arg6;
    args.f_0x20 = arg8;
    args.f_0x24 = arg1;
    return func_800373bc(func_8006a238, &args, 1, 100);
}

u16 func_8006c17c(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    return helper(arg0, arg1, arg2, arg3, 4.0f / 3.0f, 1.0f, 1.0f, 3.0f, 0.5f, arg4);
}
