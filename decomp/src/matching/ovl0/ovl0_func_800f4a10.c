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
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b9150(void *);
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800f4dec();
extern void ovl0_func_800f4e08();
extern void ovl0_func_800f4e28();
extern void ovl0_func_800f5004();
extern s32 ovl0_D_8009a910;
void ovl0_func_800f4a10(void) {
    ovl0_func_800b8e0c(0xB, 1);
    ovl0_func_800b8e0c(0xC, 1);
    ovl0_func_800b9150(&ovl0_D_8009a910);
    ovl0_func_800b95e8(0x1E8, 0.0f);
    ovl0_func_800b95e8(0x1E6, 0.0f);
    ovl0_func_800b95e8(0x156, 0.0f);
    ovl0_func_800b95e8(0x8D, 1.0f);
    ovl0_func_800b95e8(1, 0.0f);
    ovl0_func_800b95e8(0x13D, 0.0f);
    ovl0_func_800b95e8(0x8E, 0.0f);
    ovl0_func_800b9130(&ovl0_func_800f4e28, 15.0f);
    ovl0_func_800b9130(&ovl0_func_800f4e08, 16.0f);
    ovl0_func_800b9130(&ovl0_func_800f5004, 20.0f);
    ovl0_func_800b8e0c(0x6F, 0);
    ovl0_func_800b9130(&ovl0_func_800f4dec, 6.0f);
}
