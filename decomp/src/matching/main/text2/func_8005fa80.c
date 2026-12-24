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

typedef struct { u8 pad_0[4]; u16 f_0x4; u16 f_0x6; u16 f_0x8; u8 pad_a[0x26]; } Unk800937d0;
typedef struct { u8 f_0x0; u8 pad_1[0xf]; s32 f_0x10; u8 pad_14[0xf]; u8 f_0x23; } Unk80121710;
typedef struct {
    u8 pad_0[0x12]; s16 f_0x12; s16 f_0x14; s16 f_0x16;
    u8 pad_18[0x10]; s32 f_0x28; u8 pad_2c[4];
    s32 f_0x30; s32 f_0x34; s32 f_0x38; s16 f_0x3c; s16 f_0x3e;
    u8 pad_40[4]; s32 f_0x44;
} Unk8002e4d0;

extern Unk800937d0 D_800937d0[];
extern Unk80121710 D_80121710;
extern Unk8002e4d0 D_8002e4d0;
extern s32 func_8005fc00(s32);

void func_8005fa80(void) {
    D_8002e4d0.f_0x30 = D_800937d0[D_80121710.f_0x0].f_0x4 << 10;
    D_8002e4d0.f_0x38 = D_800937d0[D_80121710.f_0x0].f_0x6 << 10;
    D_8002e4d0.f_0x34 = D_800937d0[D_80121710.f_0x0].f_0x8 << 10;
    D_8002e4d0.f_0x44 = 0;
    if (D_80121710.f_0x10 & 1) {
        D_8002e4d0.f_0x12 = 400;
        D_8002e4d0.f_0x14 = 448;
        D_8002e4d0.f_0x44 = 0x40;
        D_8002e4d0.f_0x16 = 16;
    } else {
        D_8002e4d0.f_0x12 = 320;
        D_8002e4d0.f_0x14 = 224;
        D_8002e4d0.f_0x44 = 0;
        if (D_80121710.f_0x23) {
            D_8002e4d0.f_0x16 = 16;
        }
    }
    if (D_80121710.f_0x23) {
        D_8002e4d0.f_0x34 = 0x40000;
        D_8002e4d0.f_0x38 = 0x100000;
        D_8002e4d0.f_0x28 = 0x40000;
        D_8002e4d0.f_0x3c = 2000;
        D_8002e4d0.f_0x3e = 2000;
        D_8002e4d0.f_0x30 += 0x4B000;
        return;
    }
    if (func_8005fc00(5) == 0) {
        D_8002e4d0.f_0x38 -= 0xB400;
    }
    D_8002e4d0.f_0x28 = 0;
    switch (D_80121710.f_0x0) {
    case 3:
    case 6:
    case 9:
    case 12:
        D_8002e4d0.f_0x28 = 0x80000;
        break;
    }
}
