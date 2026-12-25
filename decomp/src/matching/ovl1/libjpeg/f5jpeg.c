/* Merged Pure-C TU: ovl1/libjpeg/f5jpeg (21 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

enum JpegMarker {
    JPEG_M_SOF0  = 0xC0,
    JPEG_M_SOF1  = 0xC1,
    JPEG_M_SOF2  = 0xC2,
    JPEG_M_SOF3  = 0xC3,
    JPEG_M_DHT   = 0xC4,
    JPEG_M_SOF5  = 0xC5,
    JPEG_M_SOF6  = 0xC6,
    JPEG_M_SOF7  = 0xC7,
    JPEG_M_JPG   = 0xC8,
    JPEG_M_SOF9  = 0xC9,
    JPEG_M_SOF10 = 0xCA,
    JPEG_M_SOF11 = 0xCB,
    JPEG_M_SOF13 = 0xCD,
    JPEG_M_SOF14 = 0xCE,
    JPEG_M_SOF15 = 0xCF,
    JPEG_M_SOI   = 0xD8,
    JPEG_M_SOS   = 0xDA,
    JPEG_M_DQT   = 0xDB,
    JPEG_M_COM   = 0xFE
};

typedef struct HuffTbl {
    F5_PTR_CELL(u8) bits;
    F5_PTR_CELL(s8) huffsize;
    F5_PTR_CELL(s32) huffcode;
    u16 numSyms;
    u16 pad0E;
    F5_PTR_CELL(u8) huffval;
    s32 maxcode[18];
    s32 valoffset[18];
    u32 lastk;
} HuffTbl;

typedef struct JpegComp {
    u8 id;
    u8 hSamp;
    u8 vSamp;
    u8 qTab;
    u8 dcTab;
    u8 acTab;
    s16 lastDc;
    union {
        s32 width;
        struct {
#ifdef PC_PORT
            /* N64 is big-endian so the low 16 bits of s32 width sit at +2;
             * on little-endian PC_PORT swap u16w fields so stride accesses low 16 bits. */
            u16 stride;
            u16 hi;
#else
            u16 hi;
            u16 stride;
#endif
        } u16w;
    } w;
    s32 height;
    F5_PTR_CELL(u8) buf;
    s32 mcuWidth;
    s32 mcuHeight;
    s32 mcuBlocks;
    s32 mcuSampleW;
    s32 downSampleH;
    s32 downSampleW;
} JpegComp;

typedef struct JpegDither {
    u8 r;
    u8 g;
    u8 b;
} JpegDither;

typedef struct JpegDec {
    u16 tileW;
    u16 tileH;
    u16 flags;
    u16 pad06;
    s32 mode;
    union {
        s32 allocFlags;
        struct {
#ifdef PC_PORT
            /* N64 is big-endian so the low 16 bits of s32 allocFlags sit at +2;
             * on little-endian PC_PORT swap u16f fields so memFlags accesses low 16 bits. */
            u16 memFlags;
            u16 hi;
#else
            u16 hi;
            u16 memFlags;
#endif
        } u16f;
    } mem;
    s16 bias[3];
    u16 pad16;
    f32 ycc[4];
    u16 fullW;
    u16 fullH;
    u8 pad2C[4];
    F5_PTR_CELL(u8) buf;
    F5_PTR_CELL(u8) ptr;
    F5_PTR_CELL(u8) scanPtr;
    u16 imgW;
    u16 imgH;
    u16 stripW;
    u16 stripH;
    u16 bitbuf;
    u16 bitcnt;
    u8 htMask;
    u8 qtMask;
    u8 maxH;
    u8 maxV;
    u8 numComps;
    u8 eoi;
    u16 pad4E;
    F5_PTR_CELL(u8) rangeLimit;
    F5_PTR_CELL(u8) rangeLimit5;
    HuffTbl huff[4];
    f32 quantTbl[4][64];
    JpegComp comps[3];
    F5_PTR_CELL(s16) rowPtrs[16];
    u8 mcuMembership[16];
    u16 mcuCols;
    u16 blocksInMcu;
    u16 mcuRows;
    u16 mcuRowIdx;
    u16 mcuH;
    u16 pad7D6;
    F5_PTR_CELL(s32) crToR;
    F5_PTR_CELL(s32) cbToB;
    F5_PTR_CELL(s32) crToG;
    F5_PTR_CELL(s32) cbToG;
    u16 stripX;
    u16 stripY;
    u16 rowOffset;
    u16 rowsReady;
    JpegDither dither[0x800];
} JpegDec;

extern s32 g_data_drive;
extern const u8 g_jpeg_zigzag_order[];
extern const f64 g_jpeg_aan_idct_scales[];

extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern s32 drive_entry_stored_size(s32, const char *);
extern u8 drive_ring_post_read(s32, u16 *, s32, s32, s32, u8 *);
extern void heap_free(void *);
extern void c_memcpy(void *, void *, s32);
extern void *heap_alloc(u32, u16);
extern void mem_fill_byte_fast(void *, s32, s32);
s32 jpeg_reset_params(JpegDec *arg0, void *arg1);
s32 get_app0(JpegDec *dec);
u8 get_sof(JpegDec *ctx);
s32 get_dqt(JpegDec *dec);
s32 get_dht(JpegDec *dec);
u8 get_sos(JpegDec *ctx);
void jpeg_idct_float(JpegDec *dec, u8 compIdx, s16 *inptr, s32 outX, s32 outY);
s32 initial_setup(JpegDec *dec);
void decode_mcu_block(JpegDec *dec, u8 ci, s16 *block);
s32 jpeg_make_d_derived_tbl_size(JpegDec *dec, u8 idx, u8 *bits);
s32 jpeg_make_d_derived_tbl_code(JpegDec *dec, u8 idx);
s32 jpeg_make_d_derived_tbl_bounds(JpegDec *arg0, u8 arg1);
s32 jpeg_get_bits(JpegDec *dec, u8 nbits);
s32 jpeg_huff_decode(JpegDec *dec, u8 idx);
void build_ycc_rgb_table(JpegDec *dec);
void prepare_range_limit_table(JpegDec *dec);
void jpeg_alloc_row_pool(JpegDec *arg0);

