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

typedef struct HuffTbl {
    u8 *bits;
    s8 *huffsize;
    s32 *huffcode;
    u16 numSyms;
    u16 pad0E;
    u8 *huffval;
    u8 pad14[0x94];
} HuffTbl;

typedef struct JpegDec {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x10];
    u8 htMask;
    u8 pad49[0x0F];
    HuffTbl huff[4];
} JpegDec;

extern u8 ovl1_func_800a73d4(JpegDec *, u8, u8 *);
extern u8 ovl1_func_800a7510(JpegDec *, u8);
extern void ovl1_func_800a76b8(JpegDec *, u8);

s32 ovl1_func_800a6524(JpegDec *dec) {
    u16 rem;
    u8 tc;
    u8 th;
    u8 idx;
    u8 i;
    u16 sum;
    u8 *bits;
    u8 err;

    rem = ((dec->ptr[0] << 8) | dec->ptr[1]) - 2;
    dec->ptr += 2;
    do {
        i = *dec->ptr++;
        th = i & 0xF;
        tc = i >> 4;
        bits = dec->ptr;
        if (tc >= 2 || th >= 2) {
            return 0xD;
        }
        do { idx = tc + (th << 1); } while (0);
        sum = 0;
        for (i = 0; i < 16; i++) {
            sum += *dec->ptr++;
        }
        dec->huff[idx].bits = bits;
        dec->huff[idx].huffval = dec->ptr;
        dec->huff[idx].numSyms = sum;
        for (i = 0; i < sum; i++) {
            dec->ptr++;
        }
        err = ovl1_func_800a73d4(dec, idx, bits);
        if (err != 0) {
            return err;
        }
        err = ovl1_func_800a7510(dec, idx);
        if (err != 0) {
            return err;
        }
        ovl1_func_800a76b8(dec, idx);
        rem -= 0x11;
        rem -= sum;
        dec->htMask |= (1 << idx);
    } while (rem != 0);
    return 0;
}
