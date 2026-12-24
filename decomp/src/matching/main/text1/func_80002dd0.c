/* @rodata_f32 0x41855555=D_80000450 0x41a00000=D_80000454 */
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

extern u8 D_80101b10;
f32 func_80002dd0(void) {
    f32 var_f0;

    var_f0 = 16.666666f;
    if (D_80101b10 == 1) {
        var_f0 = 20.0f;
    }
    return var_f0;
}
