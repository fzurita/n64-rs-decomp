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

s32 func_8007a2b0(void) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;

    var_a0 = 0;
    do {
        temp_v0 = var_a0 & 0xFFFF;
        var_a0 += 1;
        temp_v1 = temp_v0 * 0x14;
        (*(s32 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4AA0))) = 0;
        (*(s32 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4A9C))) = 0;
        (*(s32 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4A98))) = 0;
        (*(s8 *)((s8 *)((temp_v1 + 0x80130000)) + (-0x4A90))) = 0;
    } while ((u32) (var_a0 & 0xFFFF) < 0x20U);
    return 1;
}
