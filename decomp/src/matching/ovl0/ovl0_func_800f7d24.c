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
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern f32 ovl0_func_800b95e8();
s32 ovl0_func_800f7d24(void) {
    if (ovl0_func_800b8ee8(0x63) >= 6) {
        ovl0_func_800b9038();
        ovl0_func_800b95e8(0x21D, 0);
    }
    if (ovl0_func_800b8ee8(0x33) >= 0xA) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x55, 0);
    }
    return 0;
}
