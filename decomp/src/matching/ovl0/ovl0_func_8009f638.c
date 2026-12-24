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

extern f32 ovl0_func_8009e660();
extern u8 ovl0_D_800fd2d8;
void ovl0_func_8009f638(void) {
    (*(u8 *)(&ovl0_D_800fd2d8)) = 3;
    ovl0_func_8009e660(&ovl0_D_800fd2d8);
    (*(s32 *)((s8 *)(&ovl0_D_800fd2d8) + (0x4C))) = 0;
}
