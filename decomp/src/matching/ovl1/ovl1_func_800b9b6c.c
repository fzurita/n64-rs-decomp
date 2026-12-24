/* @rodata_f32 0x42340000=ovl1_D_80099f58 0x3df00000=ovl1_D_80099f5c 0x42bb8000=ovl1_D_80099f60 */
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

extern s32 func_80012998(s32, s32, s32);
extern void func_800129b4(s32);
extern s32 func_800129c4(s32);
extern s32 func_800129d4(s32);
extern u32 func_80012a50(s32);
extern u8 func_80012a78(s32);
extern void func_80017e0c(void *);
extern s32 func_80058fec(s32);
extern void func_80077130(s32, s32, s32, s32);
extern void func_800799e0(s32, s32);
extern f32 ovl1_D_800c0864;
extern s32 ovl1_D_800c0868;
extern HalView ovl1_D_800c0880;
extern s32 D_8012946c;

void ovl1_func_800b9b6c(void) {
    ovl1_D_800c0880.f10 = 0x280;
    ovl1_D_800c0880.f14 = 0x1E0;
    ovl1_D_800c0880.f18 = 0x140;
    ovl1_D_800c0880.f04 = 0;
    ovl1_D_800c0880.f08 = 0;
    ovl1_D_800c0880.f0C = 0;
    ovl1_D_800c0880.f1C = 0xF0;
    ovl1_D_800c0880.f20 = 45.0f;
    ovl1_D_800c0880.f24 = 0.1171875f;
    ovl1_D_800c0880.f28 = 93.75f;
    func_800129b4(1);
    func_800129d4(1);
    func_800129c4(1);
    func_80012998(0, 0, 0);
    func_80012a50(0);
    func_80012a78(0);
    func_80017e0c(&ovl1_D_800c0880.f2C);
    ovl1_D_800c0864 = 0.0f;
    D_8012946c = 0;
    ovl1_D_800c0868 = func_80058fec(0x10);
    func_80077130(ovl1_D_800c0868, 9, 0xF, 0x94);
    func_800799e0(9, 0x14);
}
