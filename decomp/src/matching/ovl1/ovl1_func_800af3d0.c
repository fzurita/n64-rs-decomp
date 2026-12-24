/* @rodata_f32 0x3f800000=ovl1_D_80099484 */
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

extern s32 ovl1_D_800c0970;
void ovl1_func_800af3d0(void) {
    s32 temp_v0;
    s32 var_a0;
    void *temp_v1;

    var_a0 = 0;
    do {
        temp_v0 = var_a0 & 0xFF;
        var_a0 += 1;
        temp_v1 = (s32 *)((unsigned char *)&ovl1_D_800c0970 + (temp_v0 * 0x48));
        (*(s32 *)(temp_v1)) = 0;
        (*(s16 *)((s8 *)(temp_v1) + (4))) = 0;
        (*(s16 *)((s8 *)(temp_v1) + (6))) = 0;
        (*(f32 *)((s8 *)(temp_v1) + (8))) = 1.0f;
        (*(s32 *)((s8 *)(temp_v1) + (0xC))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (0x14))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (0x16))) = 0;
        (*(s32 *)((s8 *)(temp_v1) + (0x18))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (0x20))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (0x21))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (0x41))) = 3;
        (*(f32 *)((s8 *)(temp_v1) + (0x1C))) = 1.0f;
        (*(s8 *)((s8 *)(temp_v1) + (0x15))) = 1;
        (*(s32 *)((s8 *)(temp_v1) + (0x44))) = 0;
    } while ((u32) (var_a0 & 0xFF) < 3U);
}
