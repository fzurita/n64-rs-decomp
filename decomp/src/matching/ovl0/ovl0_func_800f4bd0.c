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

extern s32 ovl0_func_800b8e0c(s32, u8);
extern s32 ovl0_func_800b9130(void *, f32);
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800f4c0c();
void ovl0_func_800f4bd0(void) {
    ovl0_func_800b95e8(0x101, 0.0f);
    ovl0_func_800b9130(&ovl0_func_800f4c0c, 6.0f);
    ovl0_func_800b8e0c(0x21, 1);
}
