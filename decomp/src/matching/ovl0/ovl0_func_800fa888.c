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

extern s32 ovl0_func_800b9150();
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b962c();
extern s32 ovl0_D_8009ad24;
extern s32 ovl0_D_8009ad2c;
void ovl0_func_800fa888(void) {
    ovl0_func_800b9150(&ovl0_D_8009ad24);
    ovl0_func_800b95e8(0x8D, 0.0f);
    ovl0_func_800b95e8(0x13D, 0.5f);
    ovl0_func_800b95e8(1, 0.0f);
    ovl0_func_800b95e8(2, 0.0f);
    ovl0_func_800b95e8(3, 0.0f);
    ovl0_func_800b95e8(0x13F, 0.0f);
    ovl0_func_800b962c(&ovl0_D_8009ad2c, 1);
}
