/* @rodata_f32 0x3f800000=ovl1_D_80096c18 */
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
    u8 pad08[8];
} ImgFmt;

typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} TileSurf;

typedef struct Backdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    s32 numTiles;
    TileSurf *surf;
    ImgFmt *fmt;
    u16 *aux;
    u8 id;
    u8 pad19[3];
    s32 flags;
    u8 pad20[0x14];
    s16 offX;
    s16 offY;
} Backdrop;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern u8 ovl1_D_800bdb90;

static __inline__ Backdrop *Backdrop_Alloc(u16 fmt, s16 tileW, s16 tileH, u32 flags) {
    Backdrop *bd = func_800020c0(0x38, 0);
    func_80007ff0(bd, 0, 0x38);
    bd->fmt = func_800020c0(0x10, 0);
    func_80007ff0(bd->fmt, 0, 0x10);
    bd->fmt->fmt = fmt;
    bd->id = ovl1_D_800bdb90++;
    bd->flags = flags;
    bd->tileW = tileW;
    bd->tileH = tileH;
    return bd;
}

Backdrop *ovl1_func_800a3bc8(Backdrop *src, u16 w, u16 h, s32 flags, s16 offX, s16 offY) {
    Backdrop *bd;
    TileSurf *surf;

    bd = Backdrop_Alloc(src->fmt->fmt, src->tileW, src->tileH, flags);
    ovl1_D_800bdb90--;
    bd->id = src->id;
    bd->fmt->w = w;
    bd->fmt->h = h;
    bd->offX = offX;
    bd->offY = offY;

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
    bd->surf = func_800020c0(0x30, 0);
    func_80007ff0(bd->surf, 0, 0x30);
    surf = bd->surf;
    surf->tiles = func_800020c0(bd->numTiles * 2, 0);
    surf->cols = (u16)((u32)w / (u32)bd->tileW);
    surf->rows = (u16)((u32)h / (u32)bd->tileH);
    surf->scaleX = 1.0f;
    surf->scaleY = 1.0f;
    surf->r = 0xFF;
    surf->g = 0xFF;
    surf->b = 0xFF;
    surf->a = 0xFF;
    return bd;
}
