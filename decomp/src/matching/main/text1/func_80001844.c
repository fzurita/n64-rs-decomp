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
    s32 f0;
    s32 f4;
    u8 pad8[0xA];
    s16 f12;
    s16 f14;
    s16 f16;
    u8 f18;
    u8 pad19[0x17];
    s32 f30;
    s32 f34;
    s32 f38;
    u16 f3C;
    u16 f3E;
    u16 f40;
    u16 f42;
    u32 f44;
} BootCfg;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} MemCfg;

extern BootCfg *func_80001440(s32);
extern void func_80001450(void);
extern u8 func_800015b8(void *, s32 *, s16, s16, s32, s32);
extern void func_80001d90(void *);
extern void func_80002550(s32, void *, void *, s32);
extern void tv_boot_flag_latch_apply(void);
extern u8 func_80003ab0(void);
extern u8 func_80004d18(s32, void *);
extern u8 func_80007330(void);
extern s32 func_80007358(s32, s32, s32, void (*)(void));
extern void func_800074cc(s32);
extern void func_80012310(s16, s16, u16, u16, s32, void *, s32, s32, s32, void *, s32, s32, s32, s32, u32, s32, s32, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);
extern s32 D_80001e60;
extern u8 D_800fedf0[];
extern u8 D_00046fa0[];
extern s32 D_800ff170;
extern u8 D_800ff190[0x800];
extern s32 D_800ff990;
extern s32 D_800ffbc0;
extern BootCfg *D_801018a0;
extern MemCfg D_80107fc8;
extern s32 D_80107fd4;

void func_80001844(void) {
    s32 sp48;
    s16 w;
    s16 h;
    s16 bpp;
    u16 f40;
    u16 f42;
    BootCfg *cfg;
    s32 a0;
    void *a1;
    s32 a3; u32 base;

    osCreateMesgQueue(&D_800ff170, &D_800ffbc0, 1);
    osCreateThread(&D_800ff990, 0, func_80001d90, NULL, &D_800ff190[0x800], 0x7F);
    osStartThread(&D_800ff990);
    cfg = func_80001440(0);
    D_801018a0 = cfg;
    if (cfg->f0 == 0) {
        w = cfg->f12;
        h = cfg->f14;
        bpp = cfg->f16;
        f40 = cfg->f40;
        f42 = cfg->f42;
    }
    if (bpp == 0x18) {
        bpp = 0x20;
    }
    if (func_800015b8(D_800fedf0, &sp48, w, h, bpp, ((cfg->f44 >> 9) ^ 1) & 1)) {
        a0 = 1;
        a1 = D_800fedf0;
        a3 = D_80107fd4; base = (u32)D_800fedf0;
    } else {
        a0 = 0;
        a1 = NULL;
        a3 = sp48; base = (u32)D_800fedf0;
    }
    func_80002550(a0, a1, (void *)(base + (u32)D_00046fa0), a3);
    if (!func_80007330()) {
        while (1);
    }
    if (!func_80004d18(0, &D_80001e60)) {
        while (1);
    }
    if (!func_80003ab0()) {
        while (1);
    }
    tv_boot_flag_latch_apply();
    func_80012310(w, h, f40, f42, bpp,
                  &D_80107fc8, D_80107fc8.fC, D_80107fc8.f10, (D_801018a0->f30 + 0xF) & ~0xF,
                  &D_80107fc8.f18, D_80107fc8.f20, (D_801018a0->f38 + 0xF) & ~0xF,
                  D_80107fc8.f14, (D_801018a0->f34 + 0xF) & ~0xF,
                  D_801018a0->f44, D_801018a0->f18, D_801018a0->f3C, D_801018a0->f3E);
    if (D_801018a0->f4 != 0) {
        func_800074cc(func_80007358(8, 0x2000, 0xA, func_80001450));
    }
    while (1);
}
