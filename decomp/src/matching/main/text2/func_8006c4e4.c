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
    u8 *f_0x0;
    s32 f_0x4;
    s32 *f_0x8;
    s32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    f32 f_0x24;
    f32 f_0x28;
    s16 f_0x2c;
} UnkArgs;

extern u8 D_8012b4e4;
extern s32 D_80093f70;
extern f32 func_800188a4(u8 *);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_8006b714(void);

void func_8006c4e4(s16 arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7, f32 arg8) {
    UnkArgs args;
    if (D_8012b4e4 != 0 && arg5 > 0.0f && func_800188a4(arg1 + 0x24) > 0.0f) {
        args.f_0x0 = arg1;
        args.f_0x14 = arg5;
        args.f_0x18 = arg3;
        args.f_0x2c = arg0;
        args.f_0xc = 0;
        args.f_0x1c = arg4;
        args.f_0x20 = 1.0f / arg6;
        args.f_0x4 = arg7;
        args.f_0x10 = arg2 * 0.5f;
        args.f_0x28 = 0.3f;
        args.f_0x24 = arg8;
        args.f_0x8 = &D_80093f70;
        func_800373bc(func_8006b714, &args, 2, 15);
    }
}
