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
    u8 pad0C[0x9C];
} HuffTbl;

typedef struct JpegDec {
    u8 pad00[0x0E];
    u16 memFlags;
    u8 pad10[0x48];
    HuffTbl huff[4];
} JpegDec;

extern void *func_800020c0(s32, s32);

s32 ovl1_func_800a7510(JpegDec *dec, u8 idx) {
    s32 p;
    s32 code;
    s32 si;

    p = 0;
    si = dec->huff[idx].huffsize[0];
    code = 0;
    while (dec->huff[idx].huffsize[p] != 0) {
        while (dec->huff[idx].huffsize[p] == si) {
            p++;
            code++;
        }
        if (code >= (1 << si)) {
            return 0x10;
        }
        code <<= 1;
        si++;
    }

    dec->huff[idx].huffcode = func_800020c0(p * 4, dec->memFlags);
    if (dec->huff[idx].huffcode == NULL) {
        return 6;
    }

    p = 0;
    si = dec->huff[idx].huffsize[0];
    code = 0;
    while (dec->huff[idx].huffsize[p] != 0) {
        while (dec->huff[idx].huffsize[p] == si) {
            dec->huff[idx].huffcode[p] = code;
            p++;
            code++;
        }
        code <<= 1;
        si++;
    }
    return 0;
}
