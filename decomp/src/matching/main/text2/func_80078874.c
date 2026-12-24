/* @rodata_f32 0x41f00000=D_80034c9c 0x437f0000=D_80034ca0,D_80034ca4,D_80034ca8 0x4f000000=D_80034cac,D_80034cb0 */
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

extern void func_800779e4(u32, u32, u8);
void func_80078874(void *arg0, f32 arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s8 temp_v1;

    temp_v1 = (*(s8 *)((s8 *)(arg0) + (1)));
    if ((temp_v1 != 0) && ((var_a3 = temp_v1 * (*(u8 *)((s8 *)(arg0) + (0xE))), temp_f2 = (*(f32 *)((s8 *)(arg0) + (4))) + ((f32) var_a3 * arg2 * 30.0f), (*(f32 *)((s8 *)(arg0) + (4))) = temp_f2, (temp_f2 < 0.0f)) || (temp_f2 > 255.0f))) {
        (*(s8 *)((s8 *)(arg0) + (1))) = 0;
        if ((*(f32 *)((s8 *)(arg0) + (4))) < 0.0f) {
            (*(f32 *)((s8 *)(arg0) + (4))) = 0.0f;
        }
        if ((*(f32 *)((s8 *)(arg0) + (4))) > 255.0f) {
            (*(f32 *)((s8 *)(arg0) + (4))) = 255.0f;
        }
    }
    func_800779e4((*(u8 *)((s8 *)(arg0) + 8)), (*(u8 *)((s8 *)(arg0) + 9)), (u8)(u32)(arg1 * (255.0f - (*(f32 *)((s8 *)(arg0) + 4)))));
    func_800779e4((*(u8 *)((s8 *)(arg0) + 8)), (*(u8 *)((s8 *)(arg0) + 9)) + 1, (u8)(u32)(arg1 * (*(f32 *)((s8 *)(arg0) + 4))));
}
