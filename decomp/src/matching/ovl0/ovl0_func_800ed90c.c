/* @rodata_f32 0x3f8ccccd=ovl0_D_8009a340 */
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

extern void func_8008d91c(s32, s32, s32);
extern s32 ovl0_D_800fda08;
extern u16 ovl0_D_800fdb98;
extern f32 ovl0_D_800fe5dc;
extern s32 ovl0_D_800fe610;
s32 ovl0_func_800ed90c(void) {
    u16 *var_a0;
    s32 *var_a1;
    s32 var_a2;
    u16 temp_v1;

    var_a2 = 0;
    var_a0 = &ovl0_D_800fdb98;
    var_a1 = &ovl0_D_800fda08;
    do {
        temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1A)));
        var_a1 += 9;
        var_a2 += 1;
        *var_a0 = (u16)(*var_a0 & ~temp_v1);
        var_a0 += 1;
    } while (var_a2 <= 0);
    if (ovl0_D_800fe610 != 6) {
        ovl0_D_800fe610 = 6;
        func_8008d91c(0, 0x3E8, 0xFF);
        ovl0_D_800fe5dc = 1.1f;
    }
    return 1;
}
