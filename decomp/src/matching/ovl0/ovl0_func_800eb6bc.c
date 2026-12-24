/* @rodata_f32 0x3f800000=ovl0_D_8009a1f8 */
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

void ovl0_func_800eb6bc(void *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4) {
    f32 temp_f0;
    f32 temp_f0_2;
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x112)));
    if (temp_v1 == 1) {
        temp_a0 = (unsigned char *)(arg0) + 8;
        if (arg4 == temp_v1) {
            (*(f32 *)((s8 *)(temp_a0) + (0x50))) = (f32) ((*(f32 *)((s8 *)(temp_a0) + (0x48))) * arg1);
        } else {
            (*(f32 *)((s8 *)(temp_a0) + (0x50))) = arg1;
        }
        if ((*(f32 *)((s8 *)(temp_a0) + (0x50))) < arg2) {
            (*(f32 *)((s8 *)(temp_a0) + (0x50))) = arg2;
        }
        temp_f0 = (*(f32 *)((s8 *)(temp_a0) + (0x50))) - (*(f32 *)((s8 *)(temp_a0) + (0x48)));
        (*(f32 *)((s8 *)(temp_a0) + (0x4C))) = (*(f32 *)((s8 *)(temp_a0) + (0x48)));
        (*(f32 *)((s8 *)(temp_a0) + (0x54))) = temp_f0;
        if (temp_f0 != 0.0f) {
            (*(f32 *)((s8 *)(temp_a0) + (0x58))) = 0.0f;
            if (arg3 > 0.0f) {
                (*(f32 *)((s8 *)(temp_a0) + (0x5C))) = (f32) (1.0f / arg3);
                return;
            }
            temp_f0_2 = (*(f32 *)((s8 *)(temp_a0) + (0x50)));
            (*(f32 *)((s8 *)(temp_a0) + (0x48))) = temp_f0_2;
            (*(f32 *)((s8 *)(temp_a0) + (0x2C))) = (f32) (temp_f0_2 / (*(f32 *)((s8 *)((*(s32 **)((s8 *)(temp_a0) + (0x24)))) + (0x24))));
        }
    }
}
