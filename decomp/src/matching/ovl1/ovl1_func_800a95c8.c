/* @rodata_f32 0x42340000=ovl1_D_800970a4 0x3df00000=ovl1_D_800970a8 0x429c4000=ovl1_D_800970ac */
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

typedef struct {
    s32 f00, f04, f08, f0C;
    s32 f10, f14, f18, f1C;
    f32 f20, f24, f28;
    s32 f2C;
} HalView;

extern s32 func_8001296c(s32, s32, s32);
extern s32 func_80012988(s32);
extern u32 func_80012a50(s32);
extern s32 func_8003db14(void *);
extern s32 func_80058fec(s32);
extern void func_80077130(s32, s32, s32, s32);
extern s32 ovl1_D_80097090;
extern s32 ovl1_D_800bfe10;
extern s32 ovl1_D_800bfe14;
extern HalView ovl1_D_800bfe20;
extern s32 ovl1_D_800bfe7c;

void ovl1_func_800a95c8(void) {
    ovl1_D_800bfe20.f10 = 0x280;
    ovl1_D_800bfe20.f14 = 0x12C;
    ovl1_D_800bfe20.f18 = 0x140;
    ovl1_D_800bfe20.f04 = 0;
    ovl1_D_800bfe20.f08 = 0;
    ovl1_D_800bfe20.f0C = 0;
    ovl1_D_800bfe20.f1C = 0x96;
    ovl1_D_800bfe20.f20 = 45.0f;
    ovl1_D_800bfe20.f24 = 0.1171875f;
    ovl1_D_800bfe20.f28 = 78.125f;
    func_80012a50(0);
    func_8001296c(0, 0, 0);
    func_80012988(1);
    ovl1_D_800bfe10 = func_80058fec(8);
    ovl1_D_800bfe14 = func_80058fec(8);
    func_80077130(ovl1_D_800bfe10, 3, 1, 0x10);
    ovl1_D_800bfe7c = func_8003db14(&ovl1_D_80097090);
}
