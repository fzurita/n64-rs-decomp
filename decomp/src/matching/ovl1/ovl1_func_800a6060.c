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

typedef struct JpegComp {
    u8 id;
    u8 hSamp;
    u8 vSamp;
    u8 qTab;
    u8 pad04[4];
    s32 compW;
    s32 compH;
    u8 pad10[0x1C];
} JpegComp;

typedef struct JpegCtx {
    u16 tileW;
    u16 tileH;
    u16 flags;
    u8 pad06[0x2E];
    u8 *ptr;
    u8 pad38[4];
    u16 imgW;
    u16 imgH;
    u8 pad40[0xA];
    u8 maxH;
    u8 maxV;
    u8 numComps;
    u8 pad4D[0x6AB];
    JpegComp comps[4];
    u8 pad7A8[0x2C];
    u16 mcuH;
} JpegCtx;

u8 ovl1_func_800a6060(JpegCtx *ctx) {
    u8 i;
    u8 prec;
    s32 h1;
    s32 v8;
    s32 mcuRows;
    JpegComp *comp;

    ctx->ptr += 2;
    prec = *ctx->ptr++;
    if (prec != 8) {
        return 0xA;
    }

    ctx->imgH = ((u16)ctx->ptr[0] << 8) | ctx->ptr[1];
    ctx->ptr += 2;
    ctx->imgW = ((u16)ctx->ptr[0] << 8) | ctx->ptr[1];
    ctx->ptr += 2;

    if (!(ctx->flags & 0x40)) {
        if ((ctx->imgW % ctx->tileW) != 0 || (ctx->imgH % ctx->tileH) != 0) {
            return 0x15;
        }
    }

    ctx->numComps = *ctx->ptr++;
    if (ctx->numComps != 3 && ctx->numComps != 1) {
        return 0xC;
    }

    for (i = 0; i < ctx->numComps; i++) {
        ctx->comps[i].id = *ctx->ptr++;
        if (ctx->comps[i].id != i + 1) {
            return 0x13;
        }
        prec = *ctx->ptr++;
        ctx->comps[i].hSamp = prec >> 4;
        ctx->comps[i].vSamp = prec & 0xF;
        ctx->comps[i].qTab = *ctx->ptr++;
    }

    ctx->maxH = 1;
    ctx->maxV = 1;
    for (i = 0; i < ctx->numComps; i++) {
        comp = &ctx->comps[i];
        ctx->maxH = (comp->hSamp < ctx->maxH) ? ctx->maxH : comp->hSamp;
        ctx->maxV = (comp->vSamp < ctx->maxV) ? ctx->maxV : comp->vSamp;
    }

    h1 = ctx->imgH - 1;
    v8 = ctx->maxV * 8;
    mcuRows = (h1 + v8) / v8;
    ctx->mcuH = (h1 + mcuRows) / mcuRows;

    for (i = 0; i < ctx->numComps; i++) {
        comp = &ctx->comps[i];
        comp->compW = (ctx->imgW * comp->hSamp + (ctx->maxH - 1)) / ctx->maxH;
        comp->compH = (ctx->imgH * comp->vSamp + (ctx->maxV - 1)) / ctx->maxV;
    }

    return 0;
}
