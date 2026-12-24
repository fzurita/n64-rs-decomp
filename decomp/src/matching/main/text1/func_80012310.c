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
    u8 pad00[0x38];
    void *f38;
    s32 f3C;
} S_8002e758;

extern void *func_800020c0(s32, s32);
extern u8 func_80011db8(s16, s16, s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32, u8, u16, u16);
extern void func_800148fc(s16, s16, u16, u16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern void func_800168b8(void);
extern void func_800169d8(void);
extern void func_8001d924(void);
extern S_8002e758 D_8002e758;

s32 func_80012310(s16 arg0, s16 arg1, u16 arg2, u16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u32 arg14, u8 arg15, u16 arg16, u16 arg17) {
    func_800169d8();
    func_800168b8();
    func_800148fc(arg0, arg1, arg2, arg3, arg4,
        (arg14 >> 2) & 1, (arg14 >> 3) & 1, (arg14 >> 4) & 1,
        (arg14 >> 5) & 1, (arg14 >> 6) & 1, (arg14 >> 7) & 1,
        (arg14 >> 8) & 1, arg4 >= 0x18, arg5, arg15, 0);
    if (!func_80011db8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17)) {
        return 0;
    }
    func_8001d924();
    D_8002e758.f38 = func_800020c0(0x1000, 0x80);
    D_8002e758.f3C = 0xC00;
    return 1;
}
