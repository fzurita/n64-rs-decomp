/* @rodata_f32 0x3f000000=D_80031ed4 0x40000000=D_80031ed8 */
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

typedef struct { u8 b[4]; } U4_8004d230;
extern void *func_800020c0(u32, s32);
extern void func_8004d15c(void *);
extern void func_8004da40(s32, s32);
extern u16 func_8005fe50(void);
extern u16 func_8005fe60(void);
extern void func_80077130(s32, u16, s32, s32);
extern void *func_800799b0(u16, s32);
extern void *func_80079a70(u16, void *, s32, s32, s32);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(u16, s32, U4_8004d230 *);
extern U4_8004d230 D_80031ec0;
extern s32 D_80031ec4;
extern s32 D_80031ec8;
extern s32 D_80121720;
extern s32 D_80129be0;
extern u16 D_80129be4;
void func_8004d230(void) {
    U4_8004d230 sp18 = D_80031ec0;
    u16 h;
    void *layer;
    D_80129be0 = (s32)func_800020c0(0x20, 0);
    h = func_8005fe60();
    if (((f32)h / (f32)func_8005fe50()) < 0.5f) {
        D_80129be4 = 0xA;
    } else {
        D_80129be4 = (D_80121720 & 1) ? 0xB : 4;
    }
    func_80077130(0, D_80129be4, 1, 0x12C);
    func_80079ba0(1, 0, 0);
    func_80079bc8(D_80129be4, 0, &sp18);
    func_80079a70(D_80129be4, &D_80031ec4, 0, -0x64, 0xA);
    layer = func_800799b0(D_80129be4, 0);
    (*(s32 *)((s8 *)layer + 0x14)) |= 0x20;
    (*(u8 *)((s8 *)D_80129be0 + 5)) = (*(u8 *)((*(s8 **)((s8 *)layer + 0x10)) + 7));
    if ((func_8005fe60() == 0x154) && (func_8005fe50() == 0x140)) {
        (*(f32 *)((s8 *)layer + 0x28)) = 2.0f;
    }
    func_8004d15c(&D_80031ec8);
    (*(u16 *)D_80129be0) = 0xFFFFU;
    func_8004da40(0, 0);
}
