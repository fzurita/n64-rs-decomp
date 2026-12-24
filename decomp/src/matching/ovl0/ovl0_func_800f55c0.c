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

extern s32 ovl0_func_800b8ee8(s32);
extern void ovl0_func_800b95e8(s32, f32);
void ovl0_func_800f55c0(void) {
    if (ovl0_func_800b8ee8(0x1E) >= 3) {
        ovl0_func_800b95e8(0x33, 0.5f);
    } else {
        ovl0_func_800b95e8(0x33, 0.5f);
        ovl0_func_800b95e8(0x2A1, 0.0f);
    }
}
