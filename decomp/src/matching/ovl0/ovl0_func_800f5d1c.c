/* @rodata_f32 0x3f800000=ovl0_D_8009a9f4 */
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

extern s32 ovl0_func_800b8ee8();
extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern s32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_D_800fec70;
extern s32 ovl0_D_800fec74;
s32 ovl0_func_800f5d1c(void) {
    if ((ovl0_func_800b8ee8(2) >= 4) && (ovl0_D_800fec70 == 0)) {
        ovl0_D_800fec70 = 1;
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x11, 1.0f);
        ovl0_func_800b95e8(0xDD, 1.0f);
        ovl0_func_800b95e8(0x14B, 0.5f);
    }
    if ((ovl0_func_800b8ee8(4) >= 9) && (ovl0_D_800fec74 == 0)) {
        ovl0_D_800fec74 = 1;
        ovl0_func_800b9038();
        ovl0_func_800b8f7c(1);
        ovl0_func_800b8f7c(3);
    }
    return 0;
}
