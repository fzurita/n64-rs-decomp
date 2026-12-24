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

extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern s32 ovl0_D_8009abd4;
void ovl0_func_800f8d4c(void) {
    ovl0_func_800b9244(&ovl0_D_8009abd4, 0.0f, 0, 2.0f);
    ovl0_func_800b8f7c(1);
}
