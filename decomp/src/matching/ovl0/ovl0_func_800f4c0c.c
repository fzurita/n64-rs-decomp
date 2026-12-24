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

extern s32 ovl0_func_800b8eb8();
extern s32 ovl0_func_800b8f2c();
extern s32 ovl0_func_800b95e8(s32, f32);
void ovl0_func_800f4c0c(void) {
    ovl0_func_800b8f2c(0, 1);
    ovl0_func_800b95e8(0x28D, 0.0f);
    ovl0_func_800b95e8(0x11A, 0.2f);
    ovl0_func_800b95e8(0x103, 0.0f);
    ovl0_func_800b95e8(0x1EF, 0.0f);
    ovl0_func_800b8eb8(0xC, 1);
}
