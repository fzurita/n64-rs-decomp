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
    u8 pad00[2];
    u8 shift;
    u8 pad03;
    u8 dcTab;
    u8 acTab;
    u8 pad06[4];
    u16 stride;
    u8 pad0C[4];
    void *buf;
    u8 pad14[0x18];
} JpegComp;

typedef struct JpegCtx {
    u16 w;
    u16 h;
    u16 flags;
    u16 pad06;
    u8 pad08[6];
    u16 memTag;
    u8 pad10[0x18];
    u16 fullW;
    u16 fullH;
    u8 pad2C[8];
    u8 *ptr;
    u8 pad38[4];
    u16 scaleW;
    u16 scaleH;
    u16 outW;
    u16 outH;
    u8 pad44[4];
    u8 huffMask;
    u8 pad49[2];
    u8 maxShift;
    u8 numComps;
    u8 pad4D[0x6AB];
    JpegComp comps[4];
    u8 pad7A8[0x2C];
    u16 mcuH;
} JpegCtx;

extern void *func_800020c0(s32, u16);
extern u8 ovl1_func_800a703c(JpegCtx *);

u8 ovl1_func_800a66a8(JpegCtx *ctx) {
    u8 ns;
    u8 i;
    u8 ss, se, ahAl;
    u8 err;

    ctx->ptr += 2;
    ns = *ctx->ptr++;
    if (ns != ctx->numComps) {
        return 0xC;
    }

    for (i = 0; i < ns; i++) {
        u8 cs = *ctx->ptr++;
        u8 tdTa;
        if (cs != i + 1) {
            return 0xE;
        }
        tdTa = *ctx->ptr++;
        ctx->comps[i].dcTab = tdTa >> 4;
        ctx->comps[i].acTab = tdTa & 0xF;
        if (!((ctx->huffMask >> (tdTa >> 4)) & 1)) {
            return 0xF;
        }
        if (!((ctx->huffMask >> ((tdTa & 0xF) + 1)) & 1)) {
            return 0xF;
        }
        ctx->outW = ctx->w;
        ctx->outH = ctx->h;
        if (ctx->flags & 0x80) {
            ctx->outW = (ctx->scaleW * ctx->w) / ctx->fullW;
            ctx->outH = (ctx->scaleH * ctx->h) / ctx->fullH;
        }
        {
            u16 rows = (ctx->outH + (ctx->mcuH - 1)) / ctx->mcuH;
            rows += (ctx->outH % ctx->mcuH) != 0;
            rows *= ctx->mcuH;
            rows >>= (ctx->maxShift - ctx->comps[i].shift);
            ctx->comps[i].buf = func_800020c0(ctx->comps[i].stride * rows, ctx->memTag);
        }
    }

    ss = *ctx->ptr++;
    se = *ctx->ptr++;
    ahAl = *ctx->ptr++;
    if (ss != 0 || se != 0x3F || ahAl != 0) {
        return 0xE;
    }
    err = ovl1_func_800a703c(ctx);
    if (err != 0) {
        return err;
    }
    return 0;
}
