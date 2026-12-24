/* @rodata_f32 0x42800000=ovl0_D_80098760 0x43a00000=ovl0_D_80098764 */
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

typedef struct { f32 x, y, z; } Vec3;
extern s32 func_80003b60(void);
extern s32 ovl0_func_800e3b5c();
extern void ovl0_func_800e431c();
extern s32 D_801288b4;
void ovl0_func_800c6870(void *arg0, s32 arg1, void *arg2) {
    f32 temp_f0; f32 temp_f0_2; s32 temp_v0; s32 temp_v0_2; s32 temp_v0_3; u8 *temp_s1; u8 *temp_s2;
    temp_s1 = *(u8 **)((s8 *)arg0 + 4);
    temp_s2 = *(u8 **)(temp_s1 + 0x34);
    ovl0_func_800e3b5c(*(s32 *)(temp_s1 + 0x38), temp_s2 + 0x6C, temp_s2);
    ovl0_func_800e431c(*(s32 *)(temp_s1 + 0x38), *(s32 *)(*(u8 **)(temp_s1 + 0x34) + 0xA4));
    if (!(*(u16 *)((s8 *)arg0 + 0x14) & 0x20)) {
        temp_v0_2 = *(s32 *)(temp_s2 + 0x58);
        *(s32 *)(temp_s1 + 0x50) = temp_v0_2;
        if (temp_v0_2 == 0) {
            temp_v0_3 = *(s32 *)((u8 *)(D_801288b4 * 4 + (u32)temp_s2) + 0xC8);
            *(s32 *)(temp_s1 + 0x50) = temp_v0_3;
            if (temp_v0_3 == 0) { *(s32 *)(temp_s1 + 0x50) = 1; }
        }
        *(s32 *)(temp_s1 + 0x54) = *(s32 *)((u8 *)(D_801288b4 * 4 + (u32)temp_s2) + 0xC8);
    } else {
        temp_s2 = *(u8 **)((s8 *)arg2 + 0xC);
        temp_v0 = *(s32 *)((u8 *)(D_801288b4 * 4 + (u32)temp_s2) + 0xC8);
        *(s32 *)(temp_s1 + 0x50) = temp_v0;
        if (temp_v0 == 0) { *(s32 *)(temp_s1 + 0x50) = 1; }
        *(s32 *)(temp_s1 + 0x54) = *(s32 *)(temp_s1 + 0x50);
    }
    if (*(s32 *)(temp_s1 + 0x54) > 0) { *(s8 *)(temp_s1 + 0xC9) = 0; } else { *(s8 *)(temp_s1 + 0xC9) = 2; }
    *(s32 *)(temp_s1 + 0x58) = 0;
    temp_f0 = (f32)(func_80003b60() & 0x7F) - 64.0f;
    *(s32 *)(temp_s1 + 0x5C) = 0;
    *(f32 *)(temp_s1 + 0x60) = __builtin_fabsf(temp_f0 / 320.0f);
    temp_f0_2 = (f32)(func_80003b60() & 0x7F) - 64.0f;
    *(s32 *)(temp_s1 + 0x68) = 0;
    *(f32 *)(temp_s1 + 0x64) = __builtin_fabsf(temp_f0_2 / 320.0f);
    *(Vec3 *)(temp_s1 + 0x6C) = *(Vec3 *)(temp_s1 + 0xC);
    *(Vec3 *)(temp_s1 + 0x78) = *(Vec3 *)(temp_s1 + 0x18);
    *(s8 *)(temp_s1 + 0xC8) = 0;
}
