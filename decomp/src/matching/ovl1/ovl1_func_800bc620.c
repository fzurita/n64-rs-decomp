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
    u16 f02;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 pad0B;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 f18;
    u8 pad19;
} ScreenMode;

typedef struct {
    u8 pad0[0x10];
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 f18;
    u8 f19;
    u8 pad1A[2];
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23;
    u16 f24;
    u8 pad26[6];
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    u16 f40;
    u16 f42;
    s32 f44;
    u8 pad48[8];
} AppDesc;

typedef struct {
    u8 level;
    u8 craft;
    u8 f02;
    u8 weapon;
    u8 pad04;
    u8 f05;
    u8 pad06[0xA];
    u32 flags10;
    u8 demoIdx;
    u8 pad15[3];
    u32 flags18;
    u8 pad1C[7];
    u8 lowMem;
    u8 f24;
    u8 pad25[8];
    u8 f2D;
} GameInfo;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21;
    u8 f22;
    u8 f23;
} Unk801216E0;

typedef struct {
    u8 pad0[3];
    u8 defaultCraft;
} LevelInfo;

extern s32 func_80001ac8(void *, void *, void *);
extern s32 func_80004f24(void *);
extern u8 func_800050c4(s32);
extern void func_8000a2a4(void);
extern void c_memcpy(void *, void *, s32);
extern s32 func_80035290(s32);
extern s32 func_800352e8(void);
extern void func_8004d080(void *);
extern s32 func_8004d0d4(void);
extern void func_8005ae00(void);
extern void func_8005b300(void);
extern s32 func_80063a64(s32);
extern s32 func_80063aa8(void);
extern s32 func_8006ea00(void);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern void ovl1_func_800a5174(void);
extern s32 ovl1_func_800a8b80(s32, u8);
extern s32 ovl1_func_800ab350(s32, u8);
extern s32 ovl1_func_800b6588(s32, void *, u8, u8);
extern s32 ovl1_func_800b8098(s32);
extern s32 ovl1_func_800b966c(s32);
extern s32 ovl1_func_800b9ea0(s32);
extern u8 ovl1_func_800bcb20(GameInfo *, s32);
extern u32 ovl1_func_800bcc7c(s32, void *);
extern u8 ovl1_func_800bd4cc(u8, u8, s32);
extern u8 ovl1_func_800bd60c(GameInfo *, s32, u8);
extern u8 ovl1_func_800bd6b8(u8);

extern AppDesc D_8002e4d0;
extern LevelInfo D_80092d20[];
extern s32 ovl1_D_8009a180;
extern s32 ovl1_D_8009a188;
extern s32 ovl1_D_8009a194;
extern s32 ovl1_D_8009a1a8;
extern s32 ovl1_D_8009a1c4;
extern ScreenMode ovl1_D_800be6c0[];
extern u8 ovl1_D_800be814[];
extern u16 ovl1_D_800c1740;
extern AppDesc ovl1_D_800c1750;
extern Unk801216E0 D_801216e0;
extern u8 D_8012170a;
extern GameInfo D_80121710;
extern s32 D_80121748;
extern s32 D_801288cc;

