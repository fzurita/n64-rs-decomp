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
extern s32 ovl0_D_8009a9a4;
extern s32 ovl0_D_8009a9b4;
void ovl0_func_800f5748(void) {
    ovl0_func_800b8c60(&ovl0_D_8009a9a4, 2);
    ovl0_func_800b8c60(&ovl0_D_8009a9b4, 2);
}
