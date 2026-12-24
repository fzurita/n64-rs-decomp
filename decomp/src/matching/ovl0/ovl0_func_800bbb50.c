/* @rodata_f32 0x42800000=ovl0_D_80097c30 0x3d000000=ovl0_D_80097c34 0x41200000=ovl0_D_80097c40 0x41700000=ovl0_D_80097c44 */
/* @rodata_f64 0x3ff0000000000000=ovl0_D_80097c38 */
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

extern double fabs(double);
extern s32 func_80003b60(void);
extern f32 ovl0_func_800bbc8c();
extern s32 ovl0_func_800e3b5c();
extern void ovl0_func_800e431c();
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
extern s32 ovl0_func_800e4aac();
extern s32 D_801288b4;
void ovl0_func_800bbb50(void *arg0) {
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;

    temp_s1 = *(u8 **)((s8 *)arg0 + 4);
    *(s16 *)(temp_s1 + 0xE2) = 0;
    *(s32 *)(temp_s1 + 0x54) = 0;
    *(f32 *)(temp_s1 + 0x58) = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f)) + 1.0);
    temp_s0 = *(u8 **)(temp_s1 + 0x34);
    ovl0_func_800e3b5c(*(s32 *)(temp_s1 + 0x38), temp_s0 + 0x6C, temp_s0);
    temp_v0 = (u8 *)((s32)D_801288b4 * 4 + (u32)temp_s0);
    ovl0_func_800e4374(*(s32 *)(temp_s1 + 0x38), *(s32 *)(temp_v0 + 0xA0), *(s32 *)(temp_v0 + 0xA4), *(s32 *)(temp_v0 + 0xA8), *(f32 *)(temp_v0 + 0xAC));
    ovl0_func_800e431c(*(s32 *)(temp_s1 + 0x38), *(s32 *)(temp_s0 + 0x90));
    ovl0_func_800e4674(*(s32 *)(temp_s1 + 0x38), *(s32 *)(temp_s0 + 0xB0), *(s32 *)(temp_s0 + 0xB4), *(s32 *)(temp_s0 + 0xB8), *(f32 *)(temp_s0 + 0xBC), &ovl0_func_800bbc8c, 0, 10.0f, 15.0f, *(f32 *)((u8 *)((s32)D_801288b4 * 4 + (u32)temp_s0) + 0xC0));
    ovl0_func_800e4aac(*(s32 *)(temp_s1 + 0x38), *(s32 *)(temp_s0 + 0xC4));
}
