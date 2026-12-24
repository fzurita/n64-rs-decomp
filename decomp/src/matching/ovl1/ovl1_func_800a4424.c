/* @rodata_f32 0x3f800000=ovl1_D_80096c80 */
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

typedef struct MatDef {
    u32 words[5];
    u8 f14;
    u8 nameChar;
    u8 pad16[0xE];
} MatDef;

typedef struct TexDef {
    void *data;
    u32 words[8];
    u8 *namePtr;
    u16 w;
    u16 h;
    u8 f2C;
    u8 f2D;
    u8 pad2E[6];
} TexDef;

typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 pad2C[4];
} TileSurf;

typedef struct Backdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    TileSurf *surf;
    void *fmt;
    u16 *aux;
    u8 id;
    u8 pad19[0x1F];
} Backdrop;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void func_80007ff0(void *, s32, s32);
extern u16 func_8001d284(MatDef *, TexDef *, s32);

extern MatDef ovl1_D_80096c28;
extern TexDef ovl1_D_80096c4c;
extern u8 ovl1_D_800bdb90;

Backdrop *ovl1_func_800a4424(s16 w, s16 h) {
    MatDef mat;
    TexDef tex;
    Backdrop *bd;
    TileSurf *surf;
    s32 bufSz;
    u16 matId;
    u32 i;

    mat = ovl1_D_80096c28;
    tex = ovl1_D_80096c4c;

    bd = func_800020c0(0x38, 0);
    func_80007ff0(bd, 0, 0x38);
    bd->tileW = 0x40;
    bd->tileH = 0x10;
    bd->bpp = 1;
    bd->numTiles = w / (s32)bd->tileW;
    bd->numTiles *= h / (s32)bd->tileH;
    bd->aux = func_800020c0(bd->numTiles * 2, 0);
    surf = func_800020c0(0x30, 0);
    bd->surf = surf;
    func_80007ff0(surf, 0, 0x30);
    surf->tiles = func_800020c0(bd->numTiles * 2, 0);

    bufSz = (s32)(bd->tileW * bd->tileH * bd->bpp) / 2;
    tex.w = bd->tileW;
    tex.h = bd->tileH;
    tex.f2C = 1;
    tex.f2D = 0;
    tex.data = func_800020c0(bufSz, 0);
    func_80007ff0(tex.data, 0xFF, bufSz);

    tex.namePtr[1] = ovl1_D_800bdb90 + 'A';
    mat.nameChar = ovl1_D_800bdb90 + 'A';
    surf->tiles[0] = bd->aux[0] = func_8001d284(&mat, &tex, 1);
    func_8000227c(tex.data);

    surf->cols = w / (s32)bd->tileW;
    surf->rows = h / (s32)bd->tileH;
    surf->scaleY = 1.0f;
    surf->scaleX = 1.0f;

    for (i = 1; i < bd->numTiles; i++) {
        surf->tiles[i] = surf->tiles[0];
        bd->aux[i] = 0xFFFF;
    }

    bd->id = ovl1_D_800bdb90++;
    return bd;
}
