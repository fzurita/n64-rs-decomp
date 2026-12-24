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
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9150(void *);
extern f32 ovl0_func_800b937c(void *, void *);
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b962c(void *, s32);
extern void ovl0_func_800b9664(s32);
extern s32 ovl0_D_8009ad80;
extern s32 ovl0_D_8009ad90;
extern s32 ovl0_D_8009ada4;
extern s32 ovl0_D_8009adbc;
extern s32 ovl0_D_8009add0;
extern s32 ovl0_D_800fedd0;
extern s32 ovl0_D_800fedd8;
void ovl0_func_800fae1c(void) {
    ovl0_func_800b9150(&ovl0_D_8009ad80);
    ovl0_func_800b95e8(0x126, 1.5f);
    ovl0_func_800b95e8(0x127, 0.0f);
    ovl0_func_800b95e8(0x137, 2.0f);
    ovl0_func_800b8f7c(2);
    ovl0_func_800b937c(&ovl0_D_8009ad90, &ovl0_D_8009ada4);
    ovl0_func_800b937c(&ovl0_D_8009adbc, &ovl0_D_8009ada4);
    ovl0_D_800fedd8 = 1;
    ovl0_func_800b8e0c(0x78, 1);
    ovl0_D_800fedd0 = 2;
    ovl0_func_800b962c(&ovl0_D_8009add0, 2);
    ovl0_func_800b9664(4);
}
