/* @rodata_f32 0x3f800000=ovl1_D_80096c0c */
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

typedef struct ImgFmt {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
} ImgFmt;

typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} TileSurf;

typedef struct Backdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    TileSurf *surf;
    ImgFmt *fmt;
    u16 *aux;
    u8 id;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x14];
    u16 offX;
    u16 offY;
} Backdrop;

typedef struct JpegDec {
    u8 pad00[0x3C];
    u16 imgW;
    u16 imgH;
} JpegDec;

typedef struct JpegInfo {
    u16 tileW;
    u16 tileH;
    u16 flags;
    u16 pad06;
    s32 fmt;
    s32 pad0C;
    u8 pad10[0x18];
    u16 offX;
    u16 offY;
} JpegInfo;



typedef struct LoadState {
    u32 matName[2];
    u32 texName[2];
    u32 f10;
    u8 mat[0x14];
    char matStr[0x10];
    void *texData;
    void *alphaData;
    u8 pad40[0x1C];
    void *texNamePtr;
    u16 w;
    u16 h;
    u8 f64;
    u8 f65;
    u16 texFmt;
    u8 pad68[4];
    JpegDec *dec;
    JpegDec *alphaDec;
} LoadState;

extern void *func_800020c0(s32, s32);
extern void func_80007d2c(char *, void *);
extern void func_80007ff0(void *, s32, s32);
extern char *ovl1_func_800a5548(char *);
extern JpegDec *ovl1_func_800a5920(char *, JpegInfo *, char *, u32);
extern s32 sprintf(char *, char *, ...);

extern char ovl1_D_80096bf0[];
extern void *memcpy(void *, const void *, u32);
extern u32 ovl1_D_80096bfc[];
extern u32 ovl1_D_80096c04[];

void ovl1_func_800a3760(Backdrop *bd, LoadState *st, char *name, u32 threadId) {
    char path[0x30];
    JpegInfo ji;
    char err[4];
    s32 alphaSz;
    s32 pixelCount;

    ji.tileW = bd->tileW;
    ji.tileH = bd->tileH;
    ji.offX = bd->offX;
    ji.offY = bd->offY;
    ji.fmt = bd->fmt->fmt;
    ji.pad0C = 0;
    ji.flags = 0x150;
    if (bd->offX != 0 && bd->offY != 0) {
        ji.flags = 0x1D0;
    }

    sprintf(path, ovl1_D_80096bf0, name);
    st->dec = ovl1_func_800a5920(path, &ji, err, threadId);
    if (bd->fmt->w == 0) {
        TileSurf *surf;
        u32 i;

        bd->fmt->w = st->dec->imgW;
        bd->fmt->h = st->dec->imgH;
        switch (bd->fmt->fmt) {
        case 2:
            bd->bpp = 4;
            break;
        case 3:
            bd->bpp = 8;
            break;
        case 5:
            bd->bpp = 2;
            break;
        case 4:
            bd->bpp = 1;
            break;
        }
        bd->numTiles = (((bd->fmt->w + bd->tileW) - 1) / (s32)bd->tileW) *
                       (((bd->fmt->h + bd->tileH) - 1) / (s32)bd->tileH);
        bd->aux = func_800020c0(bd->numTiles * 2, 0);
        for (i = 0; i < bd->numTiles; i++) {
            bd->aux[i] = 0xFFFF;
        }
        if (bd->surf == NULL) {
            bd->surf = func_800020c0(0x30, 0);
            func_80007ff0(bd->surf, 0, 0x30);
        }
        surf = bd->surf;
        surf->tiles = func_800020c0(bd->numTiles * 2, 0);
        surf->cols = st->dec->imgW / bd->tileW;
        surf->rows = st->dec->imgH / bd->tileH;
        surf->scaleX = 1.0f;
        surf->scaleY = 1.0f;
        surf->r = 0xFF;
        surf->g = 0xFF;
        surf->b = 0xFF;
        surf->a = 0xFF;
    }

    memcpy(st->matName, ovl1_D_80096bfc, 6);
    memcpy(st->texName, ovl1_D_80096c04, 7);
    ((char *)st->matName)[1] = bd->id + 'A';
    ((char *)st->texName)[1] = bd->id + 'A';
    func_80007ff0(st->mat, 0, 0x24);
    func_80007ff0(&st->texData, 0, 0x34);
    func_80007d2c(st->matStr, &st->matName);
    st->texNamePtr = &st->texName;
    st->w = bd->tileW;
    st->h = bd->tileH;
    st->f64 = 1;
    st->texFmt = bd->fmt->fmt;

    if (bd->flags & 6) {
        if (bd->flags & 2) {
            st->texFmt |= 0x800;
            ji.fmt = 4;
        }
        if (bd->flags & 4) {
            st->texFmt |= 0x400;
            ji.fmt = 5;
        }
        ji.tileW = bd->tileW >> 1;
        ji.tileH = bd->tileH >> 1;
        st->f65 = 1;
        st->alphaDec = ovl1_func_800a5920(ovl1_func_800a5548(path), &ji, err, threadId);
    }

    pixelCount = bd->tileW * bd->tileH;
    {
        s32 texSz = (pixelCount * bd->bpp) / 2;
        alphaSz = (bd->flags & 6) ? (pixelCount / 4) : 0;
        st->texData = func_800020c0(texSz, 0);
    }
    if (bd->flags & 6) {
        st->alphaData = func_800020c0(alphaSz, 0);
    }
    st->f10 = 0;
}
