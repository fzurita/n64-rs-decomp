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

typedef struct WepTab {
    u16 ids[10];
} WepTab;

extern s32 sprintf(char *, char *, ...);
extern char *func_8004d09c(u16);
extern u8 ovl1_func_800bd4cc(u8, u8, u8);

extern WepTab ovl1_D_80096818;
extern char ovl1_D_8009682c[];
extern char ovl1_D_80096834[];
extern char ovl1_D_800960fc[];
extern u8 ovl1_D_800bda28;
extern u8 ovl1_D_800bea30;
extern char ovl1_D_800be8a0[4][0x30];
extern u32 D_8012171c;

char *ovl1_func_8009f5b8(u8 level, u8 craft) {
    WepTab tab;
    u8 slot;
    u8 wep;
    u8 adv = 0;

    tab = ovl1_D_80096818;
    slot = ovl1_D_800bda28;
    wep = ovl1_func_800bd4cc(level, craft, ovl1_D_800bea30);
    if (wep != 0xFF) {
        char *s1;
        char *s2;
        char *s3;
        if (wep == 2 || wep == 3) {
            if (D_8012171c & 0x400) {
                adv = 1;
            }
        }
        if (wep == 4 && (D_8012171c & 0x8000)) {
            adv = 1;
        }
        if (wep == 5 && (D_8012171c & 0x1000)) {
            adv = 1;
        }
        wep = (u8)tab.ids[wep];
        s1 = func_8004d09c(0x5D);
        s2 = adv ? func_8004d09c(0x5F) : ovl1_D_800960fc;
        s3 = func_8004d09c(wep);
        sprintf(ovl1_D_800be8a0[slot], ovl1_D_8009682c, s1, s2, s3);
    } else {
        char *s1 = func_8004d09c(0x5D);
        char *s2 = func_8004d09c(0x6B);
        sprintf(ovl1_D_800be8a0[slot], ovl1_D_80096834, s1, s2);
    }
    ovl1_D_800bda28 = (ovl1_D_800bda28 + 1) & 3;
    return ovl1_D_800be8a0[slot];
}
