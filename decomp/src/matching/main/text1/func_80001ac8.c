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
    u16 f00;
    s16 w;
    s16 h;
    s16 bpp;
    u8 f08;
    u8 pad09;
} Cfg0;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u32 flags;
} Cfg1;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u16 f08;
    u16 f0A;
    u32 f0C;
} Cfg2;

typedef struct {
    u8 pad00[0x10];
    Cfg0 cfg0;
    u16 pad1A;
    Cfg2 cfg2;
    Cfg1 cfg1;
} State18a0;

typedef struct {
    u32 f00[3];
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18[2];
    u32 f20;
} HalMem;

extern u8 func_800015b8(void *, s32 *, s16, s16, s16, s32);
extern void func_80002708(s32, void *, void *, s32);
extern u8 func_800124fc(s16, s16, u16, u16, s16, void *, u32, u32, u32, void *, u32, u32, u32, u32, u32, u8, u16, u16);
extern s32 func_80087214(u32, u8, u8, u8, u16, u32);
extern void func_800872ec(void);

extern u8 D_00046fa0[];
extern u8 D_800fedf0[];
extern s32 D_800fedf8;
extern u8 D_800fee00;
extern State18a0 *D_801018a0;
extern HalMem D_80107fc8;
extern s32 D_80107fd4;

s32 func_80001ac8(Cfg0 *arg0, Cfg1 *arg1, Cfg2 *arg2) {
    s32 sp48;
    s16 bpp;
    s16 w;
    s16 h;
    u16 f14;
    u16 f16;

    func_800872ec();
    bpp = arg0->bpp;
    w = arg0->w;
    h = arg0->h;
    f14 = arg1->f14;
    f16 = arg1->f16;
    if (bpp == 0x18) {
        bpp = 0x20;
    }
    if (func_800015b8(&D_800fedf8, &sp48, w, h, bpp, ((arg1->flags >> 9) ^ 1) & 1)) {
        func_80002708(1, &D_800fedf8, D_800fedf0 + (u32)D_00046fa0, D_80107fd4);
    } else {
        func_80002708(0, NULL, D_800fedf0 + (u32)D_00046fa0, sp48);
    }
    if (func_800124fc(w, h, f14, f16, bpp, &D_80107fc8, D_80107fc8.f0C, D_80107fc8.f10,
            (arg1->f04 + 0xF) & ~0xF, D_80107fc8.f18, D_80107fc8.f20,
            (arg1->f0C + 0xF) & ~0xF, D_80107fc8.f14, (arg1->f08 + 0xF) & ~0xF,
            arg1->flags, arg0->f08, arg1->f10, arg1->f12)) {
        if (D_800fee00 == 0) {
        ret1:
            return 1;
        }
        if (arg2->f04 == 0) {
            goto ret1;
        }
        if (func_80087214(arg2->f00, arg2->f04, arg2->f05, arg2->f06, arg2->f08, arg2->f0C) == 0) {
            D_801018a0->cfg0 = *arg0;
            D_801018a0->cfg1 = *arg1;
            D_801018a0->cfg2 = *arg2;
            return 1;
        }
        return 0;
    }
    return 0;
}
