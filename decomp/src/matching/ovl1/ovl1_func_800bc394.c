/* @rodata_f32 0x437e0000=ovl1_D_8009a170 0x4f000000=ovl1_D_8009a174 */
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

extern void func_800779e4();
void ovl1_func_800bc394(f32 arg0) {
    f32 temp_f0;
    s32 temp_s0;
    s32 var_s0;

    temp_f0 = arg0 * 254.0f;
    var_s0 = (u32) temp_f0;
    temp_s0 = var_s0 & 0xFF;
    func_800779e4(8, 1, temp_s0);
    func_800779e4(8, 2, temp_s0);
    func_800779e4(8, 3, temp_s0);
}
