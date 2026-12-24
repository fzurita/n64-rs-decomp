/* @rodata_f32 0x3f800000=ovl0_D_80099c7c */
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

typedef struct M2cAutoStruct_ovl0_func_800e3cf4_arg0 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800e3cf4_arg0;
typedef struct M2cAutoStruct_ovl0_func_800e3cf4_arg3 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800e3cf4_arg3;

extern f32 func_800188a4();
extern f32 func_80018960();
s32 ovl0_func_800e3cf4(M2cAutoStruct_ovl0_func_800e3cf4_arg0 *arg0, f32 arg1, f32 arg2, M2cAutoStruct_ovl0_func_800e3cf4_arg3 *arg3) {
    f32 sp10[3];
    f32 *temp_s0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f24;
    f32 temp_f4;
    s32 var_v0;
    temp_f4 = arg3->f_0x0 - arg0->f_0x0;
    sp10[0] = temp_f4;
    sp10[1] = arg3->f_0x4 - arg0->f_0x4;
    temp_f0 = arg3->f_0x8 - arg0->f_0x8;
    temp_f24 = (temp_f4 * temp_f4) + (temp_f0 * temp_f0);
    sp10[2] = temp_f0;
    if ((arg1 * arg1) < temp_f24) {
        return 0;
    }
    temp_s0 = (unsigned char *)(arg0) + 0xC;
    temp_f22 = func_80018960(temp_s0, sp10);
    temp_f20 = func_800188a4(temp_s0);
    temp_f22_2 = temp_f22 / (temp_f20 * func_800188a4(sp10));
    if (!(temp_f24 < 1.0f) || (var_v0 = 1, !(temp_f22_2 >= 0.0f))) {
        var_v0 = 0;
        if (!(temp_f22_2 < arg2)) {
            var_v0 = 1;
        }
    }
    return var_v0;
}
