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
    s32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
} UnkArgs;

extern u8 D_80121733;
extern u32 func_80002a48(void);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80064180(void);

void func_80066e84(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    UnkArgs args;
    if (D_80121733 != 0 || func_80002a48() >= 15000U) {
        args.f_0x0 = arg0;
        args.f_0x4 = arg1;
        args.f_0x10 = arg3;
        args.f_0xc = arg2;
        args.f_0x8 = arg4;
        func_800373bc(func_80064180, &args, 1, 15);
    }
}
