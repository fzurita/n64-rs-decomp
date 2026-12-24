/* @rodata_f32 0x42fe0000=D_80033518 0x3f800000=D_8003351c */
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

extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern s32 func_800592ac(char *);
extern u8 func_8008fa08(s32, s32);
extern void func_8008fb70(void);
extern char *D_800937c8[];
extern s32 D_801288cc;
extern s32 D_801294f0;
extern s32 D_8012a710;
extern s32 D_8012a714;
extern s32 D_8012a720[];
extern s16 D_8012a748;
extern u8 D_8012a810;
extern u8 D_8012a811;
extern u8 D_8012a812;
extern u8 D_8012a813;
extern f32 D_8012a818;
extern f32 D_8012a81c;
extern f32 D_8012a820;
extern f32 D_8012a824;
extern f32 D_8012a828;
extern u8 D_8012a82c;
extern u8 D_8012a82d;
extern u8 D_8012a82e;
extern u8 D_8012a82f;
u8 func_8005b4e0(s32 arg0, s32 arg1) {
    f32 vol;
    u8 ret;
    s32 i;

    func_8008fb70();
    D_8012a811 = 0;
    D_8012a810 = 0;
    D_8012a812 = 0x10;
    D_8012a813 = 0;
    D_8012a818 = 0.0f;
    D_8012a81c = 0.0f;
    D_8012a824 = (f32)(arg1 & 0xFF) / 127.0f;
    D_8012a820 = D_8012a824;
    D_8012a828 = 1.0f;
    if ((arg0 & 0xFF) == 0) {
        s32 h = func_800051dc(D_801294f0, 0, D_801288cc, D_800937c8[0], 1);
        D_8012a710 = h;
        D_8012a714 = 0;
        ret = func_8008fa08(h, D_801294f0);
    } else {
        s32 h = func_800592ac(D_800937c8[arg0 & 0xFF]);
        D_8012a714 = h;
        ret = func_8008fa08(h, D_801294f0);
    }
    for (i = 0; i < 8; i++) {
        D_8012a720[i] = -1;
    }
    D_8012a748 = 0;
    D_8012a82f = 0;
    D_8012a82c = 0;
    D_8012a82d = 0;
    D_8012a82e = 0;
    return ret;
}
