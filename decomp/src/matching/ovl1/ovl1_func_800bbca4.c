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

extern u8 ovl1_D_800c0730;
void ovl1_func_800bbca4(void) {
    (*(u8 *)(&ovl1_D_800c0730)) = 0;
    (*(s8 *)((s8 *)(&ovl1_D_800c0730) + (1))) = 0;
    (*(s32 *)((s8 *)(&ovl1_D_800c0730) + (4))) = 0;
}
