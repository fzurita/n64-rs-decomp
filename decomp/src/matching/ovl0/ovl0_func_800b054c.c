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
    u8 pad0[5];
    u8 ctrl_mode;
    u8 pad6[0x10 - 6];
    s32 flags;
} GameCfg;

typedef struct {
    u8 pad0[0x298];
    s32 f298;
    s32 f29C;
} PlayerEntry;

extern void ovl0_func_800b04b8(s32);
extern u16 *ovl0_D_800fb6c0[];
extern u8 ovl0_D_800fd89c;
extern u16 ovl0_D_800fda08[][18];
extern u16 ovl0_D_800fdb98[];
extern GameCfg D_80121710;
extern PlayerEntry D_80128988[];

void ovl0_func_800b054c(void) {
    s32 i;
    s32 j;
    u16 *src;

    if ((D_80121710.flags & 0x60) != 0) {
        ovl0_D_800fd89c = D_80121710.ctrl_mode;
        D_80121710.ctrl_mode = 0;
    }
    for (i = 0; i < 4; i++) {
        s32 mode = D_80121710.ctrl_mode;
        ovl0_D_800fdb98[i] = 0;
        ovl0_func_800b04b8(i);
        src = ovl0_D_800fb6c0[mode];
        for (j = 0; j < 18; j++) {
            ovl0_D_800fda08[i][j] = src[j];
        }
    }
    for (i = 0; i < 1; i++) {
        D_80128988[i].f298 = 0;
        D_80128988[i].f29C = 0x1D;
    }
}
