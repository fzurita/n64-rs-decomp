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
    u8 *huffsize;
    u8 pad04[0x9C];
    s32 lastp;
    u8 padA4[4];
} HuffTbl;

typedef struct JpegDec {
    u8 pad00[0x0E];
    u16 memFlags;
    u8 pad10[0x4C];
    HuffTbl huff[4];
} JpegDec;

extern void *func_800020c0(s32, s32);

s32 ovl1_func_800a73d4(JpegDec *dec, u8 idx, u8 *bits) {
    s32 p;
    s32 i;
    s32 j;

    p = 0;
    for (i = 1; i <= 16; i++) {
        j = bits[i - 1];
        if (j < 0 || p + j > 256) {
            return 0x10;
        }
        while (j--) {
            p++;
        }
    }
    dec->huff[idx].huffsize = func_800020c0(p + 1, dec->memFlags);
    if (dec->huff[idx].huffsize == NULL) {
        return 6;
    }
    p = 0;
    for (i = 1; i <= 16; i++) {
        j = bits[i - 1];
        while (j--) {
            dec->huff[idx].huffsize[p++] = i;
        }
    }
    dec->huff[idx].huffsize[p] = 0;
    dec->huff[idx].lastp = p;
    return 0;
}
