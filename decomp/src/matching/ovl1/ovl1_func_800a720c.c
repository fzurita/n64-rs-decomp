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

typedef struct CompInfo {
    u8 id;
    u8 hSamp;
    u8 vSamp;
    u8 qtIdx;
    u8 dcTbl;
    u8 acTbl;
    s16 lastDc;
    u8 pad08[0x24];
} CompInfo;

typedef struct JpegDec {
    u8 pad00[0x6F8];
    CompInfo comp[4];
} JpegDec;

extern void func_80007ff0(void *, s32, s32);
extern s32 ovl1_func_800a77a0(JpegDec *, u8);
extern s32 ovl1_func_800a787c(JpegDec *, u8);
extern const u8 ovl1_D_80096da0[];

static __inline__ s16 huff_extend(s16 x, s32 s) {
    if (x < (1 << (s - 1))) {
        return x + 1 + (-1 << s);
    }
    return x;
}

void ovl1_func_800a720c(JpegDec *dec, u8 ci, s16 *block) {
    s16 diff;
    s32 s;
    s32 r;
    s32 k;
    u8 dcTbl;
    u8 acTbl;

    func_80007ff0(block, 0, 0x80);
    diff = 0;
    dcTbl = dec->comp[ci].dcTbl * 2;
    acTbl = dec->comp[ci].acTbl * 2 + 1;

    s = ovl1_func_800a787c(dec, dcTbl);
    if (s != 0) {
        s32 v;
        r = ovl1_func_800a77a0(dec, s);
        if ((s16)r < (1 << (s - 1))) {
            s32 t = r + 1;
            v = t + (-1 << s);
        } else {
            v = r;
        }
        diff = v;
    }
    dec->comp[ci].lastDc += diff;
    block[0] = dec->comp[ci].lastDc;

    for (k = 1; k < 64; k++) {
        s32 val;
        s = ovl1_func_800a787c(dec, acTbl);
        val = s >> 4;
        s &= 0xF;
        if (s != 0) {
            k += val;
            val = ovl1_func_800a77a0(dec, s);
            if (val < (1 << (s - 1))) {
                if ((((u32)s << 1) & 1U)) { dec->comp[0].id = 0; }
                val += 1;
                val += (-1 << s);
            }
            block[ovl1_D_80096da0[k]] = val;
        } else {
            if (val != 0xF) {
                break;
            }
            k += 0xF;
        }
    }
}
