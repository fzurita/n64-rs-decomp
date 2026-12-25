/* Merged Pure-C TU: ovl1/libjpeg/f5jpeg (21 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0xE];
    u16 memFlags;
    u8 pad10[0x20];
    u8 *buf;
    u8 *ptr;
    u8 *scanPtr;
} JpegDec;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    s32 f08;
    s32 f0C;
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[0x1E];
    void *f34;
    void *f38;
    u8 pad3C[0xA];
    s16 f46;
    u8 pad48[5];
    u8 f4D;
    u8 pad4E[2];
    u8 *f50;
    u8 *f54;
    u8 pad58[0x77A];
    s16 f7D2;
    u8 pad7D4[4];
    void *f7D8;
    void *f7DC;
    void *f7E0;
    void *f7E4;
    s16 f7E8;
    s16 f7EA;
    s16 f7EC;
    s16 f7EE;
} JpegDec_u1;
typedef struct {
    u8 pad0[4];
    void *f04;
    void *f08;
    u8 padC[0x9C];
} HuffTbl;
typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x18];
} JpegComp;
typedef struct {
    u8 pad0[0x30];
    void *f30;
    u8 pad34[0x14];
    u8 f48;
    u8 pad49[7];
    u8 *f50;
    u8 *f54;
    HuffTbl tbl[4];
    u8 pad2F8[0x400];
    JpegComp comps[3];
    void *f77C;
    u8 pad780[0x58];
    void *f7D8;
    void *f7DC;
    void *f7E0;
    void *f7E4;
} JpegDec_u2;
typedef struct JpegDec_u3 {
    u8 pad00[0x30];
    u8 *base;
    u8 *ptr;
} JpegDec_u3;
typedef struct JpegComp_u4 {
    u8 id;
    u8 hSamp;
    u8 vSamp;
    u8 qTab;
    u8 pad04[4];
    s32 compW;
    s32 compH;
    u8 pad10[0x1C];
} JpegComp_u4;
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
    JpegComp_u4 comps[4];
    u8 pad7A8[0x2C];
    u16 mcuH;
} JpegCtx;
typedef struct JpegDec_u5 {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x11];
    u8 qtMask;
    u8 pad4A[0x2AE];
    f32 qtables[4][64];
} JpegDec_u5;
typedef struct HuffTbl_u6 {
    u8 *bits;
    s8 *huffsize;
    s32 *huffcode;
    u16 numSyms;
    u16 pad0E;
    u8 *huffval;
    u8 pad14[0x94];
} HuffTbl_u6;
typedef struct JpegDec_u6 {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x10];
    u8 htMask;
    u8 pad49[0x0F];
    HuffTbl_u6 huff[4];
} JpegDec_u6;
typedef struct JpegComp_u7 {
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
} JpegComp_u7;
typedef struct JpegCtx_u7 {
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
    JpegComp_u7 comps[4];
    u8 pad7A8[0x2C];
    u16 mcuH;
} JpegCtx_u7;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[0x11];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[8];
} JpegComp_u8;
typedef struct {
    u8 pad0[0x4B];
    u8 f4B;
    u8 f4C;
    u8 pad4D[0x6AB];
    JpegComp_u8 comps[3];
    s32 f77C[16];
    u8 f7BC[16];
    u16 f7CC;
    u16 f7CE;
    u16 f7D0;
    u16 f7D2;
    u16 f7D4;
    u8 pad7D6[0x16];
    u16 f7EC;
} JpegDec_u8;
typedef struct JpegComp_u9 {
    u8 pad00[3];
    u8 quantIdx;
    u32 pad04;
    u32 rowStride;
    u32 pad0C;
    u8 *outBuf;
    u8 pad14[0x18];
} JpegComp_u9;
typedef struct JpegDec_u9 {
    u8 pad00[0x50];
    u8 *rangeLimit;
    u8 pad54[0x2A4];
    f32 quantTbl[4][64];
    JpegComp_u9 comps[4];
} JpegDec_u9;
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
typedef struct JpegDec_u10 {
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
} JpegDec_u10;
typedef struct CompInfo_u11 {
    u8 id;
    u8 hSamp;
    u8 vSamp;
    u8 qtIdx;
    u8 dcTbl;
    u8 acTbl;
    s16 lastDc;
    u8 pad08[0x24];
} CompInfo_u11;
typedef struct JpegDec_u11 {
    u8 pad00[0x6F8];
    CompInfo_u11 comp[4];
} JpegDec_u11;
typedef struct HuffTbl_u12 {
    u8 *huffsize;
    u8 pad04[0x9C];
    s32 lastp;
    u8 padA4[4];
} HuffTbl_u12;
typedef struct JpegDec_u12 {
    u8 pad00[0x0E];
    u16 memFlags;
    u8 pad10[0x4C];
    HuffTbl_u12 huff[4];
} JpegDec_u12;
typedef struct HuffTbl_u13 {
    u8 *bits;
    s8 *huffsize;
    s32 *huffcode;
    u8 pad0C[0x9C];
} HuffTbl_u13;
typedef struct JpegDec_u13 {
    u8 pad00[0x0E];
    u16 memFlags;
    u8 pad10[0x48];
    HuffTbl_u13 huff[4];
} JpegDec_u13;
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
} HuffTbl_u14;
typedef struct {
    u8 pad[0x58];
    HuffTbl_u14 tbl[4];
} JpegDec_u14;
typedef struct JpegDec_u15 {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x0C];
    u16 bitbuf;
    u16 bitcnt;
    u8 pad48[0x05];
    u8 eoi;
} JpegDec_u15;
typedef struct HuffTbl_u16 {
    u8 *bits;
    s8 *huffsize;
    s32 *huffcode;
    u16 numSyms;
    u16 pad0E;
    u8 *huffval;
    s32 maxcode[18];
    s32 valoffset[18];
    u8 padA4[4];
} HuffTbl_u16;
typedef struct JpegDec_u16 {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x0C];
    u16 bitbuf;
    u16 bitcnt;
    u8 pad48[0x05];
    u8 eoi;
    u8 pad4E[0x0A];
    HuffTbl_u16 huff[4];
} JpegDec_u16;
typedef struct JpegDec_u17 {
    u8 pad00[0x04];
    u16 flags;
    u8 pad06[0x08];
    u16 memFlags;
    u8 pad10[0x08];
    f32 ycc[4];
    u8 pad28[0x7B0];
    s32 *crR;
    s32 *cbB;
    s32 *crG;
    s32 *cbG;
} JpegDec_u17;
typedef struct JpegComp_u18 {
    u8 id;
    u8 h;
    u8 v;
    u8 q;
    u8 dc;
    u8 ac;
    u8 pad06[2];
    s32 width;
    s32 height;
    u8 *image;
    u8 pad14[0x18];
} JpegComp_u18;
typedef struct JpegDither {
    u8 r;
    u8 g;
    u8 b;
} JpegDither;
typedef struct JpegDec_u18 {
    u16 tileW;
    u16 tileH;
    u16 flags;
    u16 pad06;
    s32 mode;
    u8 pad0C[4];
    s16 bias[3];
    u8 pad16[0x12];
    u16 offX;
    u16 offY;
    u8 pad2C[0x10];
    u16 width;
    u16 height;
    u16 stripW;
    u16 stripH;
    u8 pad44[6];
    u8 sampH;
    u8 sampV;
    u8 ncomp;
    u8 pad4D[3];
    u8 *rangeLimit;
    u8 pad54[0x6A4];
    JpegComp_u18 comps[4];
    u8 pad7A8[0x2C];
    u16 mcuHeight;
    u16 pad7D6;
    s32 *crToR;
    s32 *cbToB;
    s32 *crToG;
    s32 *cbToG;
    u16 stripX;
    u16 stripY;
    u16 rowOffset;
    u16 rowsReady;
    JpegDither dither[0x800];
} JpegDec_u18;
typedef struct JpegDec_u19 {
    u8 pad00[0x0E];
    u16 memFlags;
    u8 pad10[0x40];
    u8 *rangeLim;
    u8 *rangeLim5;
} JpegDec_u19;
typedef struct {
    u8 pad0[0xE];
    u16 f0E;
    u8 pad10[0x76C];
    s32 f77C[16];
} Unk800a8b1c;

extern s32 D_801288cc;
extern const u8 ovl1_D_80096da0[];
extern const f64 ovl1_D_80096df0[];

extern s32 func_800051dc(s32, s32, s32, s32, s32);
extern u8 func_800053a0(s32, s32);
extern s32 func_8000548c(s32, s32);
extern u8 func_800055a0(s32, s32, s32, s32, s32, u8 *);
extern void func_8000227c(void *);
extern void c_memcpy(void *, void *, s32);
s32 ovl1_func_800a5bf0(JpegDec_u1 *arg0, void *arg1);
s32 ovl1_func_800a5f14(JpegDec_u3 *dec);
u8 ovl1_func_800a6060(JpegCtx *ctx);
s32 ovl1_func_800a63d4(JpegDec_u5 *dec);
s32 ovl1_func_800a6524(JpegDec_u6 *dec);
u8 ovl1_func_800a66a8(JpegCtx_u7 *ctx);
void ovl1_func_800a6b58(JpegDec_u9 *dec, u8 compIdx, s16 *inptr, s32 outX, s32 outY);
s32 ovl1_func_800a703c(JpegDec_u10 *dec);
void ovl1_func_800a720c(JpegDec_u11 *dec, u8 ci, s16 *block);
s32 ovl1_func_800a73d4(JpegDec_u12 *dec, u8 idx, u8 *bits);
s32 ovl1_func_800a7510(JpegDec_u13 *dec, u8 idx);
s32 ovl1_func_800a76b8(JpegDec_u14 *arg0, u8 arg1);
s32 ovl1_func_800a77a0(JpegDec_u15 *dec, u8 nbits);
s32 ovl1_func_800a787c(JpegDec_u16 *dec, u8 idx);
void ovl1_func_800a7a54(JpegDec_u17 *dec);
void ovl1_func_800a8a18(JpegDec_u19 *dec);
void ovl1_func_800a8b1c(Unk800a8b1c *arg0);

JpegDec *ovl1_func_800a5920(s32 arg0, s32 arg1, u8 *errOut, s32 arg3) {
    extern void *func_800020c0(s32, u32);
    extern s32 func_80007ff0(void *, s32, s32);

    JpegDec *dec;
    s32 size;
    s32 fh;
    u8 err;
    u8 done;

    dec = (JpegDec *)func_800020c0(0x1FF0, 0);
    if (dec == NULL) {
        goto err_mem;
    }
    func_80007ff0(dec, 0, 0x1FF0);
    err = ovl1_func_800a5bf0(dec, arg1);
    if (err != 0) {
        goto err_ret;
    }
    size = func_8000548c(D_801288cc, arg0);
    if (size == 0) {
        goto err_open;
    }
    if (size == -1) {
        goto err_open;
    }
    dec->buf = (u8 *)func_800020c0(size, dec->memFlags);
    if (dec->buf == NULL) {
        goto err_mem;
    }
    fh = func_800051dc(arg3, 0, D_801288cc, arg0, 0);
    if (func_800055a0(arg3, 0, fh, 0, size, dec->buf)) {
        goto err_read;
    }
    func_800053a0(arg3, fh);
    ovl1_func_800a8b1c(dec);
    done = 0;
    dec->ptr = dec->buf;
    do {
        if (*dec->ptr++ != 0xFF) {
            goto err_fmt;
        }
        while (*dec->ptr == 0xFF) {
            dec->ptr++;
        }
        err = *dec->ptr++;
        switch (err) {
        case 0xD8:
            err = ovl1_func_800a5f14(dec);
            goto check_err;
        case 0xC1:
        case 0xC2:
        case 0xC3:
        case 0xC5:
        case 0xC6:
        case 0xC7:
        case 0xC8:
        case 0xC9:
        case 0xCA:
        case 0xCB:
        case 0xCD:
        case 0xCE:
        case 0xCF:
            *errOut = 5;
            return NULL;
        case 0xC0:
            err = ovl1_func_800a6060(dec);
            goto check_err;
        case 0xDB:
            err = ovl1_func_800a63d4(dec);
            goto check_err;
        case 0xC4:
            err = ovl1_func_800a6524(dec);
        check_err:
            if (err != 0) {
                goto err_ret;
            }
            break;
        case 0xDA:
            err = ovl1_func_800a66a8(dec);
            done = 1;
            if (err != 0) {
                goto err_ret;
            }
            dec->scanPtr = dec->ptr;
            break;
        case 0xFE: {
            u32 hi = dec->ptr[0]; u32 lo = dec->ptr[1]; u32 len = (lo | (hi << 8)) - 2;
            u32 i;
            dec->ptr += 2;
            for (i = 0; i < len; i++) {
                dec->ptr++;
            }
            break;
        }
        default: {
            u8 e = 0xB;
            do { do { do { do { do { *errOut = e; } while (0); } while (0); } while (0); } while (0); } while (0);
            return NULL;
        }
        }
    } while (!done);
    *errOut = 0;
    return dec;
err_mem:
    *errOut = 6;
    return NULL;
err_open:
    *errOut = 1;
    return NULL;
err_read:
    *errOut = 2;
    return NULL;
err_fmt:
    *errOut = 3;
    return NULL;
err_ret:
    *errOut = err;
    return NULL;
}

s32 ovl1_func_800a5bf0(JpegDec_u1 *arg0, void *arg1) {
    c_memcpy(arg0, arg1, 0x30);
    if ((arg0->f04 & 1) && ((arg0->f10 < -0x100) || (arg0->f10 > 0x100))) {
        return 0x12;
    }
    if ((arg0->f04 & 2) && ((arg0->f12 < -0x100) || (arg0->f12 > 0x100))) {
        return 0x12;
    }
    if ((arg0->f04 & 4) && ((arg0->f14 < -0x100) || (arg0->f14 > 0x100))) {
        return 0x12;
    }
    if ((arg0->f0C != 0) && (arg0->f0C != 4)) {
        return 0x12;
    }
    if ((arg0->f04 & 0x100) && ((arg0->f00 * arg0->f02) > 0x800)) {
        return 0x12;
    }
    if (arg0->f50 != NULL) {
        arg0->f50 -= 0x100;
        func_8000227c(arg0->f50);
    }
    if (arg0->f54 != NULL) {
        arg0->f54 -= 0x100;
        func_8000227c(arg0->f54);
    }
    ovl1_func_800a8a18(arg0);
    if (arg0->f7D8 != NULL) {
        func_8000227c(arg0->f7D8);
    }
    if (arg0->f7DC != NULL) {
        func_8000227c(arg0->f7DC);
    }
    if (arg0->f7E0 != NULL) {
        func_8000227c(arg0->f7E0);
    }
    if (arg0->f7E4 != NULL) {
        func_8000227c(arg0->f7E4);
    }
    ovl1_func_800a7a54(arg0);
    if ((arg0->f08 < 2) || (arg0->f08 > 5)) {
        return 0x16;
    }
    arg0->f46 = 0;
    arg0->f7EC = 0;
    arg0->f7EE = 0;
    arg0->f7D2 = 0;
    arg0->f7E8 = 0;
    arg0->f7EA = 0;
    arg0->f4D = 0;
    arg0->f34 = arg0->f38;
    return 0;
}

void ovl1_func_800a5d98(JpegDec_u2 *arg0) {
    u8 i;

    if (arg0 != NULL) {
        for (i = 0; i < 4; i++) {
            if ((arg0->f48 >> i) & 1) {
                func_8000227c(arg0->tbl[i].f04);
                func_8000227c(arg0->tbl[i].f08);
            }
        }
        for (i = 0; i < 3; i++) {
            if (arg0->comps[i].f10 != NULL) {
                func_8000227c(arg0->comps[i].f10);
            }
        }
        if (arg0->f77C != NULL) {
            func_8000227c(arg0->f77C);
        }
        if (arg0->f50 != NULL) {
            arg0->f50 -= 0x100;
            func_8000227c(arg0->f50);
        }
        if (arg0->f54 != NULL) {
            arg0->f54 -= 0x100;
            func_8000227c(arg0->f54);
        }
        if (arg0->f7D8 != NULL) {
            func_8000227c(arg0->f7D8);
        }
        if (arg0->f7DC != NULL) {
            func_8000227c(arg0->f7DC);
        }
        if (arg0->f7E0 != NULL) {
            func_8000227c(arg0->f7E0);
        }
        if (arg0->f7E4 != NULL) {
            func_8000227c(arg0->f7E4);
        }
        if (arg0->f30 != NULL) {
            func_8000227c(arg0->f30);
        }
    }
    func_8000227c(arg0);
}

static __inline__ u16 read_u16_be(JpegDec_u3 *dec) {
    u16 v = (dec->ptr[0] << 8) | dec->ptr[1];
    dec->ptr += 2;
    return v;
}

s32 ovl1_func_800a5f14(JpegDec_u3 *dec) {
    u8 hdr[2] = { 0xFF, 0xE0 };
    u8 jfif[5] = "JFIF";
    u32 i;
    u16 len;
    u16 ver;
    u8 tw;
    u8 th;

    for (i = 0; i < 2; i++) {
        if (*dec->ptr++ != hdr[i]) {
            return 3;
        }
    }
    len = read_u16_be(dec);
    for (i = 0; i < 5; i++) {
        if (*dec->ptr++ != jfif[i]) {
            return 3;
        }
    }
    ver = read_u16_be(dec);
    if (ver != 0x101) {
        return 4;
    }
    for (i = 0; i < 5; i++) {
        dec->ptr++;
    }
    tw = *dec->ptr++;
    th = *dec->ptr++;
    if (tw != 0 || th != 0) {
        return 7;
    }
    if ((u32)(dec->ptr - dec->base) != (u32)(len + 4)) {
        return 8;
    }
    return 0;
}

u8 ovl1_func_800a6060(JpegCtx *ctx) {
    u8 i;
    u8 prec;
    s32 h1;
    s32 v8;
    s32 mcuRows;
    JpegComp_u4 *comp;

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

s32 ovl1_func_800a63d4(JpegDec_u5 *dec) {
    f32 tmp[64];
    u16 rem;
    u16 id;
    u16 i;
    u16 row;
    u16 col;

    {
        rem = ((dec->ptr[0] << 8) | dec->ptr[1]) - 2;
        dec->ptr += 2;
    }
    do {
        id = *dec->ptr++;
        if (id >= 4) {
            return 9;
        }
        for (i = 0; i < 64; i++) {
            tmp[ovl1_D_80096da0[i]] = (f32)*dec->ptr++;
        }
        dec->qtMask |= (1 << id);
        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                dec->qtables[id][i] = (f32)((f64)tmp[i] * ovl1_D_80096df0[row] * ovl1_D_80096df0[col]);
                i++;
            }
        }
        rem -= 0x41;
    } while (rem != 0);
    return 0;
}

s32 ovl1_func_800a6524(JpegDec_u6 *dec) {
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

u8 ovl1_func_800a66a8(JpegCtx_u7 *ctx) {
    extern void *func_800020c0(s32, u16);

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

s32 ovl1_func_800a6960(JpegDec_u8 *arg0) {
    u8 i;
    u8 j;
    u8 comp;
    u8 y;
    u8 x;
    u8 blk;
    s32 sy;
    s32 sx;

    for (i = 0; i < arg0->f7CC; i++) {
        for (j = 0; j < arg0->f7CE; j++) {
            ovl1_func_800a720c(arg0, arg0->f7BC[j], arg0->f77C[j]);
        }
        blk = 0;
        for (comp = 0; comp < arg0->f4C; comp++) {
            JpegComp_u8 *c = &arg0->comps[comp];
            sy = arg0->f7EC >> (arg0->f4B - c->f02);
            for (y = 0; y < c->f18; y++) {
                sx = i * c->f20;
                for (x = 0; x < c->f14; x++) {
                    ovl1_func_800a6b58(arg0, comp, arg0->f77C[blk + x], sx, sy);
                    sx += 8;
                }
                blk += (u8)c->f14;
                sy += 8;
            }
        }
    }
    arg0->f7D2 += 1;
    arg0->f7EC += arg0->f7D4;
    return arg0->f7D2 >= arg0->f7D0;
}

void ovl1_func_800a6b58(JpegDec_u9 *dec, u8 compIdx, s16 *inptr, s32 outX, s32 outY) {
    f32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    f32 tmp10, tmp11, tmp12, tmp13;
    f32 z5, z10, z11, z12, z13;
    f32 *quantptr;
    f32 *wsptr;
    u8 *outptr;
    u8 *rangeLimit;
    u32 ctr;
    f32 workspace[64];

    quantptr = dec->quantTbl[dec->comps[compIdx].quantIdx];
    rangeLimit = dec->rangeLimit + 128;
    wsptr = workspace;
    for (ctr = 8; ctr > 0; ctr--) {
        if (inptr[8] == 0 && inptr[16] == 0 && inptr[24] == 0 && inptr[32] == 0 &&
            inptr[40] == 0 && inptr[48] == 0 && inptr[56] == 0) {
            f32 dcval = (f32)inptr[0] * quantptr[0];
            wsptr[56] = dcval;
            wsptr[48] = dcval;
            wsptr[40] = dcval;
            wsptr[32] = dcval;
            wsptr[24] = dcval;
            wsptr[16] = dcval;
            wsptr[8] = dcval;
            wsptr[0] = dcval;
            inptr++;
            quantptr++;
            wsptr++;
            continue;
        }
        tmp0 = (f32)inptr[0] * quantptr[0];
        tmp1 = (f32)inptr[16] * quantptr[16];
        tmp2 = (f32)inptr[32] * quantptr[32];
        tmp3 = (f32)inptr[48] * quantptr[48];

        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;
        tmp13 = tmp1 + tmp3;
        tmp12 = (tmp1 - tmp3) * 1.414213562f - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        tmp4 = (f32)inptr[8] * quantptr[8];
        tmp5 = (f32)inptr[24] * quantptr[24];
        tmp6 = (f32)inptr[40] * quantptr[40];
        tmp7 = (f32)inptr[56] * quantptr[56];

        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;

        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;

        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        wsptr[0] = tmp0 + tmp7;
        wsptr[56] = tmp0 - tmp7;
        wsptr[8] = tmp1 + tmp6;
        wsptr[48] = tmp1 - tmp6;
        wsptr[16] = tmp2 + tmp5;
        wsptr[40] = tmp2 - tmp5;
        wsptr[32] = tmp3 + tmp4;
        wsptr[24] = tmp3 - tmp4;

        inptr++;
        quantptr++;
        wsptr++;
    }

    wsptr = workspace;
    for (ctr = 0; ctr < 8; ctr++) {
        outptr = &dec->comps[compIdx].outBuf[outX + (outY + ctr) * dec->comps[compIdx].rowStride];

        tmp10 = wsptr[0] + wsptr[4];
        tmp11 = wsptr[0] - wsptr[4];
        tmp13 = wsptr[2] + wsptr[6];
        tmp12 = (wsptr[2] - wsptr[6]) * 1.414213562f - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        z13 = wsptr[5] + wsptr[3];
        z10 = wsptr[5] - wsptr[3];
        z11 = wsptr[1] + wsptr[7];
        z12 = wsptr[1] - wsptr[7];

        tmp7 = z11 + z13;
        tmp11 = (z11 - z13) * 1.414213562f;

        z5 = (z10 + z12) * 1.847759065f;
        tmp10 = 1.082392200f * z12 - z5;
        tmp12 = -2.613125930f * z10 + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        outptr[0] = rangeLimit[(((s32)(tmp0 + tmp7) + 4) >> 3) & 0x3FF];
        outptr[7] = rangeLimit[(((s32)(tmp0 - tmp7) + 4) >> 3) & 0x3FF];
        outptr[1] = rangeLimit[(((s32)(tmp1 + tmp6) + 4) >> 3) & 0x3FF];
        outptr[6] = rangeLimit[(((s32)(tmp1 - tmp6) + 4) >> 3) & 0x3FF];
        outptr[2] = rangeLimit[(((s32)(tmp2 + tmp5) + 4) >> 3) & 0x3FF];
        outptr[5] = rangeLimit[(((s32)(tmp2 - tmp5) + 4) >> 3) & 0x3FF];
        outptr[4] = rangeLimit[(((s32)(tmp3 + tmp4) + 4) >> 3) & 0x3FF];
        outptr[3] = rangeLimit[(((s32)(tmp3 - tmp4) + 4) >> 3) & 0x3FF];
        wsptr += 8;
    }
}

s32 ovl1_func_800a703c(JpegDec_u10 *dec) {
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

static __inline__ s16 huff_extend(s16 x, s32 s) {
    if (x < (1 << (s - 1))) {
        return x + 1 + (-1 << s);
    }
    return x;
}

void ovl1_func_800a720c(JpegDec_u11 *dec, u8 ci, s16 *block) {
    extern void func_80007ff0(void *, s32, s32);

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

s32 ovl1_func_800a73d4(JpegDec_u12 *dec, u8 idx, u8 *bits) {
    extern void *func_800020c0(s32, s32);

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

s32 ovl1_func_800a7510(JpegDec_u13 *dec, u8 idx) {
    extern void *func_800020c0(s32, s32);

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

s32 ovl1_func_800a76b8(JpegDec_u14 *arg0, u8 arg1) {
    HuffTbl_u14 *t = &arg0->tbl[arg1];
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

s32 ovl1_func_800a77a0(JpegDec_u15 *dec, u8 nbits) {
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

s32 ovl1_func_800a787c(JpegDec_u16 *dec, u8 idx) {
    s32 l = 1;
    s32 code;
    HuffTbl_u16 *h = &dec->huff[idx];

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

void ovl1_func_800a7a54(JpegDec_u17 *dec) {
    extern void *func_800020c0(s32, s32);

    f32 c[4];
    s32 i;
    s32 x;

    if (dec->flags & 0x20) {
        for (i = 0; i < 4; i++) {
            c[i] = dec->ycc[i];
        }
    } else {
        c[0] = 1.402f;
        c[1] = 1.772f;
        c[2] = 0.71414f;
        c[3] = 0.34414f;
    }
    dec->crR = func_800020c0(0x400, dec->memFlags);
    dec->cbB = func_800020c0(0x400, dec->memFlags);
    dec->crG = func_800020c0(0x400, dec->memFlags);
    dec->cbG = func_800020c0(0x400, dec->memFlags);
    for (i = 0, x = -128; i < 256; i++, x++) {
        dec->crR[i] = ((s32)(c[0] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        dec->cbB[i] = ((s32)(c[1] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        dec->crG[i] = -(s32)(c[2] * 65536.0f + 0.5f) * x;
        dec->cbG[i] = -(s32)(c[3] * 65536.0f + 0.5f) * x + 0x8000;
    }
}

s32 ovl1_func_800a7c0c(JpegDec_u18 *d, u8 *out) {
    extern void func_80007ff0(void *, s32, s32);

    u8 *lutR;
    u8 *lutG;
    u8 *lutB;
    s32 idx;
    s32 pitch;
    u16 y;
    u16 x;
    u16 yy;
    u16 px;

    if (d->stripX == d->width && d->stripY == d->height) {
        return 0;
    }

    if (d->rowsReady < d->stripY + d->stripH) {
        s16 keep = d->rowsReady - d->stripY;
        if (keep > 0) {
            s16 i;
            for (i = 0; i < d->ncomp; i++) {
                c_memcpy(d->comps[i].image, d->comps[i].image + d->comps[i].width * d->stripH, keep * d->comps[i].width);
            }
            d->rowOffset = keep;
        } else {
            d->rowOffset = 0;
        }
        while (d->rowsReady < d->stripY + d->stripH) {
            ovl1_func_800a6960(d);
            d->rowsReady += d->mcuHeight;
        }
    }

    lutR = d->rangeLimit;
    if (d->flags & 1) {
        lutR += d->bias[0];
    }
    lutG = d->rangeLimit;
    if (d->flags & 2) {
        lutG += d->bias[1];
    }
    lutB = d->rangeLimit;
    if (d->flags & 4) {
        lutB += d->bias[2];
    }

    pitch = d->comps[0].width;
    idx = 0;
    if (d->mode == 4 || d->mode == 5) {
        if (d->mode == 4) {
            for (y = 0; y < d->tileH; y++) {
                for (x = d->stripX; x < d->stripX + d->tileW; x++) {
                    yy = d->comps[0].image[x + y * pitch];
                    if (x & 1) {
                        out[idx++] |= yy & 0xF0;
                    } else {
                        out[idx] = yy >> 4;
                    }
                }
            }
        } else {
            for (y = 0; y < d->tileH; y++) {
                for (x = d->stripX; x < d->stripX + d->tileW; x++) {
                    out[idx++] = d->comps[0].image[x + y * pitch];
                }
            }
        }
    } else {
        s32 cpitch = d->comps[1].width;
        u8 shX = d->sampH - d->comps[1].h;
        u8 shY = d->sampV - d->comps[1].v;
        u16 r, g, b;
        s16 dx;
        s32 cOff;

        if (d->mode == 2 && (d->flags & 8)) {
            if (d->flags & 0x80) {
                for (y = 0; y < d->tileH; y++) {
                    for (x = 0; x < d->tileW; x++) {
                        u16 py;
                        s32 cidx;
                        u8 cr, cb;
                        py = (y * d->height) / d->offY;
                        px = d->stripX + (x * d->width) / d->offX;
                        yy = d->comps[0].image[px + py * pitch];
                        cidx = (px >> shX) + (py >> shY) * cpitch;
                        cr = d->comps[2].image[cidx];
                        cb = d->comps[1].image[cidx];
                        r = lutR[yy + d->crToR[cr]];
                        g = lutG[yy + ((d->cbToG[cb] + d->crToG[cr]) >> 16)];
                        b = lutB[yy + d->cbToB[cb]];
                        ((u16 *)out)[idx++] = b | (g << 5) | (r << 10);
                    }
                }
            } else {
                for (y = 0; y < d->tileH; y++) {
                    for (x = d->stripX; x < d->stripX + d->tileW; x++) {
                        s32 cidx;
                        u8 cb, cr;
                        yy = d->comps[0].image[x + y * pitch];
                        cidx = (x >> shX) + (y >> shY) * cpitch;
                        cb = d->comps[1].image[cidx];
                        cr = d->comps[2].image[cidx];
                        r = lutR[yy + d->crToR[cr]];
                        g = lutG[yy + ((d->cbToG[cb] + d->crToG[cr]) >> 16)];
                        b = lutB[yy + d->cbToB[cb]];
                        ((u16 *)out)[idx++] = b | (g << 5) | (r << 10);
                    }
                }
            }
        } else if (d->mode == 2 && (d->flags & 0x10)) {
            s32 tw = d->tileW;
            func_80007ff0(d->dither, 0, 0x1800);
            for (y = 0; y < d->tileH; y++) {
                s16 dy = 0;
                if (y != 0 && y != d->tileH - 1) {
                    dy = (y & 1) ? 1 : -1;
                }
                for (x = 0; x < d->tileW; x++) {
                    s32 dIdx;
                    u32 cb, cr;
                    u16 er, eg, eb;

                    if (d->flags & 0x80) {
                        u16 py = (y * d->height) / d->offY;
                        px = d->stripX + (x * d->width) / d->offX;
                        yy = d->comps[0].image[px + py * pitch];
                        cOff = (px >> shX) + (py >> shY) * cpitch;
                    } else {
                        px = x + d->stripX;
                        yy = d->comps[0].image[px + y * pitch];
                        cOff = (px >> shX) + (y >> shY) * cpitch;
                    }
                    dx = 0;
                    if (px != 0 && px < d->width - 1) {
                        dx = (x & 1) ? 1 : -1;
                    }
                    {
                        u32 cb0 = d->comps[1].image[cOff] * 10, cr0 = d->comps[2].image[cOff] * 10;
                        cOff += dx;
                        cb0 += d->comps[1].image[cOff] * 3;
                        cr0 += d->comps[2].image[cOff] * 3;
                        cOff += dy * cpitch;
                        cb = (cb0 + d->comps[1].image[cOff] * 3) >> 4;
                        cr = (cr0 + d->comps[2].image[cOff] * 3) >> 4;
                    }

                    r = lutR[yy + d->crToR[cr]];
                    g = lutG[yy + ((d->cbToG[cb] + d->crToG[cr]) >> 16)];
                    b = lutB[yy + d->cbToB[cb]];
                    dIdx = x + y * tw;
                    r = lutR[d->dither[dIdx].r + r];
                    g = lutG[d->dither[dIdx].g + g];
                    b = lutB[d->dither[dIdx].b + b];
                    ((u16 *)out)[idx++] = (b >> 3) | ((g >> 3) << 5) | ((r >> 3) << 10);
                    er = r & 7;
                    eg = g & 7;
                    eb = b & 7;
                    if (x != d->tileW - 1) {
                        dIdx = (x + 1) + y * tw;
                        d->dither[dIdx].r += (u8)(er >> 1);
                        d->dither[dIdx].g += (u8)(eg >> 1);
                        d->dither[dIdx].b += (u8)(eb >> 1);
                    }
                    if (x != 0 && y != d->tileH - 1) {
                        s32 dIdx2 = (x - 1) + (y + 1) * tw;
                        d->dither[dIdx2].r += (u8)((s32)(er * 3) >> 4);
                        d->dither[dIdx].g += (u8)((s32)(eg * 3) >> 4);
                        d->dither[dIdx].b += (u8)((s32)(eb * 3) >> 4);
                    }
                    if (y != d->tileH - 1) {
                        dIdx = x + (y + 1) * tw;
                        d->dither[dIdx].r += (u8)((s32)(er * 5) >> 4);
                        d->dither[dIdx].g += (u8)((s32)(eg * 5) >> 4);
                        d->dither[dIdx].b += (u8)((s32)(eb * 5) >> 4);
                    }
                }
            }
        } else {
            for (y = 0; y < d->tileH; y++) {
                s16 dy = 0;
                if (y != 0 && y != d->tileH - 1) {
                    dy = (y & 1) ? 1 : -1;
                }
                for (x = d->stripX; x < d->stripX + d->tileW; x++) {
                    u32 cb, cr;
                    yy = d->comps[0].image[x + y * pitch];
                    if ((d->flags & 0x18) == 8) {
                        s32 cidx = (x >> shX) + (y >> shY) * cpitch;
                        cb = d->comps[1].image[cidx];
                        cr = d->comps[2].image[cidx];
                    } else {
                        cOff = (x >> shX) + (y >> shY) * cpitch;
                        if (x != 0 && x != d->tileW - 1) {
                            dx = (x & 1) ? 1 : -1;
                        } else {
                            dx = 0;
                        }
                        {
                            u32 cb0 = d->comps[1].image[cOff] * 10, cr0 = d->comps[2].image[cOff] * 10;
                            cOff += dx;
                            cb0 += d->comps[1].image[cOff] * 3;
                            cr0 += d->comps[2].image[cOff] * 3;
                            cOff += dy * cpitch;
                            cb = (cb0 + d->comps[1].image[cOff] * 3) >> 4;
                            cr = (cr0 + d->comps[2].image[cOff] * 3) >> 4;
                        }
                    }
                    out[idx++] = lutR[yy + d->crToR[cr]];
                    out[idx++] = lutG[yy + ((d->cbToG[cb] + d->crToG[cr]) >> 16)];
                    out[idx++] = lutB[yy + d->cbToB[cb]];
                }
            }
        }
    }

    d->stripX += d->stripW;
    if (d->stripX == d->width) {
        d->stripX = 0;
        d->stripY += d->stripH;
    }
    return 1;
}

void ovl1_func_800a8a18(JpegDec_u19 *dec) {
    extern void *func_800020c0(s32, s32);
    extern void func_80007ff0(void *, s32, s32);

    u8 *tbl;
    u8 *p;
    s32 i;
    s32 sz = 0x580;

    tbl = func_800020c0(sz, dec->memFlags);
    func_80007ff0(tbl, 0, sz);
    p = tbl + 0x100;
    dec->rangeLim = p;
    for (i = 0; i < 0x100; i++) {
        dec->rangeLim[i] = i;
    }
    p += 0x80;
    for (i = 0x80; i < 0x200; i++) {
        p[i] = 0xFF;
    }
    c_memcpy(p + 0x380, dec->rangeLim, 0x80);
    dec->rangeLim5 = func_800020c0(sz, dec->memFlags);
    c_memcpy(dec->rangeLim5, tbl, sz);
    for (i = 0; i < sz; i++) {
        dec->rangeLim5[i] >>= 3;
    }
    dec->rangeLim5 += 0x100;
}

void ovl1_func_800a8b1c(Unk800a8b1c *arg0) {
    extern void *func_800020c0(s32, u16);

    u8 *ptr;
    u8 i;

    ptr = (u8 *)func_800020c0(0x800, arg0->f0E);
    for (i = 0; i < 16; i++) {
        arg0->f77C[i] = (s32)(ptr + (i << 7));
    }
}
