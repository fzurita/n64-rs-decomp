/* @rodata_f32 0x3f800000=ovl2_D_80096bb0 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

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
    void *image;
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
    u32 w[5];
    char name[0x10];
} HalMaterial;

extern void *func_800020c0(u32, u32);
extern void func_8000227c(void *);
extern s32 func_80007ff0(void *, s32, u32);
extern u32 func_8001d284(HalMaterial *, HalTexInfo *, s32);

extern const HalMaterial ovl2_D_80096b58;
extern const HalTexInfo ovl2_D_80096b7c;
extern u8 ovl2_D_800a06c4;

Backdrop *ovl2_func_8009f4f8(s16 xsize, s16 ysize) {
    HalMaterial mat;
    HalTexInfo tex_info;
    Backdrop *b;
    FontLayer *l;
    s32 blockSize;
    u32 i;

    mat = ovl2_D_80096b58;
    tex_info = ovl2_D_80096b7c;

    b = func_800020c0(sizeof(Backdrop), 0x10);
    func_80007ff0(b, 0, sizeof(Backdrop));
    b->tileW = 0x40;
    b->tileH = 0x10;
    b->mipCount = 4;
    b->numTiles = ((s32)xsize + b->tileW - 1) / (s32)b->tileW;
    b->numTiles *= ((s32)ysize + b->tileH - 1) / (s32)b->tileH;
    b->materialIDs = func_800020c0(b->numTiles * 2, 0x10);
    l = func_800020c0(sizeof(FontLayer), 0x10);
    b->layer = l;
    func_80007ff0(l, 0, sizeof(FontLayer));
    l->tiles = func_800020c0(b->numTiles * 2, 0x10);

    blockSize = ((s32)b->tileW * (s32)b->tileH * (s32)b->mipCount) / 2;
    tex_info.width = b->tileW;
    tex_info.height = b->tileH;
    tex_info.mip[0] = func_800020c0(blockSize, 0x10);
    func_80007ff0(tex_info.mip[0], 0xFF, blockSize);

    tex_info.name[1] = ovl2_D_800a06c4 + 0x41;
    mat.name[1] = ovl2_D_800a06c4 + 0x41;
    l->tiles[0] = b->materialIDs[0] = func_8001d284(&mat, &tex_info, 1);
    func_8000227c(tex_info.mip[0]);

    l->cols = xsize / b->tileW;
    l->rows = ysize / b->tileH;
    l->scaleY = 1.0f;
    l->scaleX = 1.0f;
    for (i = 1; i < b->numTiles; i++) {
        l->tiles[i] = l->tiles[0];
        b->materialIDs[i] = 0xFFFF;
    }
    b->index = ovl2_D_800a06c4++;
    return b;
}
