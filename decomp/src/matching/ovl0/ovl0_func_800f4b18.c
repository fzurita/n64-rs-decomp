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
extern s32 ovl0_func_800b8eb8(s32, s32);
extern s32 ovl0_func_800b8f2c(s32, s32);
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b9150(void *);
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800f4bb0();
extern s32 ovl0_D_8009a8f4;
void ovl0_func_800f4b18(void) {
    ovl0_func_800b8eb8(1, 6);
    ovl0_func_800b8e0c(6, 1);
    ovl0_func_800b8e0c(0x27, 1);
    ovl0_func_800b9150(&ovl0_D_8009a8f4);
    ovl0_func_800b95e8(0x5A, 0.5f);
    ovl0_func_800b95e8(0x235, 0.0f);
    ovl0_func_800b8eb8(0xD, 1);
    ovl0_func_800b9130(&ovl0_func_800f4bb0, 2.0f);
    ovl0_func_800b8f7c(1);
    ovl0_func_800b8f2c(0, 2);
    ovl0_func_800b8e0c(0x6E, 1);
}
