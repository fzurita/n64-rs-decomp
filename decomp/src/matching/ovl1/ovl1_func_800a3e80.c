/* @rodata_f32 0x3f800000=ovl1_D_80096c1c */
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

typedef struct ImgHdr {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
    u8 pad08[4];
    u8 data[1];
} ImgHdr;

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
    ImgHdr *img;
    u16 *aux;
    u8 id;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x18];
} Backdrop;

typedef struct MatDef {
    u8 pad00[0x14];
    char name[0x10];
} MatDef;

typedef struct TexDef {
    u8 *data;
    u8 pad04[0x1C];
    u8 *pal;
    char *namePtr;
    u16 w;
    u16 h;
    u8 f2C;
    u8 pad2D;
    u16 fmt;
    u8 pad30[4];
} TexDef;

extern void *memcpy(void *, const void *, u32);
extern void c_memcpy(void *, void *, s32);
extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void func_80007d2c(char *, void *);
extern void func_80007ff0(void *, s32, s32);
extern u16 func_8001d284(MatDef *, TexDef *, s32);
extern ImgHdr *func_800592ac(char *);
extern s32 sprintf(char *, char *, ...);

extern char ovl1_D_80096bf0[];
extern u32 ovl1_D_80096bfc[];
extern u32 ovl1_D_80096c04[];
extern char ovl1_D_80096c10[];
extern u8 ovl1_D_800bdb90;

Backdrop *ovl1_func_800a3e80(char *name, u16 tileW, u16 tileH, u8 arg3) {
    u32 matName[2];
    u32 texName[2];
    char path[0x40];
    TexDef tex;
    MatDef mat;
    Backdrop *bd;
    TileSurf *surf;
    s32 palEntries;
    u8 *pixels;
    u32 i;
    u32 y;

    bd = func_800020c0(0x38, 0);
    func_80007ff0(bd, 0, 0x38);
    sprintf(path, ovl1_D_80096bf0, name);
    bd->img = func_800592ac(path);
    bd->flags = 0;
    bd->tileW = tileW;
    bd->tileH = tileH;
    bd->bpp = 2;
    bd->id = ovl1_D_800bdb90++;

    palEntries = 0x100;
    if ((bd->img->fmt & 0xF) == 0) {
        bd->bpp = 1;
        palEntries = 0x10;
    }
    if ((bd->img->fmt & 0xF) == 2) {
        bd->bpp = 4;
    }
    if ((bd->img->fmt & 0xF) == 3) {
        bd->bpp = 8;
    }

    bd->numTiles = ((bd->img->w + bd->tileW) - 1) / (s32)bd->tileW;
    bd->numTiles *= ((bd->img->h + bd->tileH) - 1) / (s32)bd->tileH;
    bd->aux = func_800020c0(bd->numTiles * 2, 0);
    for (i = 0; i < bd->numTiles; i++) {
        bd->aux[i] = 0xFFFF;
    }

    surf = func_800020c0(0x30, 0);
    bd->surf = surf;
    func_80007ff0(surf, 0, 0x30);
    bd->surf->tiles = func_800020c0(bd->numTiles * 2, 0);

    memcpy(matName, ovl1_D_80096bfc, 6);
    memcpy(texName, ovl1_D_80096c04, 7);
    ((char *)matName)[1] = bd->id + 'A';
    ((char *)texName)[1] = bd->id + 'A';
    func_80007ff0(&mat, 0, 0x24);
    func_80007ff0(&tex, 0, 0x34);
    func_80007d2c(mat.name, matName);
    tex.namePtr = (char *)texName;
    tex.w = bd->tileW;
    tex.h = bd->tileH;
    tex.f2C = 1;
    tex.fmt = bd->img->fmt | (arg3 != 0 ? 0x2000 : 0);
    tex.pal = bd->img->data;
    tex.data = func_800020c0((bd->tileW * bd->tileH * bd->bpp) / 2, 0);

    pixels = bd->img->data + ((bd->img->fmt & 0x8000) ? (palEntries * 4) : (palEntries * 3));
    if ((bd->img->fmt & 0xF) == 4 || (bd->img->fmt & 0xF) == 5 || (bd->img->fmt & 0xF) == 2 || (bd->img->fmt & 0xF) == 3) {
        pixels = bd->img->data;
    }

    for (i = 0; i < bd->numTiles; i++) {
        u32 cols;
        u32 baseOff;

        sprintf(&mat.name[2], ovl1_D_80096c10, i);
        sprintf(&tex.namePtr[2], ovl1_D_80096c10, i);
        cols = bd->img->w / bd->tileW;
        baseOff = (i % cols) * bd->tileW;
        baseOff += (i / cols) * bd->tileH * bd->img->w;
        baseOff *= bd->bpp;
        baseOff >>= 1;
        for (y = 0; y < bd->tileH; y++) {
            c_memcpy(tex.data + ((y * bd->tileW * bd->bpp) >> 1), pixels + (s32)(baseOff + ((y * bd->img->w * bd->bpp) >> 1)), (bd->tileW * bd->bpp) / 2);
        }
        bd->aux[i] = surf->tiles[i] = func_8001d284(&mat, &tex, 1);
    }

    func_8000227c(tex.data);
    surf->cols = bd->img->w / bd->tileW;
    surf->rows = bd->img->h / bd->tileH;
    surf->scaleX = 1.0f;
    surf->scaleY = 1.0f;
    surf->r = 0xFF;
    surf->g = 0xFF;
    surf->b = 0xFF;
    surf->a = 0xFF;
    func_8000227c(bd->img);
    bd->img = NULL;
    return bd;
}
