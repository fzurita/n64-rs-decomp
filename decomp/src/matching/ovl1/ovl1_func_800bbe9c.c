/* @rodata_f32 0x437f0000=ovl1_D_8009a130 0x4f000000=ovl1_D_8009a134 0x42fe0000=ovl1_D_8009a138 */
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

typedef struct BarLayer {
    u8 pad00[0x1C];
    f32 f1C;
    u8 pad20[0x04];
    f32 f24;
    u8 pad28[0x07];
    u8 f2F;
} BarLayer;

extern void func_800590cc(s32, BarLayer *, s32);
extern void ovl1_func_800a576c(s32, s32, BarLayer *, f32);
extern BarLayer *ovl1_D_800c1258;

void ovl1_func_800bbe9c(s32 arg0, f32 arg1, f32 arg2, u8 arg3) {
    u8 alpha;
    BarLayer *b0 = &ovl1_D_800c1258[0];
    BarLayer *b1 = &ovl1_D_800c1258[1];

    b0->f24 = (f32)arg3 / 127.0f;
    alpha = (u8)(arg1 * 255.0f);
    b1->f2F = alpha;
    b0->f2F = alpha;
    b1->f1C = arg2;
    b0->f1C = arg2;
    func_800590cc(arg0, b0, (arg1 != 0.0f && b0->f24 != 0.0f) ? 1 : 0);
    func_800590cc(arg0, b1, (arg1 != 0.0f) ? 1 : 0);
    ovl1_func_800a576c(arg0, arg0, &ovl1_D_800c1258[2], 0.0f);
}
