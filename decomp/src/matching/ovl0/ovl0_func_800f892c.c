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
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern s32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_func_800f8a84(f32);
extern s32 ovl0_D_800fed38;
s32 ovl0_func_800f892c(f32 arg0) {
    if (ovl0_func_800b8e68(0x51) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.0f);
    }
    if (ovl0_func_800b8ee8(0x14) >= 7) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.0f);
    }
    if (ovl0_func_800b8ee8(0x1F) >= 3) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x5D, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.0f);
    }
    if (ovl0_func_800b8ee8(0xA) >= 4) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x1D0, 0.0f);
    }
    if ((ovl0_func_800b8ee8(0x20) > 0) && (ovl0_func_800b8ee8(0x1E) >= 3) && (ovl0_func_800b8e68(0x61) == 1)) {
        ovl0_func_800b9038();
    }
    if (ovl0_D_800fed38 != 0) {
        ovl0_func_800f8a84(arg0);
    }
    return 0;
}
