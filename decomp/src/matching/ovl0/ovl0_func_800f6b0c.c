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

extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern void ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_D_8009aa88;
void ovl0_func_800f6b0c(void) {
    ovl0_func_800b95e8(0x26C, 0.0f);
    ovl0_func_800b95e8(0x15C, 0.0f);
    ovl0_func_800b9244(&ovl0_D_8009aa88, 0.5f, 0, 5.0f);
}
