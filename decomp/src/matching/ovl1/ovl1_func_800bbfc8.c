/* @rodata_f32 0x437e0000=ovl1_D_8009a13c 0x4f000000=ovl1_D_8009a140 */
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

extern void func_800779e4(s32, u8, u8);

void ovl1_func_800bbfc8(f32 arg0) {
    u8 alpha;
    u8 i;

    alpha = (u8)(u32)(arg0 * 254.0f);
    for (i = 0; i < 4; i++) {
        func_800779e4(5, i, alpha);
    }
    for (i = 2; i < 16; i++) {
        func_800779e4(8, i, alpha);
    }
}
