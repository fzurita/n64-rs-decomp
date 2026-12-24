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
    u8 r, g, b, a;
} Color4;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s16 idx[4];
    s16 pad14;
    s16 f16;
    s16 pad18;
    s16 f1A;
    s16 pad1C;
    s16 f1E;
    s16 pad20;
    s16 f22;
    Color4 c[4];
} QuadPrim;

typedef struct {
    u8 pad0[0x14];
    void *f14;
    u8 pad18[8];
    s32 mtx[12];
    u8 f50[0xC];
    s32 f5C;
    s32 pad60;
    s32 f64;
    u8 pad68[8];
    void *f70;
    void *f74;
    u8 pad78[0x34];
    u8 fAC[8];
    void *fB4;
    s32 fB8;
    QuadPrim prims[48];
    u8 fA7C[0x900];
} StarField;

extern void *func_800020c0(s32, s32);
extern s32 func_80007ff0(void *, s32, s32);
extern void func_80017e0c(void *);
extern Color4 ovl1_D_800bdc68;

StarField *ovl1_func_800b33d4(void) {
    StarField *sf;
    u32 i;

    sf = (StarField *)func_800020c0(0x137C, 0);
    func_80007ff0(sf, 0, 0x137C);
    func_80017e0c(sf->mtx);
    sf->f14 = sf->f50;
    sf->f70 = sf->fAC;
    sf->f74 = sf->fA7C;
    sf->f64 = 0xC0;
    sf->fB4 = sf->prims;
    sf->f5C = 0x08260001;
    sf->fB8 = 0x30;
    for (i = 0; i < 48; i++) {
        QuadPrim *q = &sf->prims[i];
        q->f00 = 0x9E;
        q->f04 = 0x0D0C9005;
        q->f08 = 0xFFFF0000;
        q->idx[0] = i * 4;
        q->idx[1] = i * 4 + 1;
        q->idx[2] = i * 4 + 3;
        q->idx[3] = i * 4 + 2;
        q->f1A = 0;
        q->f16 = 0;
        q->f22 = 0x1000;
        q->f1E = 0x1000;
        q->c[0] = q->c[1] = q->c[2] = q->c[3] = ovl1_D_800bdc68;
    }
    return sf;
}
