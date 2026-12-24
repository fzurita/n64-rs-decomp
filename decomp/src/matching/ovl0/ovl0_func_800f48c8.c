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

extern s32 ovl0_func_800b8c60();
extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b8ee8();
extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern s32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_D_8009a8c4;
extern s32 ovl0_D_8009a8d8;
extern s32 ovl0_D_800fec40;
s32 ovl0_func_800f48c8(void) {
    if ((ovl0_func_800b8e68(4) > 0) && (ovl0_D_800fec40 == 0)) {
        ovl0_D_800fec40 = 1;
        ovl0_func_800b9004();
        ovl0_func_800b8c60(&ovl0_D_8009a8c4, 0x1869F);
        ovl0_func_800b8c60(&ovl0_D_8009a8d8, 0x1869F);
        ovl0_func_800b95e8(0x140, 0.0f);
        ovl0_func_800b95e8(0x14B, 0.5f);
    }
    if ((ovl0_func_800b8e68(0x12) > 0) && (ovl0_D_800fec40 == 0)) {
        ovl0_D_800fec40 = 1;
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x237, 0.0f);
        ovl0_func_800b95e8(6, 0.0f);
        ovl0_func_800b95e8(0x5D, 0.5f);
    }
    if (ovl0_func_800b8ee8(0x16) > 0) {
        ovl0_func_800b8f7c(2);
        ovl0_func_800b8f7c(3);
        ovl0_func_800b8f7c(4);
        ovl0_func_800b9038();
        ovl0_func_800b95e8(7, 0.0f);
    }
    if ((ovl0_func_800b8e68(0x15) > 0) && (ovl0_D_800fec40 == 0)) {
        ovl0_D_800fec40 = 1;
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x56, 0.0f);
        ovl0_func_800b95e8(0x5D, 0.5f);
    }
    return 0;
}
