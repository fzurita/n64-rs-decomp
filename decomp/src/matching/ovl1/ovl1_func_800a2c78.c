/* @rodata_f32 0xc1200000=ovl1_D_80096b88,ovl1_D_80096b90 0xc0a00000=ovl1_D_80096b8c */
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

extern u8 func_80078de0(s32, f32);
extern s32 func_8008db88(s32, s32, s32);
extern s32 func_8008dc34(s32);
extern s32 ovl1_func_800aaed0(u16 *, f32, s32);
extern void ovl1_func_800aaf9c(s32);
extern s32 ovl1_D_800bda40;
extern u8 ovl1_D_800bee1f;
extern u8 ovl1_D_800bee21;
extern u8 ovl1_D_800bee24;
extern u8 ovl1_D_800bee25;
extern f32 ovl1_D_800bee6c;
extern s32 ovl1_D_800bf30c;
extern s32 ovl1_D_800bf310;

void ovl1_func_800a2c78(f32 arg0) {
    u16 sp10[2] = { 0, 0xFFFF };

    switch (func_80078de0(ovl1_D_800bf30c, arg0)) {
    case 1:
        if (ovl1_D_800bf310 == 0) {
            sp10[0] = ovl1_D_800bee21 + 0x279;
            ovl1_D_800bf310 = ovl1_func_800aaed0(sp10, 0.7f, 0x6E);
            ovl1_D_800bee1f = 1;
            ovl1_D_800bee6c = -10.0f;
        }
        ovl1_D_800bda40 = func_8008db88(0x42, 0x32, 0x40);
        break;
    case 2:
        func_8008dc34(ovl1_D_800bda40);
        ovl1_D_800bda40 = -1;
        break;
    case 3:
        if (ovl1_D_800bf310 != 0) {
            ovl1_func_800aaf9c(ovl1_D_800bf310);
        }
        func_8008dc34(ovl1_D_800bda40);
        func_8008db88(0x41, 0x55, 0x40);
        break;
    case 4:
        func_8008db88(0x41, 0x55, 0x40);
        break;
    }
    if (ovl1_D_800bee25 == 0) {
        ovl1_D_800bee6c -= arg0;
        if ((ovl1_D_800bee6c > -5.0f) && (ovl1_D_800bee6c < 0.0f) && (ovl1_D_800bee1f == 0) && (ovl1_D_800bf310 == 0) && (ovl1_D_800bee24 != 4)) {
            sp10[0] = ovl1_D_800bee21 + 0x279;
            ovl1_D_800bf310 = ovl1_func_800aaed0(sp10, 0.7f, 0x6E);
            ovl1_D_800bee1f = 1;
            ovl1_D_800bee6c = -10.0f;
        }
    }
}
