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

extern s32 ovl0_func_800b95e8(s32, f32);
void ovl0_func_800f8d14(void) {
    ovl0_func_800b95e8(0x1E6, 0.0f);
    ovl0_func_800b95e8(0x256, 0.0f);
}
