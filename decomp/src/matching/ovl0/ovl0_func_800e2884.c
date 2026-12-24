/* @rodata_f32 0x42800000=ovl0_D_80099c4c */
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

extern s32 func_80003b60();
extern s32 func_8003750c();
void ovl0_func_800e2884(void *arg0, void *arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    u16 temp_v0;

    if (((*(s32 (**)(s32, s8))((s8 *)(arg1) + (0x18))) != NULL) && ((temp_f0 = (*(f32 *)((s8 *)(arg1) + (0xC))) - arg2, (*(f32 *)((s8 *)(arg1) + (0xC))) = temp_f0, (temp_f0 <= 0.0f)) || ((*(f32 *)((s8 *)(arg1) + (0x10))) > 0.0f))) {
        temp_f0_2 = (*(f32 *)((s8 *)(arg1) + (0x10)));
        if (temp_f0_2 > 0.0f) {
            temp_f0_3 = temp_f0_2 - arg2;
            (*(f32 *)((s8 *)(arg1) + (0x10))) = temp_f0_3;
            if ((temp_f0_3 <= 0.0f) && ((*(u8 *)((s8 *)(arg1) + (0x2B))) != 0)) {
                (*(f32 *)((s8 *)(arg1) + (0x10))) = 0.0f;
                (*(u8 *)((s8 *)(arg1) + (0x28))) = (u8) ((*(u8 *)((s8 *)(arg1) + (0x28))) + 1);
                if ((*(s32 (**)(s32, s8))((s8 *)(arg1) + (0x18)))(func_8003750c((*(u16 *)((s8 *)(arg0) + (0x198)))), (s8) (*(u8 *)((s8 *)(arg1) + (0x28)))) != 0) {
                    (*(s32 (**)(s32, s8))((s8 *)(arg1) + (0x18))) = NULL;
                }
            }
        } else if ((*(u8 *)((s8 *)(arg1) + (0x2B))) != 0) {
            (*(f32 *)((s8 *)(arg1) + (0x10))) = 0.0f;
            (*(u8 *)((s8 *)(arg1) + (0x28))) = 0U;
            if ((*(s32 (**)(s32, s8))((s8 *)(arg1) + (0x18)))(func_8003750c((*(u16 *)((s8 *)(arg0) + (0x198)))), 0) != 0) {
                (*(s32 (**)(s32, s8))((s8 *)(arg1) + (0x18))) = NULL;
            }
            temp_v0 = (*(u16 *)((s8 *)(arg1) + (0x1E))) + 1;
            (*(u16 *)((s8 *)(arg1) + (0x1E))) = temp_v0;
            if ((s16) temp_v0 >= (*(s16 *)((s8 *)(arg1) + (0x1C)))) {
                temp_f0_4 = (*(f32 *)((s8 *)(arg1) + (4)));
                if (temp_f0_4 == 0.0f) {
                    (*(u16 *)((s8 *)(arg1) + (0x1E))) = 0U;
                    goto block_18;
                }
                (*(u8 *)((s8 *)(arg1) + (0x2B))) = 0U;
                (*(f32 *)((s8 *)(arg1) + (0xC))) = temp_f0_4;
                return;
            }
block_18:
            (*(f32 *)((s8 *)(arg1) + (0xC))) = (f32) ((*(f32 *)(arg1)) / (f32) (s32) (*(s16 *)((s8 *)(arg1) + (0x1C))));
            if ((*(f32 *)((s8 *)(arg1) + (8))) != 0.0f) {
                (*(f32 *)((s8 *)(arg1) + (0xC))) = (f32) ((f64) (*(f32 *)((s8 *)(arg1) + (0xC))) + fabs((f64) (((f32) (func_80003b60() & 0x7F) - 64.0f) / (64.0f / (*(f32 *)((s8 *)(arg1) + (8)))))));
            }
        } else {
            (*(f32 *)((s8 *)(arg1) + (0xC))) = 0.0f;
            (*(u8 *)((s8 *)(arg1) + (0x2B))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (0x1E))) = 0U;
            (*(f32 *)((s8 *)(arg1) + (0x10))) = 0.0f;
            (*(u8 *)((s8 *)(arg1) + (0x28))) = 0U;
        }
    }
}
