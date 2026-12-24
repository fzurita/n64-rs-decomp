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

typedef struct M2cAutoStruct_ovl0_func_800e3dfc_arg0 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800e3dfc_arg0;
typedef struct M2cAutoStruct_ovl0_func_800e3dfc_arg3 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800e3dfc_arg3;

extern f32 func_800188a4();
extern f32 func_80018960();
s32 ovl0_func_800e3dfc(M2cAutoStruct_ovl0_func_800e3dfc_arg0 *arg0, f32 arg1, f32 arg2, M2cAutoStruct_ovl0_func_800e3dfc_arg3 *arg3, f32 *arg4) {
    f32 sp10[3];
    f32 *temp_s0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f4;
    temp_f4 = arg3->f_0x0 - arg0->f_0x0;
    sp10[0] = temp_f4;
    sp10[1] = arg3->f_0x4 - arg0->f_0x4;
    temp_f0 = arg3->f_0x8 - arg0->f_0x8;
    sp10[2] = temp_f0;
    if (!((arg1 * arg1) < ((temp_f4 * temp_f4) + (temp_f0 * temp_f0)))) {
        temp_s0 = (unsigned char *)(arg0) + 0xC;
        temp_f22 = func_80018960(temp_s0, sp10);
        temp_f20 = func_800188a4(temp_s0);
        if (!((temp_f22 / (temp_f20 * func_800188a4(sp10))) < arg2)) {
            *arg4 = func_800188a4(sp10);
            return 1;
        }
    }
    return 0;
}
