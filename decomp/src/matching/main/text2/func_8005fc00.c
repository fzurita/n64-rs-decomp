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

typedef struct { s32 flags; u8 pad[0x2C]; } Entry_8005fc00;
typedef struct { u8 f0; u8 pad[0x22]; u8 f23; } S1710_8005fc00;
extern Entry_8005fc00 D_800937d0[];
extern u8 D_80121709;
extern S1710_8005fc00 D_80121710;
s32 func_8005fc00(u32 arg0) {
    switch (arg0) {
    case 0:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 1;
        }
        return 0;
    case 1:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 2;
        }
        return 1;
    case 2:
        if (D_80121710.f23 == 0) {
            return D_800937d0[D_80121710.f0].flags & 4;
        }
        return 1;
    case 5:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 0x20;
        }
        return 1;
    case 6:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 0x40;
        }
        return 0;
    case 7:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 0x80;
        }
        return 0;
    case 3:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 8;
        }
        return 0;
    case 4:
        if ((D_80121710.f23 == 0) && (D_80121709 == 0)) {
            return D_800937d0[D_80121710.f0].flags & 0x10;
        }
        return 0;
    default:
        return 0;
    }
}
