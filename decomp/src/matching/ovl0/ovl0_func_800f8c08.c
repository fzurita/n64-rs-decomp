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
extern s32 ovl0_func_800b9150();
extern f32 ovl0_func_800b95e8();
extern void ovl0_func_800b962c();
extern void ovl0_func_800b9664();
extern s32 ovl0_D_8009ab94;
extern s32 ovl0_D_8009aba0;
extern s32 ovl0_D_800fed38;
void ovl0_func_800f8c08(void) {
    ovl0_func_800b9150(&ovl0_D_8009ab94);
    ovl0_func_800b95e8(0x1D1, 0);
    ovl0_func_800b9664(4);
    ovl0_func_800b8e0c(0x78, 1);
    ovl0_D_800fed38 = 0;
    ovl0_func_800b962c(&ovl0_D_8009aba0, 0);
}
