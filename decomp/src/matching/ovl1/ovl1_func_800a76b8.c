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
    u8 *bits;
    s32 f04;
    s32 *huffcode;
    s32 f0C;
    u8 *huffval;
    s32 maxcode[18];
    s32 valoffset[17];
    s32 fA0;
    u32 numsyms;
} HuffTbl;

typedef struct {
    u8 pad[0x58];
    HuffTbl tbl[4];
} JpegDec;

s32 ovl1_func_800a76b8(JpegDec *arg0, u8 arg1) {
    HuffTbl *t = &arg0->tbl[arg1];
    s32 p = 0;
    s32 l;
    u32 i;

    for (l = 1; l <= 16; l++) {
        if (t->bits[l - 1] != 0) {
            t->valoffset[l] = p - t->huffcode[p];
            p += t->bits[l - 1];
            t->maxcode[l] = t->huffcode[p - 1];
        } else {
            t->maxcode[l] = -1;
            t->valoffset[l] = -1;
        }
    }
    t->maxcode[17] = 0xFFFFF;
    if (!(arg1 & 1)) {
        for (i = 0; i <= t->numsyms; i++) {
            if (t->huffval[i] >= 16) {
                return 16;
            }
        }
    }
    return 0;
}
