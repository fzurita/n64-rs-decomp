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

extern f32 ovl0_func_800b937c();
extern s32 ovl0_D_8009a96c;
extern s32 ovl0_D_8009a978;
extern s32 ovl0_D_8009a98c;
extern s32 ovl0_D_8009a998;
void ovl0_func_800f56f4(void) {
    ovl0_func_800b937c(&ovl0_D_8009a96c, &ovl0_D_8009a978);
    ovl0_func_800b937c(&ovl0_D_8009a98c, &ovl0_D_8009a978);
    ovl0_func_800b937c(&ovl0_D_8009a998, &ovl0_D_8009a978);
}
