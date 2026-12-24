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

typedef struct HalCtx {
    u16 w_hi;
    u16 w;
    u16 h_hi;
    u16 h;
    u8 pad8[0x4C];
    u8 f54;
    u8 f55;
    u8 f56;
    u8 pad57[0xA];
    u8 f61;
    u8 pad62[0x26];
    s32 f88[2];
} HalCtx;
typedef struct Slot {
    s32 a[0x40];
    s32 b[0x20];
} Slot;
extern void func_800080d4(void);
extern void func_8001d964(void);
extern u8 D_8002e5e0;
extern u16 D_800ff18c;
extern u16 D_800ffbc4;
extern u16 D_800ffbc6;
extern s32 D_80105f90;
extern s32 D_801097f0;
extern s32 D_8010c050;
extern s32 D_8010c098;
extern HalCtx D_8010c430;
extern s16 D_8010c502;
extern s16 D_8010c504;
extern u16 D_8010c506;
extern u16 D_8010c508;
extern Slot D_8010f090[4];
extern s32 D_8010f848;
extern s32 D_8010f854;
extern s32 D_8011a864;
extern u8 D_8011aaad;
s32 func_800097c4(void) {
    s32 i, j;
    D_8010c502 = 0;
    D_8010c504 = 0;
    D_8010f848 = 0;
    D_8010c506 = D_8010c430.w - 1;
    D_8010c508 = D_8010c430.h - 1;
    func_800080d4();
    D_8011a864 = 0;
    D_80105f90 = 0;
    D_8010f854 = D_8010c430.f88[D_8010c430.f61];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x40; j++) {
            D_8010f090[i].a[j] = 0;
        }
        for (j = 0; j < 0x20; j++) {
            D_8010f090[i].b[j] = 0;
        }
    }
    D_8010c050 = 0;
    D_8010c098 = 0;
    D_801097f0 = 0;
    D_800ffbc4 = 0;
    D_800ffbc6 = 0;
    D_800ff18c = 0;
    if (D_8010c430.f54 != 0) {
        if (D_8010c430.f55 == 1) {
            if (D_8010c430.f56 < D_8011aaad) {
                D_8002e5e0 = 1;
                D_8010c430.f56++;
            } else {
                D_8002e5e0 = 0;
            }
        } else {
            D_8002e5e0 = 1;
        }
    }
    func_8001d964();
    return 1;
}
