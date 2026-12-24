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

typedef struct SaveCard {
    u8 pad00[0x0C];
    s32 f0C;
    char name[4];
    u8 f14;
    u8 pad15[0x33];
} SaveCard;

typedef struct SaveMenu {
    u8 pad00[0x08];
    char *s0;
    void *s1;
    char *s2;
    char *s3;
} SaveMenu;

extern void *func_8004d09c(s32);
extern void func_800635d4(s32, s32 *);
extern void ovl1_func_800afdac(s32 *);
extern s8 ovl1_D_800c0951;
extern SaveCard ovl1_D_800c0970[];

u8 ovl1_func_800afa1c(SaveMenu *m) {
    s32 sp10[6];
    s8 idx;

    idx = (3 - ovl1_D_800c0951) % 3;
    m->s0 = ovl1_D_800c0970[idx].name;
    m->s1 = func_8004d09c(ovl1_D_800c0970[idx].f14 + 0xA6);
    m->s2 = ovl1_D_800c0970[(idx + 1) % 3].name;
    m->s3 = ovl1_D_800c0970[(idx + 2) % 3].name;
    if (ovl1_D_800c0970[idx].f0C != 0) {
        func_800635d4(ovl1_D_800c0970[idx].f0C, sp10);
        ovl1_func_800afdac(sp10);
    } else {
        ovl1_func_800afdac(NULL);
    }
    return idx;
}
