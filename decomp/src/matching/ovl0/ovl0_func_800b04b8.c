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
    u16 f0;
    s8 f2;
    s8 f3;
    u16 f4;
} Struct6;

typedef struct {
    s32 a;
    s32 b;
} Struct8;

extern Struct8 ovl0_D_800fd9e8[];
extern s32 ovl0_D_800fda98[][16];
extern u16 ovl0_D_800fdb98[];
extern Struct6 ovl0_D_800fdba0[];
extern Struct6 D_80121758[];

void ovl0_func_800b04b8(s32 arg0) {
    s32 i;
    u16 val;
    Struct6 *b0 = D_80121758;
    Struct6 *p0 = &b0[arg0];
    Struct6 *p1 = &ovl0_D_800fdba0[arg0];

    p0->f2 = 0;
    p0->f3 = 0;
    p0->f0 = 0;
    val = ovl0_D_800fdb98[arg0];
    p1->f2 = 0;
    p1->f3 = 0;
    p1->f0 = val;
    for (i = 0; i < 16; i++) {
        ovl0_D_800fda98[arg0][i] = 0;
    }
    ovl0_D_800fd9e8[arg0].a = 0;
    ovl0_D_800fd9e8[arg0].b = 0;
}