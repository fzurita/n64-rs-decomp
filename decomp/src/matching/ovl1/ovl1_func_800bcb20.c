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
    u8 pad10[8];
    s32 f18;
} Unk80121710;

extern void ovl1_func_8009fce0(s32, s32, s32, u32);
extern u32 ovl1_func_800a0440(void);
extern void ovl1_func_800a35f4(void);
extern u8 D_801216ff;
extern Unk80121710 D_80121710;

s32 ovl1_func_800bcb20(u8 *arg0, s32 arg1) {
    u32 res;
    u32 maxLv;
    u32 startLv;

    maxLv = D_801216ff;
    if (maxLv >= 16) {
        maxLv = 15;
    }
    if (D_80121710.f18 & 1) {
        maxLv = 15;
    }
    if ((D_80121710.f0C & 0x100000) || (D_80121710.f18 & 0x04000000)) {
        maxLv = 16;
    }
    if ((D_80121710.f0C & 0x200000) || (D_80121710.f18 & 0x08000000)) {
        maxLv = 17;
    }
    if ((D_80121710.f0C & 0x400000) || (D_80121710.f18 & 0x10000000)) {
        maxLv = 18;
    }
    startLv = (arg0[0] > maxLv) ? maxLv : arg0[0];
    ovl1_func_8009fce0(arg1, 1 << startLv, (1 << (maxLv + 1)) - 1, startLv);
    do {
        res = ovl1_func_800a0440();
    } while (res == 0xFFFFFF);
    ovl1_func_800a35f4();
    if (res != 0xFFFFFE) {
        arg0[0] = (u8)res;
        arg0[2] = 0;
        return 1;
    }
    return 0;
}
