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
    u8 pad0[0x1F];
    u8 f1F;
} Unk801216e0;

typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    u8 pad10[8];
    s32 f18;
} Unk80121710;

extern s32 D_80092d20[];
extern Unk801216e0 D_801216e0;
extern u8 D_801216ff;
extern Unk80121710 D_80121710;

s32 ovl1_func_800bcfb8(u32 arg0) {
    s32 mask = 1 << D_80092d20[arg0];

    if ((D_801216e0.f1F >= 5) && (arg0 < D_801216e0.f1F) && (mask & 0xD)) {
        mask |= 4;
    }
    if ((D_801216e0.f1F >= 10) && (arg0 < D_801216e0.f1F) && (mask & 0xD)) {
        mask |= 8;
    }
    if ((D_801216e0.f1F >= 15) && (arg0 < D_801216e0.f1F) && (mask & 0xD)) {
        mask |= 1;
    }
    if (D_80121710.f0C & 0x80000) {
        mask |= 0x7F;
    }
    if ((D_80121710.f18 & 4) || (D_80121710.f0C & 0x20000)) {
        mask |= 0x20;
    }
    if ((D_80121710.f18 & 8) || (D_80121710.f0C & 0x40000)) {
        mask |= 0x40;
    }
    if (arg0 < D_801216ff) {
        mask |= 0x100;
    }
    if (arg0 == 0xA) {
        mask &= ~8;
        mask &= ~0x10;
    }
    if (arg0 == 0x11) {
        mask &= 0x101;
    }
    if (arg0 == 8) {
        mask &= 3;
    }
    if ((arg0 == 3) || (arg0 == 6) || (arg0 == 0xB) || (arg0 == 0x12)) {
        mask &= 0x10;
    }
    if (arg0 == 0x10) {
        mask &= 0x80;
    }
    return mask;
}
