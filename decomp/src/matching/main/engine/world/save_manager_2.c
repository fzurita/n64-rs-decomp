/* Merged Pure-C TU: main/engine/world/save_manager_2 (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0[0x18];
    s32 f_0x18[2];
} Unk80121710;

extern Unk80121710 D_80121710;
extern s32 D_800940d0[];
extern u8 D_80094144[];

extern void func_8000227c(void *);
extern u32 *func_800020c0(u32, s32);
u8 func_80077014(u8 arg0);
u32 func_80077054(u32 *arg0, u8 *arg1, u32 arg2);
u32 *func_800770a0(void);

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

u8 func_80077014(u8 arg0) {
    u8 i = 0;
    while (1) {
        u8 c = D_80094144[i];
        if (c == 0xFF) {
            return 0;
        }
        if (c == arg0) {
            return 1;
        }
        i++;
    }
}

u32 func_80077054(u32 *arg0, u8 *arg1, u32 arg2) {
    u32 var_t0 = 0xFAC5FAC5;
    u32 var_a3;
    for (var_a3 = 0; var_a3 < arg2; var_a3++) {
        var_t0 = arg0[(var_t0 ^ arg1[var_a3]) & 0xFF] ^ (var_t0 >> 8);
    }
    return var_t0;
}

u32 *func_800770a0(void) {
    u32 *tbl = func_800020c0(0x400, 0);
    u32 i, j;
    for (i = 0; i < 256; i++) {
        u32 c = i;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c >>= 1;
            }
        }
        tbl[i] = c;
    }
    return tbl;
}
