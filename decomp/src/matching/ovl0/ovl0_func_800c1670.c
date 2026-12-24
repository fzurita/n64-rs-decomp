/* @rodata_f32 0x3f800000=ovl0_D_800981e8,ovl0_D_800981f0,ovl0_D_800981f8,ovl0_D_80098200 0x3eb62762=ovl0_D_800981ec 0x3fd745d1=ovl0_D_800981f4 0x3f000000=ovl0_D_800981fc */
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
    u8 pad0[0x30];
    u8 *f30;
    u8 pad34[0x20];
    f32 f54;
    u8 pad58[0x26];
    s16 f7E;
    s32 f80[3];
    s32 f8C;
    s32 f90;
    s32 f94;
    f32 f98;
    f32 f9C;
    u8 padA0[0xB];
    u8 fAB;
} S_c1670;
extern s32 func_8007a540(s32, s32);
extern void func_8007a73c(s32);
extern s32 func_8007a858(s32, s32);
extern void func_8007a8e0(s32);
extern void func_8007ac98(s32, f32);
extern void ovl0_func_800c0870(void *, f32, s32);
void ovl0_func_800c1670(S_c1670 *arg0) {
    f32 prod;
    func_8007a8e0(arg0->f90);
    func_8007a73c(arg0->f8C);
    switch (arg0->fAB) {
    case 1:
        arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
        arg0->f9C = 0.35576922f / arg0->f54;
        arg0->f7E = 2;
        break;
    case 2:
        arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
        arg0->f9C = 1.6818181f / arg0->f54;
        arg0->f94 = 0;
        arg0->f7E = 1;
        break;
    case 3:
        arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
        arg0->f9C = 0.5f / arg0->f54;
        arg0->f7E = 0;
        break;
    default:
        return;
    }
    arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
    arg0->f8C = func_8007a540(*(s32 *)(arg0->f30 + 0x18), arg0->f80[arg0->f7E]);
    arg0->f90 = func_8007a858(arg0->f8C, 0);
    func_8007ac98(arg0->f8C, arg0->f98);
    ovl0_func_800c0870(arg0, 10.0f, 1);
    arg0->fAB = 0;
}
