/* @rodata_f32 0x3f800000=ovl1_D_800969ec */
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

extern void *func_8004d09c(s32);
extern u32 func_8006eaa0(u8);
extern s32 func_800785c4(s32, void *);
extern u8 func_80079c58(s32);
extern s32 func_80079cf0(s32);
extern s32 func_8008db88(s32, s32, s32);
extern s32 func_8008dc34(s32);
extern void ovl1_func_800a3694(void);
extern u8 ovl1_func_800a53b8(void);
extern s32 ovl1_D_800bda40;
extern u8 ovl1_D_800bee1b;
extern u8 ovl1_D_800bee1c;
extern u8 ovl1_D_800bee1e;
extern s8 ovl1_D_800bee20;
extern u8 ovl1_D_800bee24;
extern u8 ovl1_D_800bee25;
extern u8 ovl1_D_800bee27;
extern u8 ovl1_D_800bee28;
extern s32 ovl1_D_800bee2c;
extern s32 ovl1_D_800bf308;
extern s32 ovl1_D_800bf30c;
extern f32 ovl1_D_800bfa08;

void ovl1_func_800a16d8(void) {
    u8 cond = 0;

    if (((ovl1_D_800bee24 == 2) || (ovl1_D_800bee24 == 3)) && (ovl1_D_800bee25 == 0) && (ovl1_D_800bee20 == 0)) {
        if ((func_8006eaa0(ovl1_D_800bee28) & 0x4000) && (ovl1_D_800bee1e == 0)) {
            cond = 1;
        }
    }
    if ((cond || (ovl1_D_800bee1e != 0)) && !func_80079c58(ovl1_D_800bf308)) {
        if (ovl1_D_800bee1b != 0) {
            func_80079cf0(ovl1_D_800bf30c);
            if (ovl1_D_800bda40 != -1) {
                func_8008dc34(ovl1_D_800bda40);
                ovl1_D_800bda40 = -1;
            }
            ovl1_D_800bee1b = 0;
            ovl1_D_800bee1c = 1;
        }
        if (ovl1_D_800bee27 == 1) {
            func_800785c4(ovl1_D_800bf308, func_8004d09c(0x39));
            func_8008db88(0x18, 0x5F, 0x40);
            ovl1_D_800bee24 = 2;
            ovl1_D_800bee27 = 0;
            ovl1_D_800bfa08 = 1.0f;
            return;
        }
        if (!ovl1_func_800a53b8()) {
            ovl1_func_800a3694();
            ovl1_D_800bee24 = 4;
            ovl1_D_800bee25 = 0;
            ovl1_D_800bee2c = 0xFFFFFE;
        }
    }
}
