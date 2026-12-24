/* @rodata_f64 0x3fd6666660000000=ovl0_D_80096ee8 */
/* @rodata_f32 0x43340000=ovl0_D_80096ef0,ovl0_D_80096ef8 */
/* @rodata_f32 0x428c0000=ovl0_D_80096ef4,ovl0_D_80096efc */
/* @rodata_f32 0xc28c0000=ovl0_D_80096f00 */
/* @rodata_f32 0x43b40000=ovl0_D_80096f04,ovl0_D_80096f08 */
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

extern double fabs(double);

f32 ovl0_func_800ad2f0(f32 arg0, f32 arg1, f32 arg2) {
    if (fabs(arg1 - arg0) > 0.35f) {
        if (arg0 < arg1) {
            if (arg1 - arg0 > 180.0f) {
                arg0 += arg2 * -70.0f;
            } else {
                arg0 += arg2 * 70.0f;
            }
        } else {
            if (arg0 - arg1 > 180.0f) {
                arg0 += arg2 * 70.0f;
            } else {
                arg0 += arg2 * -70.0f;
            }
        }
        if (arg0 < 0.0f) {
            arg0 += 360.0f;
        } else if (arg0 > 360.0f) {
            arg0 -= 360.0f;
        }
    } else {
        arg0 = arg1;
    }
    return arg0;
}
