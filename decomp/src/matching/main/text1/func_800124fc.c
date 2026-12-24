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

extern void func_8000a2a4();
extern u32 func_80011db8();
extern s32 func_800148fc();
extern s32 func_80016770();
extern s32 func_800168b8();
extern s32 func_80016918();
extern s32 func_800169d8();
extern s32 func_8001d904();
extern void func_8001e844();
extern s32 D_800ffbf8;
s32 func_800124fc(s16 arg0, s16 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u32 arg14, u8 arg15, u16 arg16, u16 arg17) {
    s32 temp_s6;

    func_8000a2a4();
    func_80016918();
    func_80016770();
    func_800169d8();
    func_800168b8();
    temp_s6 = arg15;
    func_800148fc(arg0, arg1, arg2, arg3, (s32) (s16) arg4, (arg14 >> 2) & 1, (arg14 >> 3) & 1, (arg14 >> 4) & 1, (arg14 >> 5) & 1, (arg14 >> 6) & 1, (arg14 >> 7) & 1, (arg14 >> 8) & 1, (s16) arg4 >= 0x18, arg5, temp_s6, 1);
    if (func_80011db8(arg0, arg1, (s16)arg2, (s16)arg3, (s32) (s16) arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, temp_s6, arg16, arg17) & 0xFF) {
        if (func_8001d904() & 0xFF) {
            func_8001e844(D_800ffbf8);
            return 1;
        }
        return 0;
    }
    return 0;
}
