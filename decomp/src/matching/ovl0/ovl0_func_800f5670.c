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
extern void ovl0_func_800b9664(s32);
extern void ovl0_func_800f56f4(void);
extern void ovl0_func_800f5748(void);
extern s32 ovl0_D_8009a960;
void ovl0_func_800f5670(void) {
    ovl0_func_800b9150(&ovl0_D_8009a960);
    ovl0_func_800b95e8(0x238, 0.0f);
    ovl0_func_800b95e8(0x30, 0.0f);
    ovl0_func_800b95e8(0x142, 0.0f);
    ovl0_func_800b9130(&ovl0_func_800f56f4, 2.0f);
    ovl0_func_800b9130(&ovl0_func_800f5748, 7.0f);
    ovl0_func_800b9664(3);
    ovl0_func_800b8e0c(0x6F, 1);
}
