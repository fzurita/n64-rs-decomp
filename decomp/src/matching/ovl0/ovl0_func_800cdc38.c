/* @rodata_f32 0x41200000=ovl0_D_80098ee4 0x41700000=ovl0_D_80098ee8 */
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

extern f32 ovl0_func_800cbe10();
extern s32 ovl0_func_800e3b5c();
extern void ovl0_func_800e431c();
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
extern s32 D_801288b4;
void ovl0_func_800cdc38(void *arg0) {
    u8 *temp_s0 = *(u8 **)((s8 *)arg0 + 4);
    u8 *temp_a2 = *(u8 **)(temp_s0 + 0x34);
    u8 *temp_v0;

    *(s8 *)(temp_s0 + 0x87) = 0;
    *(s8 *)(temp_s0 + 0xBA) = 0;
    *(s16 *)(temp_s0 + 0x88) = 0;
    ovl0_func_800e3b5c(*(s32 *)(temp_s0 + 0x38), *(u8 **)(temp_s0 + 0x34) + 0x6C, *(u8 **)(temp_s0 + 0x34));
    temp_v0 = (u8 *)((s32)D_801288b4 * 4 + (u32)temp_a2);
    ovl0_func_800e4374(*(s32 *)(temp_s0 + 0x38), *(s32 *)(temp_v0 + 0xC0), *(s32 *)(temp_v0 + 0xC4), *(s32 *)(temp_v0 + 0xC8), *(f32 *)(temp_v0 + 0xCC));
    ovl0_func_800e431c(*(s32 *)(temp_s0 + 0x38), *(s32 *)(*(u8 **)(temp_s0 + 0x34) + 0xB4));
    ovl0_func_800e4674(*(s32 *)(temp_s0 + 0x38), *(s32 *)(temp_a2 + 0xD0), *(s32 *)(temp_a2 + 0xD4), *(s32 *)(temp_a2 + 0xD8), *(f32 *)(temp_a2 + 0xDC), &ovl0_func_800cbe10, 0, 10.0f, 15.0f, 0.0f);
}
