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

extern void ovl0_func_800b9648();
extern s32 ovl0_D_8009aa70;
extern s32 ovl0_D_800fecb0;
extern f32 ovl0_D_800fecb8;
s32 ovl0_func_800f6a54(void) {
    ovl0_D_800fecb8 = 0.0f;
    ovl0_D_800fecb0 = 0;
    ovl0_func_800b9648(&ovl0_D_8009aa70, 0);
    return 0;
}
