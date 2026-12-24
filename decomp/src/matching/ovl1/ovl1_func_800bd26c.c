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
    u8 pad0[0xC];
    s32 f0C;
} Unk80121710;

extern u8 D_80121705;
extern Unk80121710 D_80121710;

void ovl1_func_800bd26c(u8 *arg0) {
    u8 i;
    u8 unlocked = 0;
    u8 bronze = 1;
    u8 silver = 1;
    u8 gold = 1;

    for (i = 0; i < 16; i++) {
        if (arg0[i] < 3) {
            gold = 0;
        }
        if (arg0[i] < 2) {
            silver = 0;
        }
        if (arg0[i] == 0) {
            bronze = 0;
        }
    }
    if (bronze == 1) {
        if (!(D_80121710.f0C & 0x100000)) {
            unlocked = 1;
        }
        D_80121710.f0C |= 0x100000;
    }
    if (silver == 1) {
        if (!(D_80121710.f0C & 0x200000)) {
            unlocked = 1;
        }
        D_80121710.f0C |= 0x200000;
    }
    if (gold == 1) {
        if (!(D_80121710.f0C & 0x400000)) {
            unlocked = 1;
        }
        D_80121710.f0C |= 0x400000;
    }
    D_80121705 = unlocked;

    bronze = 1;
    silver = 1;
    gold = 1;
    for (i = 16; i < 19; i++) {
        if (arg0[i] < 3) {
            gold = 0;
        }
        if (arg0[i] < 2) {
            silver = 0;
        }
        if (arg0[i] == 0) {
            bronze = 0;
        }
    }
    if (bronze == 1) {
        D_80121710.f0C |= 0x20000;
    }
    if (silver == 1) {
        D_80121710.f0C |= 0x40000;
    }
    if (gold == 1) {
        D_80121710.f0C |= 0x80000;
    }
}
