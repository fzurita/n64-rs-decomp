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

extern s32 ovl0_func_800b9150(void *);
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664(s32);
extern s32 ovl0_D_8009a8b4;
void ovl0_func_800f45e4(void) {
    ovl0_func_800b95e8(0x11D, 0.0f);
    ovl0_func_800b95e8(0x1E3, 0.5f);
    ovl0_func_800b9150(&ovl0_D_8009a8b4);
    ovl0_func_800b9664(3);
}
