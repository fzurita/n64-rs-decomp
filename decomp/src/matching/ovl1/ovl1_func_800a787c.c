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
    s32 maxcode[18];
    s32 valoffset[18];
    u8 padA4[4];
} HuffTbl;

typedef struct JpegDec {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x0C];
    u16 bitbuf;
    u16 bitcnt;
    u8 pad48[0x05];
    u8 eoi;
    u8 pad4E[0x0A];
    HuffTbl huff[4];
} JpegDec;

u8 ovl1_func_800a787c(JpegDec *dec, u8 idx) {
    s32 l = 1;
    s32 code;
    HuffTbl *h = &dec->huff[idx];

    if (dec->bitcnt == 0) {
        u8 b;
        dec->bitcnt = 8;
        if (!dec->eoi) {
            b = *dec->ptr++;
        } else {
            b = 0;
        }
        dec->bitbuf = b;
        if (b == 0xFF) {
            u8 b2 = *dec->ptr++;
            if (b2 == 0xD9) {
                dec->eoi = 1;
            }
        }
        {
            u16 buf = dec->bitbuf;
            code = (buf >> 7) & 1;
            dec->bitcnt--;
            dec->bitbuf = buf << 1;
        }
    } else {
        dec->bitcnt--;
        dec->bitbuf <<= 1;
        code = (dec->bitbuf >> 8) & 1;
    }

    while (code > h->maxcode[l]) {
        code <<= 1;
        if (dec->bitcnt == 0) {
            u8 b;
            dec->bitcnt = 8;
            if (!dec->eoi) {
                b = *dec->ptr++;
            } else {
                b = 0;
            }
            dec->bitbuf = b;
            if (b == 0xFF) {
                u8 b2 = *dec->ptr++;
                if (b2 == 0xD9) {
                    dec->eoi = 1;
                }
            }
            {
                u16 buf = dec->bitbuf;
                code |= (buf >> 7) & 1;
                dec->bitcnt--;
                dec->bitbuf = buf << 1;
            }
        } else {
            dec->bitcnt--;
            dec->bitbuf <<= 1;
            code |= (dec->bitbuf >> 8) & 1;
        }
        l++;
    }
    if (l > 16) {
        code = 0;
        l = 1;
    }
    return h->huffval[code + h->valoffset[l]];
}
