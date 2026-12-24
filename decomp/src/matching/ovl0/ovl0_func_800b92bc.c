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

extern s32 func_8003750c();
extern s32 func_8003eed8();
extern s32 ovl0_func_800eb004(void *, void *, f32, f32, f32, f32, f32);
s32 ovl0_func_800b92bc(s32 arg0, s32 arg1) {
    f32 var_f2;
    f32 var_f4;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0_2 = func_8003eed8();
    if (temp_v0_2 != NULL) {
        if ((*(u16 *)((s8 *)(temp_v0_2) + (6))) != 0xFFFF) {
            temp_v0 = func_8003eed8(arg1);
            if (temp_v0 != NULL) {
                temp_a0 = (*(s32 **)((s8 *)(func_8003750c((*(u16 *)((s8 *)(temp_v0_2) + (6))))) + (0x10)));
                if (temp_a0 != NULL) {
                    if ((*(u8 *)((s8 *)(temp_a0) + (0x112))) == 1) {
                        var_f4 = (*(f32 *)((s8 *)(temp_a0) + (0x4C)));
                        var_f2 = (*(f32 *)((s8 *)(temp_a0) + (0x50)));
                    } else {
                        var_f2 = 0.0f;
                        var_f4 = 0.0f;
                    }
                    return ovl0_func_800eb004(temp_a0, temp_v0, var_f2, 0.0f, 0.0f, 0.0f, var_f4) & 0xFF;
                }
                goto block_8;
            }
        }
        return 0;
    }
block_8:
    return 0;
}
