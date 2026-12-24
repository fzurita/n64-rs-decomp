/* @rodata_f32 0x3f000000=ovl0_D_8009a958 */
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
extern s32 ovl0_func_800b8f2c(s32, s32);
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800f4d84(void);
void ovl0_func_800f4d20(void) {
    ovl0_func_800b9130(&ovl0_func_800f4d84, 5.0f);
    ovl0_func_800b95e8(4, 0.5f);
    ovl0_func_800b95e8(0x236, 0.5f);
    ovl0_func_800b8f2c(0, 3);
    ovl0_func_800b8e0c(0x28, 1);
}
