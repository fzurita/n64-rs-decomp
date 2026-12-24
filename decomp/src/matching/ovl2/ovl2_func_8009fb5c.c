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

extern void ovl2_func_8009b4bc(void);
extern s32 ovl2_D_800a1ba0;

void ovl2_func_8009fb5c(void) {
    s32 temp_v0;
    s32 var_a0;
    void *temp_v1;

    var_a0 = 0;
    do {
        temp_v0 = var_a0 & 0xFFFF;
        var_a0 += 1;
        temp_v1 = (s32 *)((unsigned char *)&ovl2_D_800a1ba0 + (temp_v0 * 0x14));
        (*(s8 *)((s8 *)(temp_v1) + 0x12)) = 0;
        (*(s32 *)(temp_v1)) = 0;
    } while ((u32)(var_a0 & 0xFFFF) < 0x10U);
    ovl2_func_8009b4bc();
}
