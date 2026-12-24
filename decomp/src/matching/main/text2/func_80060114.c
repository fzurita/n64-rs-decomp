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
    u8 pad_0[0xc];
    s32 f_0xc;
    s32 f_0x10;
    s32 f_0x14;
    s32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    u8 pad_24[4];
    u8 f_0x28;
    u8 f_0x29;
    u8 f_0x2a;
    u8 pad_2b;
    s16 f_0x2c;
    u8 pad_2e[2];
} Unk800937d0;

typedef struct {
    u8 f_0x0;
    u8 pad_1[0xf];
    s32 f_0x10;
    u8 pad_14[2];
    u8 f_0x16;
    u8 pad_17[0xc];
    u8 f_0x23;
} Unk80121710;

extern Unk800937d0 D_800937d0[];
extern Unk80121710 D_80121710;

s32 func_80060114(void) {
    if (D_80121710.f_0x23 != 0) {
        return 2000;
    }
    switch (D_80121710.f_0x0) {
    case 4:
    case 9:
    case 13:
        return 400;
    case 7:
        return 500;
    case 14:
        return 600;
    case 17:
        return 1000;
    default:
        return 300;
    }
}
