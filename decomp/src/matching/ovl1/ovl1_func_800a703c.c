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
    u8 pad08[0x0C];
    s32 mcuWidth;
    s32 mcuHeight;
    s32 mcuBlocks;
    s32 mcuSampleW;
    s32 downSampleH;
    s32 downSampleW;
} CompInfo;

typedef struct JpegDec {
    u8 pad00[0x3C];
    u16 width;
    u16 height;
    u8 pad40[0x0A];
    u8 maxH;
    u8 maxV;
    u8 numComp;
    u8 pad4D[0x6AB];
    CompInfo comp[4];
    u8 pad7A8[0x14];
    u8 mcuMembership[16];
    u16 mcuCols;
    u16 blocksInMcu;
    u16 mcuRows;
} JpegDec;

s32 ovl1_func_800a703c(JpegDec *dec) {
    u32 ci;
    s32 i;

    { s32 a = dec->width - 1; s32 b = dec->maxH * 8; dec->mcuCols = (a + b) / b; }
    { s32 a = dec->height - 1; s32 b = dec->maxV * 8; dec->mcuRows = (a + b) / b; }
    dec->blocksInMcu = 0;

    for (ci = 0; ci < dec->numComp; ci++) {
        CompInfo *c = &dec->comp[ci];
        { s32 a = dec->width * c->hSamp - 1; s32 b = dec->maxH * 8; c->downSampleW = (a + b) / b; }
        { s32 a = dec->height * c->vSamp - 1; s32 b = dec->maxV * 8; c->downSampleH = (a + b) / b; }
        {
            s32 h = c->hSamp;
            s32 v = c->vSamp;
            c->mcuWidth = h;
            c->mcuHeight = v;
            c->mcuSampleW = h * 8;
            i = h * v;
            c->mcuBlocks = i;
        }
        if (dec->blocksInMcu + i > 16) {
            return 0x11;
        }
        while (i-- > 0) {
            dec->mcuMembership[dec->blocksInMcu++] = ci;
        }
        c->lastDc = 0;
    }
    return 0;
}
