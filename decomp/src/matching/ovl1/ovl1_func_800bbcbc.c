/* @rodata_f32 0x40a00000=ovl1_D_8009a128 */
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

extern void func_80058cc0(s32, s32, u8);
extern s32 ovl1_func_800a4424(s32, s32);
extern s32 ovl1_func_800a5640(s32, s32, s32, s32, s32, f32, u8);
extern s32 ovl1_func_800bbd78(s32, s32, s32);
extern s32 ovl1_D_800c1258;

void ovl1_func_800bbcbc(s32 arg0, u8 arg1) {
    ovl1_D_800c1258 = ovl1_func_800bbd78(ovl1_func_800a4424(0x80, 0x10), -0x40, 0x50);
    func_80058cc0(arg0, ovl1_D_800c1258, arg1 - 1);
    func_80058cc0(arg0, ovl1_D_800c1258 + 0x30, arg1);
    ovl1_func_800a5640(arg0, ovl1_D_800c1258 + 0x60, ovl1_D_800c1258 + 0x30, 0x80, 0x10, 5.0f, arg1);
    (*(s8 *)((s8 *)(ovl1_D_800c1258) + 0x74)) = 0;
}
