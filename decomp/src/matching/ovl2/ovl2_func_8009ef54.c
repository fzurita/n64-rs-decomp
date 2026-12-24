/* @rodata_f32 0x3f800000=ovl2_D_80096b54 */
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

typedef struct {
    u16 kind;
    u16 pad2;
    u16 width;
    u16 height;
    u32 pad8;
    u8 data[1];
} HalImage;

typedef struct {
    u8 pad0[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;

typedef struct {
    u16 tileW;
    u16 tileH;
    u16 mipCount;
    u16 pad6;
    u32 numTiles;
    FontLayer *layer;
    HalImage *image;
    u16 *materialIDs;
    u8 index;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x18];
} Backdrop;

typedef struct {
    u8 *mip[8];
    void *palette;
    char *name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad2d;
    u16 flags;
    u16 pad30;
    u16 pad32;
} HalTexInfo;

typedef struct {
    u8 pad0[0x14];
    char name[0x10];
} HalMaterial;

extern void *func_800020c0(u32, u32);
extern void func_8000227c(void *);
extern s32 func_80007d2c(char *, const char *);
extern s32 func_80007ff0(void *, s32, u32);
extern void c_memcpy(void *, const void *, u32);
extern u32 func_8001d284(HalMaterial *, HalTexInfo *, s32);
extern s32 sprintf(char *, const void *, ...);
extern HalImage *func_800592ac(const char *);

extern s32 ovl2_D_80096b30;
extern const u32 ovl2_D_80096b3c[];
extern const u32 ovl2_D_80096b44[];
extern s32 ovl2_D_80096b4c;
extern u8 ovl2_D_800a06c4;

Backdrop *ovl2_func_8009ef54(const char *name, u16 w, u16 h, u8 mode) {
    Backdrop *b;
    FontLayer *l;
    s32 palEntries;
    u32 i, y;
    u8 *pixels;
    union { char s[8]; u32 w[2]; } matName;
    union { char s[8]; u32 w[2]; } texName;
    char path[0x40];
    HalTexInfo tex_info;
    HalMaterial mat;

    b = func_800020c0(sizeof(Backdrop), 0x10);
    func_80007ff0(b, 0, sizeof(Backdrop));
    sprintf(path, &ovl2_D_80096b30, name);
    b->image = func_800592ac(path);
    b->flags = 0;
    b->tileW = w;
    b->tileH = h;
    b->index = ovl2_D_800a06c4++;
    palEntries = 0x100;
    b->mipCount = 2;
    if ((b->image->kind & 0xF) == 0) {
        b->mipCount = 1;
        palEntries = 0x10;
    }
    if ((b->image->kind & 0xF) == 2) {
        b->mipCount = 4;
    }
    if ((b->image->kind & 0xF) == 3) {
        b->mipCount = 8;
    }
    b->numTiles = ((s32)b->image->width + b->tileW - 1) / (s32)b->tileW;
    b->numTiles *= ((s32)b->image->height + b->tileH - 1) / (s32)b->tileH;
    b->materialIDs = func_800020c0(b->numTiles * 2, 0x10);
    for (i = 0; i < b->numTiles; i++) {
        b->materialIDs[i] = 0xFFFF;
    }
    l = func_800020c0(sizeof(FontLayer), 0x10);
    b->layer = l;
    func_80007ff0(b->layer, 0, sizeof(FontLayer));
    b->layer->tiles = func_800020c0(b->numTiles * 2, 0x10);
    __builtin_memcpy(matName.w, ovl2_D_80096b3c, 6);
    __builtin_memcpy(texName.w, ovl2_D_80096b44, 7);
    matName.s[1] = 0x41 + b->index;
    texName.s[1] = 0x41 + b->index;
    func_80007ff0(&mat, 0, sizeof(HalMaterial));
    func_80007ff0(&tex_info, 0, sizeof(HalTexInfo));
    func_80007d2c(mat.name, matName.s);
    tex_info.name = texName.s;
    tex_info.width = b->tileW;
    tex_info.height = b->tileH;
    tex_info.mipCount = 1;
    tex_info.flags = b->image->kind | (mode ? 0x2000 : 0);
    tex_info.palette = b->image->data;
    tex_info.mip[0] = func_800020c0(((s32)b->tileW * (s32)b->tileH * (s32)b->mipCount) / 2, 0x10);
    pixels = b->image->data + (((b->image->kind & 0x8000) ? 4 : 3) * palEntries);
    if ((u16)(b->image->kind & 0xF) == 4 || (u16)(b->image->kind & 0xF) == 5 ||
        (u16)(b->image->kind & 0xF) == 2 || (u16)(b->image->kind & 0xF) == 3) {
        pixels = b->image->data;
    }
    for (i = 0; i < b->numTiles; i++) {
        u32 tilesX;
        u32 col, row, off;

        sprintf(mat.name + 2, &ovl2_D_80096b4c, i);
        sprintf(tex_info.name + 2, &ovl2_D_80096b4c, i);
        tilesX = (u32)b->image->width / b->tileW;
        col = i % tilesX;
        row = i / tilesX;
        off = col * b->tileW;
        off += row * b->tileH * b->image->width;
        off *= b->mipCount;
        off >>= 1;
        for (y = 0; y < b->tileH; y++) {
            u8 *dst = tex_info.mip[0] + ((y * b->tileW * b->mipCount) >> 1);
            u8 *src = pixels + (off + ((y * b->image->width * b->mipCount) >> 1));
            c_memcpy(dst, src, ((s32)b->tileW * (s32)b->mipCount) / 2);
        }
        b->materialIDs[i] = l->tiles[i] = func_8001d284(&mat, &tex_info, 1);
    }
    func_8000227c(tex_info.mip[0]);
    l->cols = b->image->width / b->tileW;
    l->rows = b->image->height / b->tileH;
    l->scaleX = 1.0f;
    l->scaleY = 1.0f;
    l->rgba[0] = 0xFF;
    l->rgba[1] = 0xFF;
    l->rgba[2] = 0xFF;
    l->rgba[3] = 0xFF;
    func_8000227c(b->image);
    b->image = NULL;
    return b;
}
