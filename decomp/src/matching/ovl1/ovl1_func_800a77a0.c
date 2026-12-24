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

typedef struct JpegDec {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x0C];
    u16 bitbuf;
    u16 bitcnt;
    u8 pad48[0x05];
    u8 eoi;
} JpegDec;

s32 ovl1_func_800a77a0(JpegDec *dec, u8 nbits) {
    u8 i;
    s32 res = 0;

    for (i = 0; i < nbits; i++) {
        res <<= 1;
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
                res += (buf >> 7) & 1;
                dec->bitcnt--;
                dec->bitbuf = buf << 1;
            }
        } else {
            dec->bitcnt--;
            dec->bitbuf <<= 1;
            res += (dec->bitbuf >> 8) & 1;
        }
    }
    return res;
}
