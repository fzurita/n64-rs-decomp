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

extern s32 ovl0_func_800b8e0c();
extern s32 ovl0_func_800b8eb8();
extern s32 ovl0_func_800b9150();
extern f32 ovl0_func_800b95e8();
extern s32 ovl0_D_8009a920;
void ovl0_func_800f4f44(void) {
    ovl0_func_800b8e0c(0x13, 1);
    ovl0_func_800b8e0c(0x14, 1);
    ovl0_func_800b8eb8(0x17, 1);
    ovl0_func_800b9150(&ovl0_D_8009a920);
    ovl0_func_800b95e8(5, 0);
    ovl0_func_800b8eb8(6, 1);
    ovl0_func_800b8e0c(0x6F, 1);
}
