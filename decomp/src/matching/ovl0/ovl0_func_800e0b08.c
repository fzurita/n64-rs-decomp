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

extern s32 func_8005afcc(s32, s32);
extern void func_80084290(s32, s32, s32, s32, s32);
extern void ovl0_func_800e09f4(s32);
extern s32 D_80092ed0;
extern f32 ovl0_D_800fde20;
extern u8 ovl0_D_800fe014;
extern s32 D_80121740;
extern s32 D_801294f0;
extern s32 D_8012a6ec;
extern s32 D_8012a6f0;
extern s32 D_8012a6f4;
s32 ovl0_func_800e0b08(void) {
    ovl0_func_800e09f4(1);
    ovl0_D_800fe014 = 0;
    (*(f32 *)(&ovl0_D_800fde20)) = 0.0f;
    (*(s32 *)((s8 *)(&ovl0_D_800fde20) + (0x1C))) = 0;
    (*(s32 *)((s8 *)(&ovl0_D_800fde20) + (0x18))) = 0;
    (*(s8 *)((s8 *)(&ovl0_D_800fde20) + (0x27))) = 0;
    (*(s8 *)((s8 *)(&ovl0_D_800fde20) + (0x26))) = 0;
    (*(s32 *)((s8 *)(&ovl0_D_800fde20) + (4))) = 0;
    func_80084290(D_8012a6f4, 0x1D, D_80092ed0, D_8012a6ec, D_8012a6f0);
    func_8005afcc(D_801294f0, 0x35);
    func_8005afcc(D_801294f0, 0x36);
    func_8005afcc(D_801294f0, 0x37);
    func_8005afcc(D_801294f0, 0x3C);
    switch (D_80121740) {
    case 3:
        func_8005afcc(D_801294f0, 0x3A);
        break;
    case 8:
        func_8005afcc(D_801294f0, 0x39);
        break;
    case 9:
        func_8005afcc(D_801294f0, 0x3A);
        func_8005afcc(D_801294f0, 0x3B);
        break;
    case 18:
        func_8005afcc(D_801294f0, 0x3B);
        break;
    }
    func_80084290(D_8012a6f4, 0x1E, D_80092ed0, D_8012a6ec, D_8012a6f0);
    func_8005afcc(D_801294f0, 0x59);
    return 1;
}
