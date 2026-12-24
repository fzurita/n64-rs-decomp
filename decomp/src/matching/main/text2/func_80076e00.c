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
    u8 pad_0[0x18];
    s32 f_0x18[2];
} Unk80121710;

extern Unk80121710 D_80121710;
extern s32 D_800940d0[];
extern void *func_800770a0(void);
extern s32 func_80077054(void *, s32, s32);
extern void func_8000227c(void *);
extern u8 func_80077014(u8);

static inline s32 is_eq(s32 a, s32 b) { return a == b; }
s32 func_80076e00(s32 arg0, u8 arg1, u8 *arg2) {
    void *tbl;
    s32 hash;
    u8 i;
    u8 enabled = 0;
    u8 found = 0;
    s32 ret;

    tbl = func_800770a0();
    hash = func_80077054(tbl, arg0, 8);
    for (i = 0; i < 29; i++) {
        if (is_eq(D_800940d0[i], hash) == 1) {
            s32 bit;
            switch (arg1) {
            case 0:
                D_80121710.f_0x18[i >> 5] |= 1 << (i & 31);
                break;
            case 1:
                D_80121710.f_0x18[i >> 5] &= ~(1 << (i & 31));
                break;
            default:
                break;
            }
            found = 1;
            bit = D_80121710.f_0x18[i >> 5] & (1 << (i & 31));
            enabled = (bit != 0);
            if (bit != 0 && i >= 7 && i < 19) {
                u8 j;
                for (j = 7; j < 19; j++) {
                    D_80121710.f_0x18[j >> 5] &= ~(1 << (j & 31));
                }
                D_80121710.f_0x18[i >> 5] |= 1 << (i & 31);
            }
            break;
        }
    }
    func_8000227c(tbl);
    *arg2 = 0;
    if (found) {
        if (func_80077014(i) != 0) {
            *arg2 = 1;
        }
        if (i == 4) {
            found = 0;
        }
    }
    if (found) {
        if (enabled) {
            ret = 1;
        } else {
            ret = 2;
        }
    } else {
        ret = 0;
    }
    return ret;
}
