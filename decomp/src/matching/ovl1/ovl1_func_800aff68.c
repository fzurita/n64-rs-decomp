/* @rodata_f32 0x42340000=ovl1_D_80099560 0x3df00000=ovl1_D_80099564 0x42bb8000=ovl1_D_80099568 0x3faccccd=ovl1_D_8009956c 0x43160000=ovl1_D_80099570 */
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

extern void func_800129b4(s32);
extern u32 func_80012a50(s32);
extern u8 func_80012a78(s32);
extern void func_80017e0c(void *);
extern u16 func_8004bbf8(void *);
extern s32 func_8004c218(s32);
extern s32 func_8004dbe0(void);
extern s32 func_80058fec(s32);
extern void func_80059118(s32, void *, s32);
extern u8 func_8005b4e0(s32, u8);
extern void func_80077130(s32, s32, s32, s32);
extern void func_800777f8(s32);
extern s32 func_800789ec(u16, u8, u8, s16, s16, u8, f32);
extern void *func_800799b0(s32, s32);
extern void func_800799e0(s32, s32);
extern void func_80079ba0(s32, s32, s32);
extern s32 func_80079bbc(void *);
extern void func_80079bc8(s32, s32, void *);
extern void ovl1_func_800a4954(f32);
extern s32 ovl1_func_800a4fe8(s32);
extern s16 ovl1_func_800bbc5c(s16);
extern s32 ovl1_D_8009954c;
extern s32 ovl1_D_800bdc60;
extern u8 ovl1_D_800bdc64;
extern s32 ovl1_D_800c0868;
extern s32 ovl1_D_800c086c;
extern s32 ovl1_D_800c0870;
extern HalView ovl1_D_800c0880;
extern s32 ovl1_D_800c0944;
extern s32 ovl1_D_800c0948;
extern u16 ovl1_D_800c125c;
extern u8 D_80121732;
extern s32 D_8012946c;

void ovl1_func_800aff68(void) {
    ovl1_D_800c0880.f10 = 0x200;
    ovl1_D_800c0880.f14 = 0x1C0;
    ovl1_D_800c0880.f18 = 0x100;
    ovl1_D_800c0880.f04 = 0;
    ovl1_D_800c0880.f08 = 0;
    ovl1_D_800c0880.f0C = 0;
    ovl1_D_800c0880.f1C = 0xE0;
    ovl1_D_800c0880.f20 = 45.0f;
    ovl1_D_800c0880.f24 = 0.1171875f;
    ovl1_D_800c0880.f28 = 93.75f;
    func_800129b4(0);
    func_80012a50(0);
    func_80012a78(0);
    func_80017e0c(&ovl1_D_800c0880.f2C);
    ovl1_D_800c0868 = func_80058fec(0x40);
    ovl1_D_800c086c = func_80058fec(8);
    ovl1_D_800c0870 = func_80058fec(8);
    D_8012946c = 0;
    func_8004c218(4);
    ovl1_D_800c125c = func_8004bbf8(&ovl1_D_8009954c);
    func_800777f8(1);
    func_80077130(ovl1_D_800c0868, 5, 0xD, 0x20);
    func_80077130(ovl1_D_800c0868, 8, 0x11, 0x400);
    func_80077130(ovl1_D_800c0870, 0xB, 8, 0x200);
    func_800799e0(0xB, 0x14);
    func_80079bc8(5, 8, &ovl1_D_800bdc60);
    func_80079bc8(5, 0xA, &ovl1_D_800bdc60);
    func_80079bc8(5, 0xC, &ovl1_D_800bdc60);
    func_800799e0(8, 0x14);
    func_800799e0(5, 0x14);
    func_80059118(ovl1_D_800c0868, func_800799b0(5, 8), 0x19);
    func_80059118(ovl1_D_800c0868, func_800799b0(5, 0xA), 0x19);
    func_80059118(ovl1_D_800c0868, func_800799b0(5, 0xC), 0x19);
    func_80079bbc(&ovl1_func_800bbc5c);
    ovl1_D_800c0948 = func_800789ec(8, 0x28, 0xE, -0xC8, -0x80, 0xB4, 1.35f);
    func_80079bc8(8, 0xE, &ovl1_D_800bdc64);
    func_80079ba0(2, 0x200, 0);
    func_8004dbe0();
    func_8005b4e0(0, D_80121732);
    ovl1_D_800c0944 = 0;
    ovl1_func_800a4954(150.0f);
    ovl1_func_800a4fe8(5);
}
