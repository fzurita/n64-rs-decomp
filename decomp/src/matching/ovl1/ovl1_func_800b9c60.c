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

typedef struct ScaleTab14 {
    f32 v[14];
} ScaleTab14;

typedef struct YTab14 {
    u16 v[14];
} YTab14;

typedef struct GlobalCfg {
    u8 pad00[0x23];
    u8 f23;
} GlobalCfg;

extern u8 func_80063ae8(void);
extern void func_80077ca4(u16, u16, f32);
extern void func_80079a70(s32, char *, u16, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(s32, u16, void *);

extern ScaleTab14 ovl1_D_80099f64;
extern YTab14 ovl1_D_80099f9c;
extern u8 ovl1_D_800bdc64[];
extern u8 ovl1_D_800bdc8c[];
extern char *ovl1_D_800be1bc[2][14];
extern GlobalCfg D_80121710;

void ovl1_func_800b9c60(void) {
    ScaleTab14 scales;
    YTab14 ys;
    u16 baseY;
    u8 lang;
    u8 i;

    scales = ovl1_D_80099f64;
    ys = ovl1_D_80099f9c;
    baseY = D_80121710.f23 ? 0x84 : 0x48;
    i = 0;
    lang = (func_80063ae8() > 0);
    func_80079ba0(2, 0x280, 0);

    for (; i < 14; i++) {
        s16 xOff = (i == 8) ? -0x62 : ((i == 12) ? -0x13 : 0);
        func_80079a70(9, ovl1_D_800be1bc[lang][i], i, (s16)(xOff - 0x140), (s16)(ys.v[i] - (baseY + 0x14)));
        func_80079bc8(9, i, (i == 8 || i == 12) ? ovl1_D_800bdc8c : ovl1_D_800bdc64);
        func_80077ca4(9, i, scales.v[i]);
        if (i == 12 && !D_80121710.f23) {
            break;
        }
    }
}