JpegDec *jpeg_open(const char *arg0, void *arg1, u8 *errOut, s32 arg3) {
    JpegDec *dec;
    s32 size;
    s32 fh;
    u8 err;
    u8 done;

    dec = (JpegDec *)heap_alloc(0x1FF0, 0);
    if (dec == NULL) {
        goto err_mem;
    }
    mem_fill_byte_fast(dec, 0, 0x1FF0);
    err = jpeg_reset_params(dec, arg1);
    if (err != 0) {
        goto err_ret;
    }
    size = drive_entry_stored_size(g_data_drive, arg0);
    if (size == 0) {
        goto err_open;
    }
    if (size == -1) {
        goto err_open;
    }
    F5_PTR_SET(dec->buf, u8, (u8 *)heap_alloc(size, dec->mem.u16f.memFlags));
    if (F5_PTR_GET(dec->buf, u8) == NULL) {
        goto err_mem;
    }
    fh = drive_ring_post_open(arg3, 0, g_data_drive, arg0, 0);
    if (drive_ring_post_read(arg3, NULL, fh, 0, size, F5_PTR_GET(dec->buf, u8))) {
        goto err_read;
    }
    gsys_UnloadResource(arg3, fh);
    jpeg_alloc_row_pool(dec);
    done = 0;
    F5_PTR_SET(dec->ptr, u8, F5_PTR_GET(dec->buf, u8));
    do {
        if (*F5_PTR_POSTINC(dec->ptr, u8) != 0xFF) {
            goto err_fmt;
        }
        while (*F5_PTR_GET(dec->ptr, u8) == 0xFF) {
            F5_PTR_POSTINC(dec->ptr, u8);
        }
        err = *F5_PTR_POSTINC(dec->ptr, u8);
        switch (err) {
        case JPEG_M_SOI:
            err = get_app0(dec);
            goto check_err;
        case JPEG_M_SOF1:
        case JPEG_M_SOF2:
        case JPEG_M_SOF3:
        case JPEG_M_SOF5:
        case JPEG_M_SOF6:
        case JPEG_M_SOF7:
        case JPEG_M_JPG:
        case JPEG_M_SOF9:
        case JPEG_M_SOF10:
        case JPEG_M_SOF11:
        case JPEG_M_SOF13:
        case JPEG_M_SOF14:
        case JPEG_M_SOF15:
            *errOut = 5;
            return NULL;
        case JPEG_M_SOF0:
            err = get_sof(dec);
            goto check_err;
        case JPEG_M_DQT:
            err = get_dqt(dec);
            goto check_err;
        case JPEG_M_DHT:
            err = get_dht(dec);
        check_err:
            if (err != 0) {
                goto err_ret;
            }
            break;
        case JPEG_M_SOS:
            err = get_sos(dec);
            done = 1;
            if (err != 0) {
                goto err_ret;
            }
            F5_PTR_SET(dec->scanPtr, u8, F5_PTR_GET(dec->ptr, u8));
            break;
        case JPEG_M_COM: {
            u32 hi = F5_PTR_GET(dec->ptr, u8)[0]; u32 lo = F5_PTR_GET(dec->ptr, u8)[1]; u32 len = (lo | (hi << 8)) - 2;
            u32 i;
            F5_PTR_ADD(dec->ptr, u8, 2);
            for (i = 0; i < len; i++) {
                F5_PTR_POSTINC(dec->ptr, u8);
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

s32 jpeg_reset_params(JpegDec *arg0, void *arg1) {
    c_memcpy(arg0, arg1, 0x30);
    if ((arg0->flags & 1) && ((arg0->bias[0] < -0x100) || (arg0->bias[0] > 0x100))) {
        return 0x12;
    }
    if ((arg0->flags & 2) && ((arg0->bias[1] < -0x100) || (arg0->bias[1] > 0x100))) {
        return 0x12;
    }
    if ((arg0->flags & 4) && ((arg0->bias[2] < -0x100) || (arg0->bias[2] > 0x100))) {
        return 0x12;
    }
    if ((arg0->mem.allocFlags != 0) && (arg0->mem.allocFlags != 4)) {
        return 0x12;
    }
    if ((arg0->flags & 0x100) && ((arg0->tileW * arg0->tileH) > 0x800)) {
        return 0x12;
    }
    if (F5_PTR_GET(arg0->rangeLimit, u8) != NULL) {
        F5_PTR_ADD(arg0->rangeLimit, u8, -0x100);
        heap_free(F5_PTR_GET(arg0->rangeLimit, u8));
    }
    if (F5_PTR_GET(arg0->rangeLimit5, u8) != NULL) {
        F5_PTR_ADD(arg0->rangeLimit5, u8, -0x100);
        heap_free(F5_PTR_GET(arg0->rangeLimit5, u8));
    }
    prepare_range_limit_table(arg0);
    if (F5_PTR_GET(arg0->crToR, s32) != NULL) {
        heap_free(F5_PTR_GET(arg0->crToR, s32));
    }
    if (F5_PTR_GET(arg0->cbToB, s32) != NULL) {
        heap_free(F5_PTR_GET(arg0->cbToB, s32));
    }
    if (F5_PTR_GET(arg0->crToG, s32) != NULL) {
        heap_free(F5_PTR_GET(arg0->crToG, s32));
    }
    if (F5_PTR_GET(arg0->cbToG, s32) != NULL) {
        heap_free(F5_PTR_GET(arg0->cbToG, s32));
    }
    build_ycc_rgb_table(arg0);
    if ((arg0->mode < 2) || (arg0->mode > 5)) {
        return 0x16;
    }
    arg0->bitcnt = 0;
    arg0->rowOffset = 0;
    arg0->rowsReady = 0;
    arg0->mcuRowIdx = 0;
    arg0->stripX = 0;
    arg0->stripY = 0;
    arg0->eoi = 0;
    F5_PTR_SET(arg0->ptr, u8, F5_PTR_GET(arg0->scanPtr, u8));
    return 0;
}

void jpeg_destroy_context(JpegDec *arg0) {
    u8 i;

    if (arg0 != NULL) {
        for (i = 0; i < 4; i++) {
            if ((arg0->htMask >> i) & 1) {
                heap_free(F5_PTR_GET(arg0->huff[i].huffsize, s8));
                heap_free(F5_PTR_GET(arg0->huff[i].huffcode, s32));
            }
        }
        for (i = 0; i < 3; i++) {
            if (F5_PTR_GET(arg0->comps[i].buf, u8) != NULL) {
                heap_free(F5_PTR_GET(arg0->comps[i].buf, u8));
            }
        }
        if (F5_PTR_GET(arg0->rowPtrs[0], s16) != NULL) {
            heap_free(F5_PTR_GET(arg0->rowPtrs[0], s16));
        }
        if (F5_PTR_GET(arg0->rangeLimit, u8) != NULL) {
            F5_PTR_ADD(arg0->rangeLimit, u8, -0x100);
            heap_free(F5_PTR_GET(arg0->rangeLimit, u8));
        }
        if (F5_PTR_GET(arg0->rangeLimit5, u8) != NULL) {
            F5_PTR_ADD(arg0->rangeLimit5, u8, -0x100);
            heap_free(F5_PTR_GET(arg0->rangeLimit5, u8));
        }
        if (F5_PTR_GET(arg0->crToR, s32) != NULL) {
            heap_free(F5_PTR_GET(arg0->crToR, s32));
        }
        if (F5_PTR_GET(arg0->cbToB, s32) != NULL) {
            heap_free(F5_PTR_GET(arg0->cbToB, s32));
        }
        if (F5_PTR_GET(arg0->crToG, s32) != NULL) {
            heap_free(F5_PTR_GET(arg0->crToG, s32));
        }
        if (F5_PTR_GET(arg0->cbToG, s32) != NULL) {
            heap_free(F5_PTR_GET(arg0->cbToG, s32));
        }
        if (F5_PTR_GET(arg0->buf, u8) != NULL) {
            heap_free(F5_PTR_GET(arg0->buf, u8));
        }
    }
    heap_free(arg0);
}

static __inline__ u16 read_u16_be(JpegDec *dec) {
    u16 v = (F5_PTR_GET(dec->ptr, u8)[0] << 8) | F5_PTR_GET(dec->ptr, u8)[1];
    F5_PTR_ADD(dec->ptr, u8, 2);
    return v;
}

s32 get_app0(JpegDec *dec) {
    u8 hdr[2] = { 0xFF, 0xE0 };
    u8 jfif[5] = "JFIF";
    u32 i;
    u16 len;
    u16 ver;
    u8 tw;
    u8 th;

    for (i = 0; i < 2; i++) {
        if (*F5_PTR_POSTINC(dec->ptr, u8) != hdr[i]) {
            return 3;
        }
    }
    len = read_u16_be(dec);
    for (i = 0; i < 5; i++) {
        if (*F5_PTR_POSTINC(dec->ptr, u8) != jfif[i]) {
            return 3;
        }
    }
    ver = read_u16_be(dec);
    if (ver != 0x101) {
        return 4;
    }
    for (i = 0; i < 5; i++) {
        F5_PTR_POSTINC(dec->ptr, u8);
    }
    tw = *F5_PTR_POSTINC(dec->ptr, u8);
    th = *F5_PTR_POSTINC(dec->ptr, u8);
    if (tw != 0 || th != 0) {
        return 7;
    }
    if ((u32)(F5_PTR_GET(dec->ptr, u8) - F5_PTR_GET(dec->buf, u8)) != (u32)(len + 4)) {
        return 8;
    }
    return 0;
}

u8 get_sof(JpegDec *ctx) {
    u8 i;
    u8 prec;
    s32 h1;
    s32 v8;
    s32 mcuRows;
    JpegComp *comp;

    F5_PTR_ADD(ctx->ptr, u8, 2);
    prec = *F5_PTR_POSTINC(ctx->ptr, u8);
    if (prec != 8) {
        return 0xA;
    }

    ctx->imgH = ((u16)F5_PTR_GET(ctx->ptr, u8)[0] << 8) | F5_PTR_GET(ctx->ptr, u8)[1];
    F5_PTR_ADD(ctx->ptr, u8, 2);
    ctx->imgW = ((u16)F5_PTR_GET(ctx->ptr, u8)[0] << 8) | F5_PTR_GET(ctx->ptr, u8)[1];
    F5_PTR_ADD(ctx->ptr, u8, 2);

    if (!(ctx->flags & 0x40)) {
        if ((ctx->imgW % ctx->tileW) != 0 || (ctx->imgH % ctx->tileH) != 0) {
            return 0x15;
        }
    }

    ctx->numComps = *F5_PTR_POSTINC(ctx->ptr, u8);
    if (ctx->numComps != 3 && ctx->numComps != 1) {
        return 0xC;
    }

    for (i = 0; i < ctx->numComps; i++) {
        ctx->comps[i].id = *F5_PTR_POSTINC(ctx->ptr, u8);
        if (ctx->comps[i].id != i + 1) {
            return 0x13;
        }
        prec = *F5_PTR_POSTINC(ctx->ptr, u8);
        ctx->comps[i].hSamp = prec >> 4;
        ctx->comps[i].vSamp = prec & 0xF;
        ctx->comps[i].qTab = *F5_PTR_POSTINC(ctx->ptr, u8);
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
        comp->w.width = (ctx->imgW * comp->hSamp + (ctx->maxH - 1)) / ctx->maxH;
        comp->height = (ctx->imgH * comp->vSamp + (ctx->maxV - 1)) / ctx->maxV;
    }

    return 0;
}

s32 get_dqt(JpegDec *dec) {
    f32 tmp[64];
    u16 rem;
    u16 id;
    u16 i;
    u16 row;
    u16 col;

    {
        rem = ((F5_PTR_GET(dec->ptr, u8)[0] << 8) | F5_PTR_GET(dec->ptr, u8)[1]) - 2;
        F5_PTR_ADD(dec->ptr, u8, 2);
    }
    do {
        id = *F5_PTR_POSTINC(dec->ptr, u8);
        if (id >= 4) {
            return 9;
        }
        for (i = 0; i < 64; i++) {
            tmp[g_jpeg_zigzag_order[i]] = (f32)*F5_PTR_POSTINC(dec->ptr, u8);
        }
        dec->qtMask |= (1 << id);
        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                dec->quantTbl[id][i] = (f32)((f64)tmp[i] * g_jpeg_aan_idct_scales[row] * g_jpeg_aan_idct_scales[col]);
                i++;
            }
        }
        rem -= 0x41;
    } while (rem != 0);
    return 0;
}

s32 get_dht(JpegDec *dec) {
    u16 rem;
    u8 tc;
    u8 th;
    u8 idx;
    u8 i;
    u16 sum;
    u8 *bits;
    u8 err;

    rem = ((F5_PTR_GET(dec->ptr, u8)[0] << 8) | F5_PTR_GET(dec->ptr, u8)[1]) - 2;
    F5_PTR_ADD(dec->ptr, u8, 2);
    do {
        i = *F5_PTR_POSTINC(dec->ptr, u8);
        th = i & 0xF;
        tc = i >> 4;
        bits = F5_PTR_GET(dec->ptr, u8);
        if (tc >= 2 || th >= 2) {
            return 0xD;
        }
        do { idx = tc + (th << 1); } while (0);
        sum = 0;
        for (i = 0; i < 16; i++) {
            sum += *F5_PTR_POSTINC(dec->ptr, u8);
        }
        F5_PTR_SET(dec->huff[idx].bits, u8, bits);
        F5_PTR_SET(dec->huff[idx].huffval, u8, F5_PTR_GET(dec->ptr, u8));
        dec->huff[idx].numSyms = sum;
        for (i = 0; i < sum; i++) {
            F5_PTR_POSTINC(dec->ptr, u8);
        }
        err = jpeg_make_d_derived_tbl_size(dec, idx, bits);
        if (err != 0) {
            return err;
        }
        err = jpeg_make_d_derived_tbl_code(dec, idx);
        if (err != 0) {
            return err;
        }
        jpeg_make_d_derived_tbl_bounds(dec, idx);
        rem -= 0x11;
        rem -= sum;
        dec->htMask |= (1 << idx);
    } while (rem != 0);
    return 0;
}

u8 get_sos(JpegDec *ctx) {
    u8 ns;
    u8 i;
    u8 ss, se, ahAl;
    u8 err;

    F5_PTR_ADD(ctx->ptr, u8, 2);
    ns = *F5_PTR_POSTINC(ctx->ptr, u8);
    if (ns != ctx->numComps) {
        return 0xC;
    }

    for (i = 0; i < ns; i++) {
        u8 cs = *F5_PTR_POSTINC(ctx->ptr, u8);
        u8 tdTa;
        if (cs != i + 1) {
            return 0xE;
        }
        tdTa = *F5_PTR_POSTINC(ctx->ptr, u8);
        ctx->comps[i].dcTab = tdTa >> 4;
        ctx->comps[i].acTab = tdTa & 0xF;
        if (!((ctx->htMask >> (tdTa >> 4)) & 1)) {
            return 0xF;
        }
        if (!((ctx->htMask >> ((tdTa & 0xF) + 1)) & 1)) {
            return 0xF;
        }
        ctx->stripW = ctx->tileW;
        ctx->stripH = ctx->tileH;
        if (ctx->flags & 0x80) {
            ctx->stripW = (ctx->imgW * ctx->tileW) / ctx->fullW;
            ctx->stripH = (ctx->imgH * ctx->tileH) / ctx->fullH;
        }
        {
            u16 rows = (ctx->stripH + (ctx->mcuH - 1)) / ctx->mcuH;
            rows += (ctx->stripH % ctx->mcuH) != 0;
            rows *= ctx->mcuH;
            rows >>= (ctx->maxV - ctx->comps[i].vSamp);
            F5_PTR_SET(ctx->comps[i].buf, u8, heap_alloc(ctx->comps[i].w.u16w.stride * rows, ctx->mem.u16f.memFlags));
        }
    }

    ss = *F5_PTR_POSTINC(ctx->ptr, u8);
    se = *F5_PTR_POSTINC(ctx->ptr, u8);
    ahAl = *F5_PTR_POSTINC(ctx->ptr, u8);
    if (ss != 0 || se != 0x3F || ahAl != 0) {
        return 0xE;
    }
    err = initial_setup(ctx);
    if (err != 0) {
        return err;
    }
    return 0;
}

s32 decompress_onepass(JpegDec *arg0) {
    u8 i;
    u8 j;
    u8 comp;
    u8 y;
    u8 x;
    u8 blk;
    s32 sy;
    s32 sx;

    for (i = 0; i < arg0->mcuCols; i++) {
        for (j = 0; j < arg0->blocksInMcu; j++) {
            decode_mcu_block(arg0, arg0->mcuMembership[j], F5_PTR_GET(arg0->rowPtrs[j], s16));
        }
        blk = 0;
        for (comp = 0; comp < arg0->numComps; comp++) {
            JpegComp *c = &arg0->comps[comp];
            sy = arg0->rowOffset >> (arg0->maxV - c->vSamp);
            for (y = 0; y < c->mcuHeight; y++) {
                sx = i * c->mcuSampleW;
                for (x = 0; x < c->mcuWidth; x++) {
                    jpeg_idct_float(arg0, comp, F5_PTR_GET(arg0->rowPtrs[blk + x], s16), sx, sy);
                    sx += 8;
                }
                blk += (u8)c->mcuWidth;
                sy += 8;
            }
        }
    }
    arg0->mcuRowIdx += 1;
    arg0->rowOffset += arg0->mcuH;
    return arg0->mcuRowIdx >= arg0->mcuRows;
}

void jpeg_idct_float(JpegDec *dec, u8 compIdx, s16 *inptr, s32 outX, s32 outY) {
    f32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    f32 tmp10, tmp11, tmp12, tmp13;
    f32 z5, z10, z11, z12, z13;
    f32 *quantptr;
    f32 *wsptr;
    u8 *outptr;
    u8 *rangeLimit;
    u32 ctr;
    f32 workspace[64];

    quantptr = dec->quantTbl[dec->comps[compIdx].qTab];
    rangeLimit = F5_PTR_GET(dec->rangeLimit, u8) + 128;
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
        outptr = &F5_PTR_GET(dec->comps[compIdx].buf, u8)[outX + (outY + ctr) * (u32)dec->comps[compIdx].w.width];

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

s32 initial_setup(JpegDec *dec) {
    u32 ci;
    s32 i;

    { s32 a = dec->imgW - 1; s32 b = dec->maxH * 8; dec->mcuCols = (a + b) / b; }
    { s32 a = dec->imgH - 1; s32 b = dec->maxV * 8; dec->mcuRows = (a + b) / b; }
    dec->blocksInMcu = 0;

    for (ci = 0; ci < dec->numComps; ci++) {
        JpegComp *c = &dec->comps[ci];
        { s32 a = dec->imgW * c->hSamp - 1; s32 b = dec->maxH * 8; c->downSampleW = (a + b) / b; }
        { s32 a = dec->imgH * c->vSamp - 1; s32 b = dec->maxV * 8; c->downSampleH = (a + b) / b; }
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

void decode_mcu_block(JpegDec *dec, u8 ci, s16 *block) {
    s16 diff;
    s32 s;
    s32 r;
    s32 k;
    u8 dcTbl;
    u8 acTbl;

    mem_fill_byte_fast(block, 0, 0x80);
    diff = 0;
    dcTbl = dec->comps[ci].dcTab * 2;
    acTbl = dec->comps[ci].acTab * 2 + 1;

    s = jpeg_huff_decode(dec, dcTbl);
    if (s != 0) {
        s32 v;
        r = jpeg_get_bits(dec, s);
        if ((s16)r < (1 << (s - 1))) {
            s32 t = r + 1;
            v = t + (-1 << s);
        } else {
            v = r;
        }
        diff = v;
    }
    dec->comps[ci].lastDc += diff;
    block[0] = dec->comps[ci].lastDc;

    for (k = 1; k < 64; k++) {
        s32 val;
        s = jpeg_huff_decode(dec, acTbl);
        val = s >> 4;
        s &= 0xF;
        if (s != 0) {
            k += val;
            val = jpeg_get_bits(dec, s);
            if (val < (1 << (s - 1))) {
                if ((((u32)s << 1) & 1U)) { dec->comps[0].id = 0; }
                val += 1;
                val += (-1 << s);
            }
            block[g_jpeg_zigzag_order[k]] = val;
        } else {
            if (val != 0xF) {
                break;
            }
            k += 0xF;
        }
    }
}

s32 jpeg_make_d_derived_tbl_size(JpegDec *dec, u8 idx, u8 *bits) {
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
    F5_PTR_SET(dec->huff[idx].huffsize, s8, heap_alloc(p + 1, dec->mem.u16f.memFlags));
    if (F5_PTR_GET(dec->huff[idx].huffsize, s8) == NULL) {
        return 6;
    }
    p = 0;
    for (i = 1; i <= 16; i++) {
        j = bits[i - 1];
        while (j--) {
            F5_PTR_GET(dec->huff[idx].huffsize, s8)[p++] = i;
        }
    }
    F5_PTR_GET(dec->huff[idx].huffsize, s8)[p] = 0;
    dec->huff[idx].lastk = p;
    return 0;
}

s32 jpeg_make_d_derived_tbl_code(JpegDec *dec, u8 idx) {
    s32 p;
    s32 code;
    s32 si;

    p = 0;
    si = F5_PTR_GET(dec->huff[idx].huffsize, s8)[0];
    code = 0;
    while (F5_PTR_GET(dec->huff[idx].huffsize, s8)[p] != 0) {
        while (F5_PTR_GET(dec->huff[idx].huffsize, s8)[p] == si) {
            p++;
            code++;
        }
        if (code >= (1 << si)) {
            return 0x10;
        }
        code <<= 1;
        si++;
    }

    F5_PTR_SET(dec->huff[idx].huffcode, s32, heap_alloc(p * 4, dec->mem.u16f.memFlags));
    if (F5_PTR_GET(dec->huff[idx].huffcode, s32) == NULL) {
        return 6;
    }

    p = 0;
    si = F5_PTR_GET(dec->huff[idx].huffsize, s8)[0];
    code = 0;
    while (F5_PTR_GET(dec->huff[idx].huffsize, s8)[p] != 0) {
        while (F5_PTR_GET(dec->huff[idx].huffsize, s8)[p] == si) {
            F5_PTR_GET(dec->huff[idx].huffcode, s32)[p] = code;
            p++;
            code++;
        }
        code <<= 1;
        si++;
    }
    return 0;
}

s32 jpeg_make_d_derived_tbl_bounds(JpegDec *arg0, u8 arg1) {
    HuffTbl *t = &arg0->huff[arg1];
    s32 p = 0;
    s32 l;
    u32 i;

    for (l = 1; l <= 16; l++) {
        if (F5_PTR_GET(t->bits, u8)[l - 1] != 0) {
            t->valoffset[l] = p - F5_PTR_GET(t->huffcode, s32)[p];
            p += F5_PTR_GET(t->bits, u8)[l - 1];
            t->maxcode[l] = F5_PTR_GET(t->huffcode, s32)[p - 1];
        } else {
            t->maxcode[l] = -1;
            t->valoffset[l] = -1;
        }
    }
    t->maxcode[17] = 0xFFFFF;
    if (!(arg1 & 1)) {
        for (i = 0; i <= t->lastk; i++) {
            if (F5_PTR_GET(t->huffval, u8)[i] >= 16) {
                return 16;
            }
        }
    }
    return 0;
}

s32 jpeg_get_bits(JpegDec *dec, u8 nbits) {
    u8 i;
    s32 res = 0;

    for (i = 0; i < nbits; i++) {
        res <<= 1;
        if (dec->bitcnt == 0) {
            u8 b;
            dec->bitcnt = 8;
            if (!dec->eoi) {
                b = *F5_PTR_POSTINC(dec->ptr, u8);
            } else {
                b = 0;
            }
            dec->bitbuf = b;
            if (b == 0xFF) {
                u8 b2 = *F5_PTR_POSTINC(dec->ptr, u8);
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

s32 jpeg_huff_decode(JpegDec *dec, u8 idx) {
    s32 l = 1;
    s32 code;
    HuffTbl *h = &dec->huff[idx];

    if (dec->bitcnt == 0) {
        u8 b;
        dec->bitcnt = 8;
        if (!dec->eoi) {
            b = *F5_PTR_POSTINC(dec->ptr, u8);
        } else {
            b = 0;
        }
        dec->bitbuf = b;
        if (b == 0xFF) {
            u8 b2 = *F5_PTR_POSTINC(dec->ptr, u8);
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
                b = *F5_PTR_POSTINC(dec->ptr, u8);
            } else {
                b = 0;
            }
            dec->bitbuf = b;
            if (b == 0xFF) {
                u8 b2 = *F5_PTR_POSTINC(dec->ptr, u8);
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
    return F5_PTR_GET(h->huffval, u8)[code + h->valoffset[l]];
}

void build_ycc_rgb_table(JpegDec *dec) {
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
    F5_PTR_SET(dec->crToR, s32, heap_alloc(0x400, dec->mem.u16f.memFlags));
    F5_PTR_SET(dec->cbToB, s32, heap_alloc(0x400, dec->mem.u16f.memFlags));
    F5_PTR_SET(dec->crToG, s32, heap_alloc(0x400, dec->mem.u16f.memFlags));
    F5_PTR_SET(dec->cbToG, s32, heap_alloc(0x400, dec->mem.u16f.memFlags));
    for (i = 0, x = -128; i < 256; i++, x++) {
        F5_PTR_GET(dec->crToR, s32)[i] = ((s32)(c[0] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        F5_PTR_GET(dec->cbToB, s32)[i] = ((s32)(c[1] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        F5_PTR_GET(dec->crToG, s32)[i] = -(s32)(c[2] * 65536.0f + 0.5f) * x;
        F5_PTR_GET(dec->cbToG, s32)[i] = -(s32)(c[3] * 65536.0f + 0.5f) * x + 0x8000;
    }
}

s32 jpeg_decode_tile(JpegDec *d, u8 *out) {
    u8 *lutR;
    u8 *lutG;
    u8 *lutB;
    s32 idx;
    s32 pitch;
    u16 y;
    u16 x;
    u16 yy;
    u16 px;

    if (d->stripX == d->imgW && d->stripY == d->imgH) {
        return 0;
    }

    if (d->rowsReady < d->stripY + d->stripH) {
        s16 keep = d->rowsReady - d->stripY;
        if (keep > 0) {
            s16 i;
            for (i = 0; i < d->numComps; i++) {
                c_memcpy(F5_PTR_GET(d->comps[i].buf, u8), F5_PTR_GET(d->comps[i].buf, u8) + d->comps[i].w.width * d->stripH, keep * d->comps[i].w.width);
            }
            d->rowOffset = keep;
        } else {
            d->rowOffset = 0;
        }
        while (d->rowsReady < d->stripY + d->stripH) {
            decompress_onepass(d);
            d->rowsReady += d->mcuH;
        }
    }

    lutR = F5_PTR_GET(d->rangeLimit, u8);
    if (d->flags & 1) {
        lutR += d->bias[0];
    }
    lutG = F5_PTR_GET(d->rangeLimit, u8);
    if (d->flags & 2) {
        lutG += d->bias[1];
    }
    lutB = F5_PTR_GET(d->rangeLimit, u8);
    if (d->flags & 4) {
        lutB += d->bias[2];
    }

    pitch = d->comps[0].w.width;
    idx = 0;
    if (d->mode == 4 || d->mode == 5) {
        if (d->mode == 4) {
            for (y = 0; y < d->tileH; y++) {
                for (x = d->stripX; x < d->stripX + d->tileW; x++) {
                    yy = F5_PTR_GET(d->comps[0].buf, u8)[x + y * pitch];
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
                    out[idx++] = F5_PTR_GET(d->comps[0].buf, u8)[x + y * pitch];
                }
            }
        }
    } else {
        s32 cpitch = d->comps[1].w.width;
        u8 shX = d->maxH - d->comps[1].hSamp;
        u8 shY = d->maxV - d->comps[1].vSamp;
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
                        py = (y * d->imgH) / d->fullH;
                        px = d->stripX + (x * d->imgW) / d->fullW;
                        yy = F5_PTR_GET(d->comps[0].buf, u8)[px + py * pitch];
                        cidx = (px >> shX) + (py >> shY) * cpitch;
                        cr = F5_PTR_GET(d->comps[2].buf, u8)[cidx];
                        cb = F5_PTR_GET(d->comps[1].buf, u8)[cidx];
                        r = lutR[yy + F5_PTR_GET(d->crToR, s32)[cr]];
                        g = lutG[yy + ((F5_PTR_GET(d->cbToG, s32)[cb] + F5_PTR_GET(d->crToG, s32)[cr]) >> 16)];
                        b = lutB[yy + F5_PTR_GET(d->cbToB, s32)[cb]];
                        /* N64 writes BE u16; coldtbl_tex reads b0=src[0], b1=src[1]
                         * expecting big-endian byte order, so byte-swap on PC_PORT. */
                        ((u16 *)out)[idx++] = F5_BE16(b | (g << 5) | (r << 10));
                    }
                }
            } else {
                for (y = 0; y < d->tileH; y++) {
                    for (x = d->stripX; x < d->stripX + d->tileW; x++) {
                        s32 cidx;
                        u8 cb, cr;
                        yy = F5_PTR_GET(d->comps[0].buf, u8)[x + y * pitch];
                        cidx = (x >> shX) + (y >> shY) * cpitch;
                        cb = F5_PTR_GET(d->comps[1].buf, u8)[cidx];
                        cr = F5_PTR_GET(d->comps[2].buf, u8)[cidx];
                        r = lutR[yy + F5_PTR_GET(d->crToR, s32)[cr]];
                        g = lutG[yy + ((F5_PTR_GET(d->cbToG, s32)[cb] + F5_PTR_GET(d->crToG, s32)[cr]) >> 16)];
                        b = lutB[yy + F5_PTR_GET(d->cbToB, s32)[cb]];
                        /* N64 writes BE u16; coldtbl_tex reads b0=src[0], b1=src[1]
                         * expecting big-endian byte order, so byte-swap on PC_PORT. */
                        ((u16 *)out)[idx++] = F5_BE16(b | (g << 5) | (r << 10));
                    }
                }
            }
        } else if (d->mode == 2 && (d->flags & 0x10)) {
            s32 tw = d->tileW;
            mem_fill_byte_fast(d->dither, 0, 0x1800);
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
                        u16 py = (y * d->imgH) / d->fullH;
                        px = d->stripX + (x * d->imgW) / d->fullW;
                        yy = F5_PTR_GET(d->comps[0].buf, u8)[px + py * pitch];
                        cOff = (px >> shX) + (py >> shY) * cpitch;
                    } else {
                        px = x + d->stripX;
                        yy = F5_PTR_GET(d->comps[0].buf, u8)[px + y * pitch];
                        cOff = (px >> shX) + (y >> shY) * cpitch;
                    }
                    dx = 0;
                    if (px != 0 && px < d->imgW - 1) {
                        dx = (x & 1) ? 1 : -1;
                    }
                    {
                        u32 cb0 = F5_PTR_GET(d->comps[1].buf, u8)[cOff] * 10, cr0 = F5_PTR_GET(d->comps[2].buf, u8)[cOff] * 10;
                        cOff += dx;
                        cb0 += F5_PTR_GET(d->comps[1].buf, u8)[cOff] * 3;
                        cr0 += F5_PTR_GET(d->comps[2].buf, u8)[cOff] * 3;
                        cOff += dy * cpitch;
                        cb = (cb0 + F5_PTR_GET(d->comps[1].buf, u8)[cOff] * 3) >> 4;
                        cr = (cr0 + F5_PTR_GET(d->comps[2].buf, u8)[cOff] * 3) >> 4;
                    }

                    r = lutR[yy + F5_PTR_GET(d->crToR, s32)[cr]];
                    g = lutG[yy + ((F5_PTR_GET(d->cbToG, s32)[cb] + F5_PTR_GET(d->crToG, s32)[cr]) >> 16)];
                    b = lutB[yy + F5_PTR_GET(d->cbToB, s32)[cb]];
                    dIdx = x + y * tw;
                    r = lutR[d->dither[dIdx].r + r];
                    g = lutG[d->dither[dIdx].g + g];
                    b = lutB[d->dither[dIdx].b + b];
                    ((u16 *)out)[idx++] = F5_BE16((b >> 3) | ((g >> 3) << 5) | ((r >> 3) << 10));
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
                    yy = F5_PTR_GET(d->comps[0].buf, u8)[x + y * pitch];
                    if ((d->flags & 0x18) == 8) {
                        s32 cidx = (x >> shX) + (y >> shY) * cpitch;
                        cb = F5_PTR_GET(d->comps[1].buf, u8)[cidx];
                        cr = F5_PTR_GET(d->comps[2].buf, u8)[cidx];
                    } else {
                        cOff = (x >> shX) + (y >> shY) * cpitch;
                        if (x != 0 && x != d->tileW - 1) {
                            dx = (x & 1) ? 1 : -1;
                        } else {
                            dx = 0;
                        }
                        {
                            u32 cb0 = F5_PTR_GET(d->comps[1].buf, u8)[cOff] * 10, cr0 = F5_PTR_GET(d->comps[2].buf, u8)[cOff] * 10;
                            cOff += dx;
                            cb0 += F5_PTR_GET(d->comps[1].buf, u8)[cOff] * 3;
                            cr0 += F5_PTR_GET(d->comps[2].buf, u8)[cOff] * 3;
                            cOff += dy * cpitch;
                            cb = (cb0 + F5_PTR_GET(d->comps[1].buf, u8)[cOff] * 3) >> 4;
                            cr = (cr0 + F5_PTR_GET(d->comps[2].buf, u8)[cOff] * 3) >> 4;
                        }
                    }
                    out[idx++] = lutR[yy + F5_PTR_GET(d->crToR, s32)[cr]];
                    out[idx++] = lutG[yy + ((F5_PTR_GET(d->cbToG, s32)[cb] + F5_PTR_GET(d->crToG, s32)[cr]) >> 16)];
                    out[idx++] = lutB[yy + F5_PTR_GET(d->cbToB, s32)[cb]];
                }
            }
        }
    }

    d->stripX += d->stripW;
    if (d->stripX == d->imgW) {
        d->stripX = 0;
        d->stripY += d->stripH;
    }
    return 1;
}

void prepare_range_limit_table(JpegDec *dec) {
    u8 *tbl;
    u8 *p;
    s32 i;
    s32 sz = 0x580;

    tbl = heap_alloc(sz, dec->mem.u16f.memFlags);
    mem_fill_byte_fast(tbl, 0, sz);
    p = tbl + 0x100;
    F5_PTR_SET(dec->rangeLimit, u8, p);
    for (i = 0; i < 0x100; i++) {
        F5_PTR_GET(dec->rangeLimit, u8)[i] = i;
    }
    p += 0x80;
    for (i = 0x80; i < 0x200; i++) {
        p[i] = 0xFF;
    }
    c_memcpy(p + 0x380, F5_PTR_GET(dec->rangeLimit, u8), 0x80);
    F5_PTR_SET(dec->rangeLimit5, u8, heap_alloc(sz, dec->mem.u16f.memFlags));
    c_memcpy(F5_PTR_GET(dec->rangeLimit5, u8), tbl, sz);
    for (i = 0; i < sz; i++) {
        F5_PTR_GET(dec->rangeLimit5, u8)[i] >>= 3;
    }
    F5_PTR_ADD(dec->rangeLimit5, u8, 0x100);
}

void jpeg_alloc_row_pool(JpegDec *arg0) {
    u8 *ptr;
    u8 i;

    ptr = (u8 *)heap_alloc(0x800, arg0->mem.u16f.memFlags);
    for (i = 0; i < 16; i++) {
        F5_PTR_SET(arg0->rowPtrs[i], s16, (s16 *)(ptr + (i << 7)));
    }
}
