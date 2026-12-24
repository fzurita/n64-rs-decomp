/* @rodata_f32 0x3f800000=D_80034ed0 */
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

extern s32 D_8013527c;
void func_80081640(u16 arg0) {
    void *temp_v1;

    temp_v1 = D_8013527c + (arg0 * 0x68);
    (*(s8 *)((s8 *)(temp_v1) + (0x5C))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x50))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x58))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x4C))) = 0;
    (*(f32 *)((s8 *)(temp_v1) + (0x54))) = 1.0f;
    (*(s8 *)(temp_v1)) = 1;
    (*(u16 *)((s8 *)(temp_v1) + (0x48))) = (u16) (*(u16 *)((s8 *)(temp_v1) + (0x20)));
}
