/* @rodata_f32 0x3f800000=ovl0_D_8009a9f0 */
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
extern s32 ovl0_func_800b8f14(s32, u8);
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b9150(void *);
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b962c(void *, s32);
extern void ovl0_func_800b9664(s32);
extern void ovl0_func_800f5cb0(void);
extern s32 ovl0_D_8009a9d0;
extern s32 ovl0_D_8009a9d8;
void ovl0_func_800f5a1c(void) {
    ovl0_func_800b8e0c(0x32, 1);
    ovl0_func_800b8f7c(2);
    ovl0_func_800b9150(&ovl0_D_8009a9d0);
    ovl0_func_800b95e8(0xE, 1.5f);
    ovl0_func_800b95e8(0xF, 1.0f);
    ovl0_func_800b95e8(0x147, 0.0f);
    ovl0_func_800b95e8(0x23E, 0.0f);
    ovl0_func_800b95e8(0x148, 0.0f);
    ovl0_func_800b95e8(0xDC, 0.0f);
    ovl0_func_800b95e8(0x149, 1.0f);
    ovl0_func_800b95e8(0x2A3, 8.0f);
    ovl0_func_800b8e0c(0x6E, 1);
    ovl0_func_800b9664(0);
    ovl0_func_800b962c(&ovl0_D_8009a9d8, 0);
    ovl0_func_800b8f14(0, 0);
    ovl0_func_800b9130(&ovl0_func_800f5cb0, 10.0f);
}