void ovl1_func_800bc620(GameInfo *info, u8 state, s32 arg2) {
    ovl1_D_800c1740 = state;
    D_8012170a = 1;
    c_memcpy(&ovl1_D_800c1750, &D_8002e4d0, 0x50);
    func_8006ea00();
    do {
        func_8008da98();
        while (!func_8008dae0()) {
        }
        D_8002e4d0.f12 = ovl1_D_800be6c0[ovl1_D_800c1740].f00;
        D_8002e4d0.f14 = ovl1_D_800be6c0[ovl1_D_800c1740].f02;
        D_8002e4d0.f16 = 0x10;
        D_8002e4d0.f40 = ovl1_D_800be6c0[ovl1_D_800c1740].f04;
        D_8002e4d0.f42 = ovl1_D_800be6c0[ovl1_D_800c1740].f06;
        D_8002e4d0.f38 = ovl1_D_800be6c0[ovl1_D_800c1740].f10 << 10;
        D_8002e4d0.f30 = ovl1_D_800be6c0[ovl1_D_800c1740].f12 << 10;
        { u16 f14 = ovl1_D_800be6c0[ovl1_D_800c1740].f14;
        D_8002e4d0.f34 = f14 << 10;
        D_8002e4d0.f44 = ovl1_D_800be6c0[ovl1_D_800c1740].f16;
        D_8002e4d0.f20 = ovl1_D_800be6c0[ovl1_D_800c1740].f08;
        D_8002e4d0.f21 = ovl1_D_800be6c0[ovl1_D_800c1740].f09;
        D_8002e4d0.f22 = ovl1_D_800be6c0[ovl1_D_800c1740].f0A;
        D_8002e4d0.f1C = ovl1_D_800be6c0[ovl1_D_800c1740].f0C;
        D_8002e4d0.f18 = ovl1_D_800be6c0[ovl1_D_800c1740].f18;
        D_8002e4d0.f24 = ovl1_D_800be6c0[ovl1_D_800c1740].f0E;
        D_8002e4d0.f3C = 0x400;
        D_8002e4d0.f3E = 0x200;
        D_8002e4d0.f19 = 0;
        if (info->lowMem == 1) {
            D_8002e4d0.f34 = f14 << 11;
        } }
        func_80001ac8(&D_8002e4d0.f10, &D_8002e4d0.f2C, &D_8002e4d0.f1C);
        func_80035290(1);
        D_801288cc = func_80004f24(&ovl1_D_8009a180);
        func_8005ae00();
        func_8004d080(&ovl1_D_8009a188);
        func_80063a64(6);
        ovl1_func_800a5174();
        switch (ovl1_D_800c1740) {
        case 0:
            if (!ovl1_func_800bd60c(info, 0, info->level)) {
                ovl1_D_800c1740 = 1;
            } else {
            check_chapter:
                if (ovl1_func_800bd6b8(info->level) != 0xFF) {
                    ovl1_D_800c1740 = 6;
                } else {
                    ovl1_D_800c1740 = 0xB;
                }
            }
            break;
        case 1:
            if (!ovl1_func_800bcb20(info, 0)) {
                ovl1_D_800c1740 = 2;
            } else if (info->level == 0x10) {
                D_80121710.craft = 7;
                goto check_chapter;
            } else {
                ovl1_D_800c1740 = 0;
            }
            break;
        case 4:
            info->f02 = ovl1_func_800bcc7c(3, &ovl1_D_8009a194);
            ovl1_D_800c1740 = 5;
            break;
        case 5:
            info->f05 = ovl1_func_800bcc7c(4, &ovl1_D_8009a1a8);
            ovl1_D_800c1740 = 0;
            break;
        case 2:
            ovl1_func_800ab350(0, arg2);
            D_80121710.f24 = 0;
            if (arg2 == 0xB) {
                ovl1_D_800c1740 = 0xC;
            } else if (D_80121710.flags10 & 0x20) {
                D_80121710.level = ovl1_D_800be814[D_80121710.demoIdx];
                D_80121710.craft = D_80092d20[D_80121710.level].defaultCraft;
                D_80121710.f02 = 0;
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 0xC;
            } else if (D_80121710.flags10 & 0x200) {
                D_80121710.flags10 &= ~0x200;
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 0xA;
            } else if (D_80121710.flags18 & 0x200000) {
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 8;
            } else if (D_80121710.flags18 & 0x02000000) {
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 0xC;
            } else {
                D_801216e0.f22 = 0;
                D_801216e0.f20 = 0;
                D_801216e0.f23 = 0;
                ovl1_D_800c1740 = 1;
            }
            arg2 = 0;
            break;
        case 6:
            ovl1_func_800a8b80(0, ovl1_func_800bd6b8(info->level));
            ovl1_D_800c1740 = 0xB;
            break;
        case 3:
            ovl1_func_800b6588(0, &D_80121748, info->level, arg2);
            ovl1_D_800c1740 = 0xC;
            break;
        case 8:
            ovl1_func_800b8098(0);
            ovl1_D_800c1740 = 0xC;
            if (D_80121710.flags18 & 0x200000) {
                D_80121710.flags18 &= ~0x200000;
                ovl1_D_800c1740 = 2;
            }
            break;
        case 9:
            ovl1_func_800b966c(0);
            ovl1_D_800c1740 = 0xC;
            break;
        case 7:
            info->f2D = ovl1_func_800bcc7c(5, &ovl1_D_8009a1c4);
            ovl1_D_800c1740 = 0xB;
            break;
        case 10:
            ovl1_func_800b9ea0(0);
            ovl1_D_800c1740 = 2;
            D_80121710.flags18 &= ~0x20;
            if (D_80121710.flags10 & 0x400) {
                ovl1_D_800c1740 = 0xC;
            }
            break;
        }
        func_8000a2a4();
        func_8005b300();
        func_8004d0d4();
        func_800050c4(D_801288cc);
        func_80063aa8();
        func_800352e8();
    } while ((ovl1_D_800c1740 != 0xB) && (ovl1_D_800c1740 != 0xC));
    info->weapon = ovl1_func_800bd4cc(info->level, info->craft, 0);
    c_memcpy(&D_8002e4d0, &ovl1_D_800c1750, 0x50);
    D_8012170a = 0;
}
