/* @rodata_f32 0x420c0000=ovl0_D_8009aae4 0x41700000=ovl0_D_8009aae8 0x40000000=ovl0_D_8009aaec */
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

extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b8ee8();
extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern f32 ovl0_func_800b94f4();
extern f32 ovl0_func_800b95e8();
extern s32 ovl0_D_8009aad4;
extern s32 ovl0_D_800fecc0;
extern s32 ovl0_D_800fecc4;
extern s32 ovl0_D_800fecc8;
extern s32 ovl0_D_800feccc;
s32 ovl0_func_800f6dbc(void) {
    if ((ovl0_D_800fecc0 == 0) && (ovl0_func_800b8ee8(5) > 0)) {
        ovl0_D_800fecc0 = 1;
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x164, 0);
    }
    if (ovl0_func_800b8e68(0xD) > 0) {
        ovl0_func_800b9038();
        ovl0_func_800b8f7c(1);
    }
    if ((ovl0_func_800b94f4(&ovl0_D_8009aad4) < 35.0f) && (ovl0_D_800fecc4 == 0)) {
        ovl0_D_800fecc4 = 1;
        ovl0_func_800b95e8(0xB, 0);
    }
    if ((ovl0_func_800b94f4(&ovl0_D_8009aad4) < 15.0f) && (ovl0_D_800fecc8 == 0)) {
        ovl0_D_800fecc8 = 1;
        ovl0_func_800b95e8(0x1A, 0);
    }
    if ((ovl0_func_800b94f4(&ovl0_D_8009aad4) < 2.0f) && (ovl0_D_800feccc == 0)) {
        ovl0_D_800feccc = 1;
        ovl0_func_800b95e8(0x1C, 0);
    }
    return 0;
}
