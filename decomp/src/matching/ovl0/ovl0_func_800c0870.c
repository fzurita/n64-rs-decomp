/* @rodata_f32 0x3f800000=ovl0_D_80098110 0x3f19999a=ovl0_D_80098114 0x3f000000=ovl0_D_80098118 */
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

extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern f32 ovl0_D_800fc294[];
extern u8 ovl0_D_800fc2a8[];
extern f32 ovl0_D_800fc2ac[];
extern u8 ovl0_D_800fc2b4[];
extern f32 ovl0_D_800fc2b8[];
extern u8 ovl0_D_800fc2c8[];
void ovl0_func_800c0870(void *arg0, f32 arg1, u8 arg2) {
    u8 *var_a0; f32 *var_s1; f32 temp_f2; u8 temp_v0;
    switch (*(s16 *)((s8 *)arg0 + 0x7E)) {
    case 0: var_s1 = ovl0_D_800fc294; var_a0 = ovl0_D_800fc2a8; break;
    case 1: var_s1 = ovl0_D_800fc2ac; var_a0 = ovl0_D_800fc2b4; break;
    case 2: var_s1 = ovl0_D_800fc2b8; var_a0 = ovl0_D_800fc2c8; break;
    default: return;
    }
    temp_f2 = *(f32 *)((s8 *)arg0 + 0xAC) + (arg1 / *(f32 *)((s8 *)arg0 + 0x98));
    *(f32 *)((s8 *)arg0 + 0xAC) = temp_f2;
    if (temp_f2 > 1.0f) {
        *(u8 *)((s8 *)arg0 + 0xFB) = 0;
        *(f32 *)((s8 *)arg0 + 0xAC) = *(f32 *)((s8 *)arg0 + 0x94);
        *(f32 *)((s8 *)arg0 + 0xB0) = var_s1[0];
    }
    if (!arg2 && *(f32 *)((s8 *)arg0 + 0xAC) >= *(f32 *)((s8 *)arg0 + 0xB0)) {
        temp_v0 = *(u8 *)((s8 *)arg0 + 0xFB);
        *(u8 *)((s8 *)arg0 + 0xFB) = temp_v0 + 1;
        if (var_a0[temp_v0] == 0) {
            func_800864bc(0, arg0, (u8 *)arg0 + 0x24, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
        } else {
            func_800864bc(0, arg0, (u8 *)arg0 + 0x24, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
        }
        *(f32 *)((s8 *)arg0 + 0xB0) = var_s1[*(u8 *)((s8 *)arg0 + 0xFB)];
    }
}
