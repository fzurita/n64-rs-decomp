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

extern s32 ovl0_func_800b8f7c(s32);
extern f32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_D_800fec50;
void ovl0_func_800f577c(void) {
    ovl0_D_800fec50 = 1;
    ovl0_func_800b95e8(0x27, 2.0f);
    ovl0_func_800b8f7c(3);
}
