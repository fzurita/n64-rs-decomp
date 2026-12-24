/* @rodata_f32 0x42c80000=ovl0_D_80099c94 0x3f800000=ovl0_D_80099c98 0x42340000=ovl0_D_80099c9c 0x40349f4a=ovl0_D_80099ca0 */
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

void ovl0_func_800e4674(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    f32 var_f8;
    s32 temp_f10;
    void *var_a0;

    if (arg6 == 0) {
        var_a0 = (void *)(arg0 + 0x138);
    } else {
        var_a0 = (void *)(arg0 + 0x164);
    }
    temp_f10 = (s32) arg3;
    var_f8 = arg9;
    (*(f32 *)(var_a0)) = arg1;
    (*(f32 *)((s8 *)(var_a0) + (4))) = arg2;
    (*(s16 *)((s8 *)(var_a0) + (0x1C))) = (s16) temp_f10;
    if ((temp_f10 << 0x10) == 0) {
        (*(s16 *)((s8 *)(var_a0) + (0x1C))) = (s16) (temp_f10 + 1);
    }
    (*(f32 *)((s8 *)(var_a0) + (8))) = arg4;
    (*(s32 *)((s8 *)(var_a0) + (0x18))) = arg5;
    (*(s32 *)((s8 *)(var_a0) + (0xC))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (0x2B))) = 1;
    (*(s16 *)((s8 *)(var_a0) + (0x1E))) = 0;
    (*(s32 *)((s8 *)(var_a0) + (0x10))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (0x28))) = 0;
    (*(f32 *)((s8 *)(var_a0) + (0x14))) = 1.0f;
    (*(s16 *)((s8 *)(var_a0) + (0x24))) = (s16) (s32) (arg8 * 100.0f);
    (*(s16 *)((s8 *)(var_a0) + (0x26))) = (s16) (s32) (arg7 * 100.0f);
    if (var_f8 > 45.0f) {
        var_f8 = 45.0f;
    }
    (*(s8 *)((s8 *)(var_a0) + (0x29))) = 0;
    (*(s32 *)((s8 *)(var_a0) + (0x20))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (0x2A))) = (s8) (s32) (var_f8 * 2.8222222f);
}
