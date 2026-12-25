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
    JpegComp comps[4];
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
} JpegDec;

extern void c_memcpy(void *, void *, s32);
extern void func_80007ff0(void *, s32, s32);
extern void ovl1_func_800a6960(JpegDec *);

s32 ovl1_func_800a7c0c(JpegDec *d, u8 *out) {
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
