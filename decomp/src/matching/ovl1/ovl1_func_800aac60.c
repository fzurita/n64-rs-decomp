/* @rodata_f32 0x3f200000=ovl1_D_80097284 */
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

extern s32 func_8001700c(void *, void *);
extern s32 func_80017e4c(s32 *, f32, f32, f32);
extern s32 func_800180f0(void *, f32, f32, f32);
extern s32 ovl1_D_800bfa60;
extern s32 ovl1_D_800bfe4c;
s32 *ovl1_func_800aac60(f32 arg0) {
    func_800180f0(&ovl1_D_800bfa60, 0.625f, 0.625f, 1.0f);
    func_80017e4c(&ovl1_D_800bfa60, 0.0f, arg0, 0.0f);
    func_8001700c(&ovl1_D_800bfe4c, &ovl1_D_800bfa60);
    return &ovl1_D_800bfa60;
}
