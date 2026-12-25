/* Merged Pure-C TU: main/engine/terrain/terrain_tex_cache (39 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 flags;
    f32 scaleU;
    f32 scaleV;
    u32 unk0C;
    u32 unk10;
    char name[16];
} HalMaterial;
typedef struct {
    u8 *mip[9];
    char *name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad2D;
    s16 flags;
    u8 colorKey[4];
} HalTexInfo;
typedef struct {
    void *prev;
    void *next;
    s16 rows;
    s16 cols;
    u16 *tiles;
    s16 *positions;
    u32 flags;
    f32 x;
    f32 y;
    u32 fog;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;
typedef struct {
    u16 numGlyphs;
    u16 glyphWidth;
    u16 glyphHeight;
    u16 textureHeight;
    s16 letterSpacing;
    u16 lineSpacing;
    u8 *charList;
    char *fileName;
    u8 monospace;
    u8 pad15[3];
    u8 *widthTable;
    s8 spaceExtra;
    u8 numMips;
    u8 hasAlpha;
    u8 hasSolid;
    u8 *mapping;
    u16 *matAlpha;
    u16 *matSolid;
    u16 maxLayers;
    u16 pad2E;
    u32 visibleMask;
    FontLayer *layers[20];
    u8 solidState[20];
    u8 pad98[0x50];
    u16 maxChars;
    u16 padEA;
    s16 *offsetPool;
    u16 *matPool;
    void *pool;
    u8 idChar;
    u8 padF9[3];
    s16 *tabStops;
    s16 numTabStops;
    u8 useSolid;
} Font;
typedef struct {
    u16 flags;
    u16 pad_2;
    f32 scaleU;
    f32 scaleV;
    s32 pad_c;
    s32 pad_10;
    char name[16];
} HalMaterial_u1;
typedef struct {
    void *mip[9];
    char *name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad_2d;
    u16 flags;
    u8 colourKey[3];
    u8 pad_33;
} HalTexInfo_u1;
typedef struct {
    u8 pad_0[4];
    u16 width;
    u16 height;
    u8 colourKey[3];
    u8 pad_b;
    u8 data[1];
} HalImage;
typedef struct {
    u8 pad_0[8];
    u16 cols;
    u8 pad_a[2];
    u16 *tiles;
    void *positions;
    s32 flags;
    u8 pad_18[0x14];
    u8 rgba[4];
} FontLayer_u2;
typedef struct {
    u16 numGlyphs;
    u8 pad_2[0x1c];
    u8 hasAlpha;
    u8 hasSolid;
    u8 pad_20[4];
    u16 *matAlpha;
    u16 *matSolid;
    u8 pad_2c[4];
    u32 visibleMask;
    FontLayer_u2 *layers[20];
    u8 solidState[20];
    u8 pad_98[0x5c];
    void *pool;
} Font_u2;
typedef struct {
    u8 pad_0[8];
    u16 cols;
    u8 pad_a[2];
    u16 *tiles;
    s16 *positions;
    u8 pad_14[4];
    f32 x;
    f32 y;
    u8 pad_20[4];
    f32 scaleX;
    f32 scaleY;
} FontLayer_u3;
typedef struct {
    u8 pad_0[6];
    u16 textureHeight;
    u8 pad_8[0x2c];
    FontLayer_u3 *layers[20];
    u8 pad_84[0x14];
    struct { s16 x; s16 y; } pos[20];
} Font_u3;
typedef struct {
    s16 x;
    s16 y;
} Offset2;
typedef struct {
    u8 pad00[0x08];
    u16 cols;
    u16 pad0A;
    u16 *tiles;
    Offset2 *positions;
    u32 pad14;
    f32 x;
    f32 y;
} FontLayer_u4;
typedef struct {
    u16 numGlyphs;
    u16 glyphWidth;
    u16 glyphHeight;
    u16 textureHeight;
    s16 letterSpacing;
    u16 lineSpacing;
    u8 *charList;
    char *fileName;
    u8 monospace;
    u8 pad15[3];
    u8 *widthTable;
    s8 spaceExtra;
    u8 pad1D[3];
    u8 *mapping;
    u16 *matAlpha;
    u16 *matSolid;
    u8 pad2C[0xD0];
    s16 *tabStops;
    s16 numTabStops;
    u8 useSolid;
} Font_u4;
typedef struct {
    u8 pad_0x00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    s16 *positions;
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
    u8 pad_0x30[8];
} FontLayer_u5;
typedef struct {
    u16 pad_0x00;
    s16 glyphWidth;
    u16 pad_0x04;
    s16 textureHeight;
    u8 pad_0x08[0x17];
    u8 hasSolidMaterials;
    u8 pad_0x20[0x10];
    u32 visibleMask;
    FontLayer_u5 *layers[20];
    u8 solidState[20];
    s16 layerOrigin[20][2];
    u16 maxChars;
    u16 pad_0xea;
    s16 *offsetPool;
    u16 *materialPool;
    void *pool;
} Font_u5;
typedef struct {
    u8 front;
    u8 direction;
    u8 pad_0x02[2];
    f32 alpha;
    u8 font;
    u8 layer;
    s16 x;
    s16 y;
    u8 rate;
    u8 pad_0x0f;
    char *text;
    void *pool;
} FontFade;
typedef struct {
    u8 pad_0x00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    s16 *positions;
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
    u8 pad_0x30[8];
} FontLayer_u6;
typedef struct {
    u16 pad_0x00;
    s16 glyphWidth;
    u16 pad_0x04;
    s16 textureHeight;
    u8 pad_0x08[0x17];
    u8 hasSolidMaterials;
    u8 pad_0x20[0x10];
    u32 visibleMask;
    FontLayer_u6 *layers[20];
    u8 solidState[20];
    s16 layerOrigin[20][2];
    u16 maxChars;
    u16 pad_0xea;
    s16 *offsetPool;
    u16 *materialPool;
    void *pool;
} Font_u6;
typedef struct {
    u8 front;
    s8 direction;
    u8 pad_0x02[2];
    f32 alpha;
    u8 font;
    u8 layer;
    s16 x;
    s16 y;
    u8 rate;
    u8 pad_0x0f;
    char *text;
    void *pool;
} FontFade_u6;
typedef struct {
    u8 pad_0x00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    s16 *positions;
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
    u8 pad_0x30[8];
} FontLayer_u8;
typedef struct {
    u16 pad_0x00;
    s16 glyphWidth;
    u16 pad_0x04;
    s16 textureHeight;
    u8 pad_0x08[0x17];
    u8 hasSolidMaterials;
    u8 pad_0x20[0x10];
    u32 visibleMask;
    FontLayer_u8 *layers[20];
    u8 solidState[20];
    s16 layerOrigin[20][2];
    u16 maxChars;
    u16 pad_0xea;
    s16 *offsetPool;
    u16 *materialPool;
    void *pool;
} Font_u8;
typedef struct {
    FontLayer_u8 header;
    f32 scale;
    u8 font;
    u8 layer;
    u8 pad_0x3e[2];
    s16 x;
    s16 y;
    u8 pad_0x44[2];
    u8 rate;
    u8 pad_0x47;
    u8 alpha;
    u8 pad_0x49[0x403];
    FontLayer_u8 *glowLayer;
    void *pool;
    u8 pad_0x454[4];
} FontGlow;
typedef struct {
    u8 pad_0[8];
    u16 f_0x8;
    u8 pad_a[2];
    void *f_0xc;
    void *f_0x10;
    s32 f_0x14;
} FontLayer_u9;
typedef struct {
    u8 pad_0[0x1f];
    u8 f_0x1f;
    u8 pad_20[0x10];
    s32 f_0x30;
    FontLayer_u9 *layers[20];
    u8 f_0x84[20];
    struct { s16 x; s16 y; } pos[20];
    u16 f_0xe8;
    u8 pad_ea[2];
    u8 *f_0xec;
    u8 *f_0xf0;
    s32 f_0xf4;
} Font_u9;
typedef struct {
    u8 pad_0[0x30];
    s32 f_0x30;
    s32 f_0x34;
    u8 pad_38[4];
    u8 f_0x3c;
    u8 f_0x3d;
    u8 pad_3e[2];
    s16 f_0x40;
    s16 f_0x42;
    u16 f_0x44;
    u8 pad_46;
    u8 f_0x47;
    u8 pad_48[0x408];
    s32 f_0x450;
    u8 f_0x454;
    u8 f_0x455;
    u8 f_0x456;
} TextBox;
typedef struct {
    u8 pad_0[0x8];
    u16 cols;
    u8 pad_A[0x2];
    u16 *tiles;
    s16 *positions;
    u8 pad_14[0x4];
    f32 x;
    f32 y;
    u8 pad_20[0x4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer_u10;
typedef struct {
    u16 pad_0;
    u16 glyphWidth;
    u16 pad_4;
    u16 textureHeight;
    u8 pad_8[0x2C];
    FontLayer_u10 *layers[1];
} Font_u10;
typedef struct {
    FontLayer_u10 header;
    f32 timer;
    f32 trailTimer;
    f32 scale;
    u8 font;
    u8 layer;
    u16 shown;
    u8 pad_40[0x4];
    s16 total;
    u8 rate;
    u8 GlowLen;
    u8 alpha;
    u8 pad_49;
    s16 glowOffsets[256][2];
    u8 pad_44A[0x2];
    FontLayer_u10 *glowLayer;
    void *pool;
    u8 erasing;
    u8 endReported;
    u8 started;
} FontGlow_u10;
typedef struct {
    u16 flags;
    u16 pad_2;
    f32 scaleU;
    f32 scaleV;
    s32 pad_c;
    s32 pad_10;
    char name[16];
} HalMaterial_u11;
typedef struct {
    void *mip[9];
    const char *name;
    s16 width;
    s16 height;
    u8 mipCount;
    u8 pad_2d[2];
    u8 flags;
    s32 pad_30;
} HalTexInfo_u11;
typedef struct {
    void *prev;
    void *next;
    s16 rows;
    s16 cols;
    u16 *tiles;
    void *positions;
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
    u16 matID;
    u16 pad_32;
} GlowLayer;
typedef struct {
    u16 count;
    s16 fixedWidth;
    u8 pad4[0x10];
    u8 isFixed;
    u8 pad15[3];
    u8 *widths;
    u8 pad1C[8];
    u16 *mat1;
    u16 *mat2;
} Font_800797dc;
typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s16 unk2C;
    s32 unk30;
    s32 unk34[20];
    u8 unk84[20];
    u8 pad98[0x54];
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s8 unkF8;
    s32 unkFC;
} Font_800798cc;
typedef struct { u8 pad[0x34]; void *layers[20]; } Font_800799b0;
typedef struct { u8 pad0[0x2C]; u16 count; u8 pad2E[6]; void *layers[20]; u8 pad84[0x70]; void *pool; } Font_800799e0;
typedef struct {
    u8 pad0[8];
    u16 count;
    u16 padA;
    u16 *idx;
    u32 *verts;
    u32 flags;
} TextObj_80079a70;
typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
    u8 pad20[0x10];
    u32 mask;
    TextObj_80079a70 *objs[20];
    u8 pad84[0x14];
    s16 pos[20][2];
    u16 maxChars;
    u16 padEA;
    u32 *vertBuf;
    u16 *idxBuf;
    void *layer;
} Font_80079a70;
typedef struct { u8 pad[0x34]; void *layers[20]; } Font_80079bc8;
typedef struct { u8 pad[0x34]; s32 layers[20]; } Font_80079c64;
typedef struct { u8 f0; u8 pad[7]; u8 f8; u8 f9; } Arg_80079c64;
typedef struct { u8 pad[0x34]; s32 layers[20]; } Font_80079c9c;
typedef struct { u8 f0; u8 pad[7]; u8 f8; u8 f9; } Arg_80079c9c;
typedef struct {
    u16 count;
    u8 pad_2[0xa];
    u8 *chars;
    u8 pad_10[0x8];
    u8 *widths;
    u8 pad_1c[0xc];
    u16 *glyphs;
} FontData;
typedef struct {
    u16 count;
    u8 pad_2[0xa];
    u8 *chars;
    u8 pad_10[0x14];
    u16 *glyphs_24;
} FontData_u32;
typedef struct { u8 pad[6]; u16 unk6; u8 pad2[0x2C]; void *layers[20]; } Font_80079eec;

extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern const HalMaterial_u1 k_font_default_material;
extern char k_str_font_placeholder[];
extern char *s_fxBitmapNames[];
extern u16 FONTS_FX_MatIDs_ALPHA[];
extern u16 FONTS_FX_MatIDs_SOLID[];
extern s8 g_FxGlyphWidth[];
extern Offset2 g_FxGlyphOffset[];
extern u8 g_font_layout_flags;
extern s16 g_font_wrap_width;

extern void heap_free(void *);
extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, u8 *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void c_memcpy(void *, void *, u32);
extern s32 sprintf(char *, const char *, ...);
extern HalImage *asset_load_file(char *);
void FontFade_Update(void *arg0, f32 arg1, f32 arg2);
GlowLayer *FontGlow_CreateGlowLayer(s16 xsize, s16 ysize);
s16 Font_GetMaterialWidth(u16 arg0, u16 arg1);
void *Font_GetLayer(u32 arg0, u16 arg1);
s16 Font_GetLineOffset(s16 arg0);

static inline void build_char_map(u8 font_id) {
    extern void *heap_alloc(u32, s32);
    extern Font *g_Fonts[];

    Font *f = g_Fonts[font_id];
    u32 c;

    f->mapping = (u8 *)heap_alloc(0x100, 0);
    for (c = 0; c < 0x100; c++) {
        u8 val = 0xFF;
        if (c >= 1 && c <= 6) {
            val = 0;
        } else {
            u32 g;
            for (g = 0; g < f->numGlyphs; g++) {
                if (f->charList[g] == c) {
                    val = g;
                    break;
                }
            }
        }
        f->mapping[c] = val;
    }
}

void Font_Load(void *pool, u16 font_id, u16 num_layers, u16 maxChars) {
    extern void *heap_alloc(u32, s32);
    extern u16 hal_MaterialCreateAuto(HalMaterial *, HalTexInfo *, s32);
    extern Font *g_Fonts[];

    char name[64];
    u8 mipmap_level = 0;
    HalMaterial mat = { 0x00010000, 1.0f, 1.0f, 0, 0, "___" };
    HalTexInfo tex = { { NULL }, "___", 0, 0, 1, 0, 4, { 0, 0, 0, 0 } };
    u8 *fontMem[8];
    char suffix[8];
    Font *f;
    u32 i;

    f = g_Fonts[font_id];
    build_char_map((u8)font_id);
    f->matSolid = (u16 *)heap_alloc(f->numGlyphs * 2, 0);
    f->matAlpha = (u16 *)heap_alloc(f->numGlyphs * 2, 0);
    for (i = 0; i < 8; i++) {
        fontMem[i] = NULL;
    }
    for (i = 0; i < f->numMips; i++) {
        u32 len;
        s32 slot;
        suffix[0] = 0;
        if (i != 0) {
            sprintf(suffix, "_mm%ld", i);
        }
        sprintf(name, "fonts/%s%s", f->fileName, suffix);
        len = drive_entry_stored_size(-1, name);
        if (len == 0xFFFFFFFFU || len == 0) {
            break;
        }
        fontMem[i] = (u8 *)heap_alloc(len, 0);
        slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, name, 0);
        drive_ring_post_read(g_GameThreadId, 0, slot, 0, len, fontMem[i]);
        gsys_UnloadResource(g_GameThreadId, slot);
        mipmap_level = i + 1;
    }
    tex.colorKey[0] = fontMem[0][8];
    tex.colorKey[1] = fontMem[0][9];
    tex.colorKey[2] = fontMem[0][10];
    tex.height = f->textureHeight;
    tex.name[0] = f->idChar;
    mat.name[0] = f->idChar;
    for (i = 0; i < f->numGlyphs; i++) {
        u32 lvl;
        mat.name[1] = f->charList[i];
        tex.name[1] = f->charList[i];
        for (lvl = 0; lvl < mipmap_level; lvl++) {
            u32 div = 1 << lvl;
            tex.mip[lvl] = fontMem[lvl] + 12 + ((((f->glyphWidth / div) + 1) >> 1) * f->glyphHeight / div) * i;
        }
        if (mipmap_level == 1 && font_id != 3) {
            u16 w = f->widthTable[i];
            u16 row;
            if (font_id == 0 || font_id == 5) {
                w += 3;
                if (w > f->glyphWidth) {
                    w = f->glyphWidth;
                }
            }
            w = (w + 1) & 0xFFFE;
            for (row = 0; row < f->textureHeight; row++) {
                c_memcpy(tex.mip[0] + (s32)(row * w) / 2, tex.mip[0] + (s32)(row * f->glyphWidth) / 2, (u16)(w >> 1));
            }
            tex.width = w;
        } else {
            tex.width = f->glyphWidth;
        }
        tex.mipCount = mipmap_level;
        if (f->hasSolid == 1) {
            mat.name[2] = 'S';
            tex.name[2] = 'S';
            tex.flags = 0x4004;
            f->matSolid[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        } else {
            f->matSolid[i] = 0xFFFF;
        }
        if (f->hasAlpha == 1) {
            mat.name[2] = 'A';
            tex.name[2] = 'A';
            tex.flags = 0x2004;
            f->matAlpha[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        } else {
            f->matAlpha[i] = 0xFFFF;
        }
    }
    for (i = 0; i < 8; i++) {
        if (fontMem[i] != NULL) {
            heap_free(fontMem[i]);
            fontMem[i] = NULL;
        }
    }
    for (i = 0; i < 20; i++) {
        f->solidState[i] = 1;
        f->layers[i] = NULL;
    }
    for (i = 0; i < num_layers; i++) {
        f->layers[i] = (FontLayer *)heap_alloc(0x30, 0);
    }
    for (i = 0; i < num_layers; i++) {
        FontLayer *l = f->layers[i];
        mem_fill_byte_fast(l, 0, 0x30);
        l->cols = 1;
        l->rows = 1;
        l->scaleX = 1.0f;
        l->scaleY = 1.0f;
        l->flags = 0x12;
        l->rgba[0] = 0xFF;
        l->rgba[1] = 0xFF;
        l->rgba[2] = 0xFF;
        l->rgba[3] = 0xFF;
    }
    f->maxLayers = num_layers;
    f->visibleMask = 0;
    f->pool = pool;
    f->tabStops = NULL;
    f->maxChars = maxChars;
    f->offsetPool = (s16 *)heap_alloc((u32)maxChars * 4 * num_layers, 0);
    f->matPool = (u16 *)heap_alloc((u32)maxChars * 2 * num_layers, 0);
    f->useSolid = f->hasSolid;
}

void terrain_tex_cache_init(u8 skipSolid) {
    extern u16 hal_MaterialCreateAuto(HalMaterial_u1 *, HalTexInfo_u1 *, s32);

    char path[64];
    HalMaterial_u1 mat = k_font_default_material;
    HalTexInfo_u1 tex;
    u32 i;

    mem_fill_byte_fast(&tex, 0, sizeof(HalTexInfo_u1));
    tex.name = k_str_font_placeholder;
    tex.mipCount = 1;
    for (i = 0; i < 6; i++) {
        HalImage *img;
        sprintf(path, "fonts/%s", s_fxBitmapNames[i]);
        img = asset_load_file(path);
        tex.colourKey[0] = img->colourKey[0];
        tex.colourKey[1] = img->colourKey[1];
        tex.colourKey[2] = img->colourKey[2];
        tex.width = img->width;
        tex.height = img->height;
        tex.name[0] = 'X';
        tex.name[1] = '0' + i;
        mat.name[0] = 'X';
        mat.name[1] = '0' + i;
        tex.mip[0] = img->data;
        mat.name[2] = 'A';
        tex.name[2] = 'A';
        tex.flags = 0x8002;
        FONTS_FX_MatIDs_SOLID[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        if (skipSolid == 0) {
            mat.name[2] = 'S';
            tex.name[2] = 'S';
            tex.flags = 0x4002;
            FONTS_FX_MatIDs_ALPHA[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        } else {
            FONTS_FX_MatIDs_ALPHA[i] = FONTS_FX_MatIDs_SOLID[i];
        }
        heap_free(img);
    }
}

void Font_SetLayerAlpha(u16 font_id, u16 layer, u8 alpha) {
    extern Font_u2 *g_Fonts[];
    extern void LayerPool_SetVisible(void *, FontLayer_u2 *, s32);

    Font_u2 *f = g_Fonts[font_id];
    FontLayer_u2 *l;
    u32 i, j;
    if ((f->visibleMask & (1u << layer)) == 0) {
        return;
    }
    l = Font_GetLayer(font_id, layer);
    if (alpha == 0xFF && f->hasSolid == 0) {
        alpha = 0xFE;
    }
    if (alpha == 0xFF) {
        if (f->solidState[layer] == 0) {
            for (i = 0; i < l->cols; i++) {
                for (j = 0; j < f->numGlyphs; j++) {
                    if (l->tiles[i] == f->matAlpha[j]) {
                        l->tiles[i] = f->matSolid[j];
                        break;
                    }
                }
                for (j = 0; j < 6; j++) {
                    if (l->tiles[i] == FONTS_FX_MatIDs_SOLID[j]) {
                        l->tiles[i] = FONTS_FX_MatIDs_ALPHA[j];
                        break;
                    }
                }
            }
            f->solidState[layer] = 1;
        }
        l->flags &= ~1;
    } else {
        if (f->solidState[layer] != 0) {
            for (i = 0; i < l->cols; i++) {
                for (j = 0; j < f->numGlyphs; j++) {
                    if (l->tiles[i] == f->matSolid[j]) {
                        l->tiles[i] = f->matAlpha[j];
                        break;
                    }
                }
                for (j = 0; j < 6; j++) {
                    if (l->tiles[i] == FONTS_FX_MatIDs_ALPHA[j]) {
                        l->tiles[i] = FONTS_FX_MatIDs_SOLID[j];
                        break;
                    }
                }
            }
            f->solidState[layer] = 0;
        }
        l->flags |= 1;
    }
    l->rgba[3] = alpha;
    if (f->pool != NULL) {
        LayerPool_SetVisible(f->pool, l, (alpha != 0 && l->cols != 0));
    }
}

f32 Font_CentreLayer(u16 font_id, u16 layer_id, f32 scale) {
    extern Font_u3 *g_Fonts[];

    Font_u3 *f = g_Fonts[font_id];
    FontLayer_u3 *l = f->layers[layer_id];
    s16 minX = 10000;
    s16 maxX = -10000;
    s16 i;
    f32 dx, dy;
    for (i = 0; i < l->cols; i++) {
        s16 w = Font_GetMaterialWidth(font_id, l->tiles[i]);
        s16 x = l->positions[i * 2];
        if ((s16)(x + w) > maxX) {
            maxX = x + w;
        }
        if (x < minX) {
            minX = x;
        }
    }
    {
        s32 width = maxX - minX;
        dy = (1.0f - scale) * (f32)(l->positions[l->cols * 2 - 1] + f->textureHeight - l->positions[1]) * 0.5f;
        dx = (f32)width * 0.5f + (f32)minX;
        l->scaleX = scale;
        l->scaleY = scale;
        l->x = (f32)f->pos[layer_id].x + (1.0f - scale) * dx;
        l->y = (f32)f->pos[layer_id].y + dy;
    }
    return dy;
}

void Font_Layout(u16 font_id, FontLayer_u4 *l, u32 max_len, u8 *text, s16 x, s16 y) {
    extern Font_u4 *g_Fonts[];
    extern s16 g_font_align_width;

    Font_u4 *f;
    u16 *materials;
    Offset2 *offsets;
    u8 tab = 0;
    s16 lineY = 0;
    u32 count = 0;
    s16 curX;

    f = g_Fonts[font_id];
    materials = l->tiles;
    offsets = l->positions;
    curX = Font_GetLineOffset(0);

    for (;;) {
        u8 c = *text++;

        switch (c) {
        case 0x20:
            curX += f->glyphWidth + f->letterSpacing + f->spaceExtra;
            break;
        case 9:
            if (f->tabStops != NULL) {
                curX = f->tabStops[tab];
                if ((s32)tab < f->numTabStops - 1) {
                    tab++;
                }
            }
            break;
        case 0x7E:
            lineY += 1;
            curX = Font_GetLineOffset(lineY);
            tab = 0;
            break;
        case 10:
            lineY += f->glyphHeight + f->lineSpacing;
            curX = Font_GetLineOffset(lineY);
            tab = 0;
            break;
        case 0:
            goto done;
        default:
            if (c >= 0x20) {
                c = f->mapping[c];
                if (c == 0xFF) {
                    curX += f->glyphWidth + f->letterSpacing;
                    break;
                }
                materials[count] = (f->useSolid != 0) ? f->matSolid[c] : f->matAlpha[c];
                offsets[count].x = curX;
                offsets[count].y = lineY;
                curX = (s32)curX + ((f->monospace != 0 ? (s32)f->glyphWidth : (s32)f->widthTable[c]) + f->letterSpacing);
            } else {
                if (c >= 7) {
                    curX += f->glyphWidth + f->letterSpacing;
                    break;
                }
                materials[count] = FONTS_FX_MatIDs_ALPHA[c - 1];
                offsets[count].x = curX + g_FxGlyphOffset[c - 1].x;
                offsets[count].y = lineY + g_FxGlyphOffset[c - 1].y;
                curX += g_FxGlyphWidth[c - 1] + f->letterSpacing;
            }
            count++;
            if ((g_font_layout_flags & 4) && curX > g_font_wrap_width) {
                for (;;) {
                    u8 ch;
                    text--;
                    ch = *text;
                    if (f->mapping[ch] != 0xFF) {
                        count--;
                    }
                    if (ch == ' ') {
                        *text = '\n';
                        break;
                    }
                }
            }
            break;
        }
    }
done:
    if ((((u32)count << 1) & 1U) != 0U) {
        do { do {
            *(s32 *)text = ((s32 *)text)[0] + ((s32 *)text)[1] + ((s32 *)text)[2] + ((s32 *)text)[3] + ((s32 *)text)[4] + ((s32 *)text)[5] + ((s32 *)text)[6] + ((s32 *)text)[7] + ((s32 *)text)[8] + ((s32 *)text)[9] + ((s32 *)text)[10] + ((s32 *)text)[11];
        } while (0); } while (0);
    }
    l->cols = count;
    l->x = (f32)x;
    l->y = (f32)y;
    if (g_font_layout_flags & 0x12) {
        u32 i = 0;
        while (i < count) {
            s16 end = (s16)i;
            while ((u32)end < count) {
                if ((u32)end++ < count - 1) {
                    if (offsets[end].x <= offsets[end - 1].x) {
                        break;
                    }
                }
            }
            {
                s16 right = offsets[end - 1].x + Font_GetMaterialWidth(font_id, materials[end - 1]);
                s16 k;
                for (k = (s16)i; k < end; k++) {
                    { s32 d = g_font_align_width - right; offsets[k].x += (g_font_layout_flags & 2) ? d / 2 : d; }
                }
            }
            i = (u32)end;
        }
    }
}

static inline FontLayer_u5 *Font_SetText_u5(u16 font_id, char *text, u16 layer_num, s16 x, s16 y) {
    extern Font_u5 *g_Fonts[];
    extern void LayerPool_SetVisible(void *, void *, s32);

    Font_u5 *f = g_Fonts[font_id];
    FontLayer_u5 *l;

    f->visibleMask |= 1u << layer_num;
    f->solidState[layer_num] = f->hasSolidMaterials;
    l = f->layers[layer_num];
    l->positions = f->offsetPool + (u32)f->maxChars * layer_num * 2;
    l->tiles = f->materialPool + (u32)f->maxChars * layer_num;
    Font_Layout(font_id, l, f->maxChars, text, x, y);
    if (f->pool != NULL) {
        LayerPool_SetVisible(f->pool, f->layers[layer_num], l->cols != 0);
    }
    if (f->hasSolidMaterials == 0) {
        l->flags |= 1;
    }
    f->layerOrigin[layer_num][0] = x;
    f->layerOrigin[layer_num][1] = y;
    return f->layers[layer_num];
}

FontFade *FontFade_Create(u16 font_id, char *text, u16 rate, u16 layer, s16 x, s16 y) {
    extern Font_u5 *g_Fonts[];
    extern void *heap_alloc(s32, s32);

    Font_u5 *f = g_Fonts[font_id];
    FontFade *fi;

    Font_SetText_u5(font_id, text, layer, x, y);
    Font_SetText_u5(font_id, text, (u16)(layer + 1), x, y);
    fi = (FontFade *)heap_alloc(0x18, 0);
    fi->front = 0;
    fi->direction = 0;
    fi->alpha = 0.0f;
    fi->font = (u8)font_id;
    fi->layer = (u8)layer;
    fi->x = x;
    fi->y = y;
    fi->rate = rate;
    fi->text = text;
    fi->pool = f->pool;
    FontFade_Update(fi, 1.0f, 0.0f);
    return fi;
}

static inline FontLayer_u6 *Font_SetText_u6(u16 font_id, char *text, u16 layer_num, s16 x, s16 y) {
    extern Font_u6 *g_Fonts[];
    extern void LayerPool_SetVisible(void *, void *, s32);

    Font_u6 *f = g_Fonts[font_id];
    FontLayer_u6 *l;

    f->visibleMask |= 1u << layer_num;
    f->solidState[layer_num] = f->hasSolidMaterials;
    l = f->layers[layer_num];
    l->positions = f->offsetPool + (u32)f->maxChars * layer_num * 2;
    l->tiles = f->materialPool + (u32)f->maxChars * layer_num;
    Font_Layout(font_id, l, f->maxChars, text, x, y);
    if (f->pool != NULL) {
        LayerPool_SetVisible(f->pool, f->layers[layer_num], l->cols != 0);
    }
    if (f->hasSolidMaterials == 0) {
        l->flags |= 1;
    }
    f->layerOrigin[layer_num][0] = x;
    f->layerOrigin[layer_num][1] = y;
    return f->layers[layer_num];
}

u8 FontFade_SetText(FontFade_u6 *fade, char *text) {
    fade->front = (u8)(1 - fade->front);
    Font_SetText_u6(fade->font, text, (u16)(fade->front + fade->layer), fade->x, fade->y);
    Font_SetText_u6(fade->font, fade->text, (u16)(fade->layer + 1 - fade->front), fade->x, fade->y);
    if (fade->direction != 0) {
        fade->alpha = (fade->direction != -1) ? 255.0f : 0.0f;
    }
    fade->direction = (fade->alpha == 255.0f) ? -1 : 1;
    fade->text = text;
    return (u8)(fade->front + fade->layer);
}

void FontFade_Update(void *arg0, f32 arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s8 temp_v1;

    temp_v1 = (*(s8 *)((s8 *)(arg0) + (1)));
    if ((temp_v1 != 0) && ((var_a3 = temp_v1 * (*(u8 *)((s8 *)(arg0) + (0xE))), temp_f2 = (*(f32 *)((s8 *)(arg0) + (4))) + ((f32) var_a3 * arg2 * 30.0f), (*(f32 *)((s8 *)(arg0) + (4))) = temp_f2, (temp_f2 < 0.0f)) || (temp_f2 > 255.0f))) {
        (*(s8 *)((s8 *)(arg0) + (1))) = 0;
        if ((*(f32 *)((s8 *)(arg0) + (4))) < 0.0f) {
            (*(f32 *)((s8 *)(arg0) + (4))) = 0.0f;
        }
        if ((*(f32 *)((s8 *)(arg0) + (4))) > 255.0f) {
            (*(f32 *)((s8 *)(arg0) + (4))) = 255.0f;
        }
    }
    Font_SetLayerAlpha((*(u8 *)((s8 *)(arg0) + 8)), (*(u8 *)((s8 *)(arg0) + 9)), (u8)(u32)(arg1 * (255.0f - (*(f32 *)((s8 *)(arg0) + 4)))));
    Font_SetLayerAlpha((*(u8 *)((s8 *)(arg0) + 8)), (*(u8 *)((s8 *)(arg0) + 9)) + 1, (u8)(u32)(arg1 * (*(f32 *)((s8 *)(arg0) + 4))));
}

static inline FontLayer_u8 *Font_SetText_u8(u16 font_id, char *text, u16 layer_num, s16 x, s16 y) {
    extern Font_u8 *g_Fonts[];
    extern void LayerPool_SetVisible(void *, void *, s32);

    Font_u8 *f = g_Fonts[font_id];
    FontLayer_u8 *l;

    f->visibleMask |= 1u << layer_num;
    f->solidState[layer_num] = f->hasSolidMaterials;
    l = f->layers[layer_num];
    l->positions = f->offsetPool + (u32)f->maxChars * layer_num * 2;
    l->tiles = f->materialPool + (u32)f->maxChars * layer_num;
    Font_Layout(font_id, l, f->maxChars, text, x, y);
    if (f->pool != NULL) {
        LayerPool_SetVisible(f->pool, f->layers[layer_num], l->cols != 0);
    }
    if (f->hasSolidMaterials == 0) {
        l->flags |= 1;
    }
    f->layerOrigin[layer_num][0] = x;
    f->layerOrigin[layer_num][1] = y;
    return f->layers[layer_num];
}

FontGlow *FontGlow_Create(u16 font_id, u8 rate, u16 layer, s16 x, s16 y, u8 alpha, f32 scale) {
    extern Font_u8 *g_Fonts[];
    extern void *heap_alloc(s32, s32);
    extern void ui_layer_list_insert_sorted(void *, void *, s32);
    extern void LayerPool_SetVisible(void *, void *, s32);

    Font_u8 *f = g_Fonts[font_id];
    FontGlow *gl = (FontGlow *)heap_alloc(0x458, 0);
    FontLayer_u8 *asLayer;

    mem_fill_byte_fast(gl, 0, 0x458);
    gl->font = (u8)font_id;
    gl->layer = layer;
    gl->x = x;
    gl->y = y;
    gl->alpha = alpha;
    gl->scale = scale;
    gl->rate = rate;
    gl->pool = f->pool;
    gl->glowLayer = FontGlow_CreateGlowLayer(f->glyphWidth, f->textureHeight);
    gl->glowLayer->rgba[3] = 0;
    asLayer = &gl->header;
    asLayer->scaleX = 1.0f;
    asLayer->scaleY = 1.0f;
    asLayer->flags = 0x12;
    asLayer->cols = 1;
    asLayer->rows = 1;
    if (f->hasSolidMaterials == 0) {
        asLayer->flags |= 1;
    }
    if (f->pool != NULL) {
        ui_layer_list_insert_sorted(f->pool, asLayer, 10);
        ui_layer_list_insert_sorted(f->pool, gl->glowLayer, 10);
        LayerPool_SetVisible(f->pool, asLayer, 0);
        LayerPool_SetVisible(f->pool, gl->glowLayer, 0);
    }
    Font_SetText_u8(gl->font, "", gl->layer, gl->x, gl->y);
    return gl;
}

void FontGlow_Start(TextBox *arg0, s32 arg1, u8 arg2) {
    extern Font_u9 *g_Fonts[];
    extern void LayerPool_SetVisible(s32, FontLayer_u9 *, s32);

    Font_u9 *font;
    FontLayer_u9 *layer;
    s32 font_id;
    s32 layer_id;
    s16 x, y;
    if (arg0->f_0x454 != 0) {
        return;
    }
    font_id = arg0->f_0x3c;
    layer_id = arg0->f_0x3d;
    x = arg0->f_0x40;
    arg0->f_0x30 = 0;
    arg0->f_0x34 = 0;
    arg0->f_0x47 = arg2;
    arg0->f_0x455 = 0;
    font = g_Fonts[font_id];
    y = arg0->f_0x42;
    font->f_0x30 |= 1 << layer_id;
    font->f_0x84[layer_id] = font->f_0x1f;
    {
        void *tmp = font->f_0xec + font->f_0xe8 * layer_id * 4;
        layer = font->layers[layer_id];
        layer->f_0x10 = tmp;
    }
    layer->f_0xc = font->f_0xf0 + font->f_0xe8 * layer_id * 2;
    Font_Layout(font_id, layer, font->f_0xe8, arg1, x, y);
    if (font->f_0xf4 != 0) {
        LayerPool_SetVisible(font->f_0xf4, font->layers[layer_id], layer->f_0x8 != 0);
    }
    if (font->f_0x1f == 0) {
        layer->f_0x14 |= 1;
    }
    font->pos[layer_id].x = x;
    font->pos[layer_id].y = y;
    {
        FontLayer_u9 *layer2 = g_Fonts[arg0->f_0x3c]->layers[arg0->f_0x3d];
        LayerPool_SetVisible(arg0->f_0x450, layer2, 0);
        arg0->f_0x44 = layer2->f_0x8;
        arg0->f_0x456 = 1;
    }
}

u8 FontGlow_Update(FontGlow_u10 *g, f32 dt) {
    extern void LayerPool_SetVisible(void *, FontLayer_u10 *, u8);
    extern Font_u10 *g_Fonts[];

    u8 event = 0;
    FontLayer_u10 *glow = g->glowLayer;
    FontLayer_u10 *hdr;
    FontLayer_u10 *text;
    Font_u10 *f;
    f32 scale;
    f32 offX;
    f32 offY;
    f32 v;
    u8 ch;
    u16 count;
    u16 i;

    if (g->erasing != 0) {
        u16 firstY;

        if (g->timer == 0.0f) {
            event = 3;
        }
        g->timer += dt;
        if (!(g->timer > 0.05f)) {
            goto done;
        }
        g->timer = 0.0f;
        text = g_Fonts[g->font]->layers[g->layer];
        firstY = (u16)text->positions[1];
        i = 0;
        if (event != 3) {
            event = 4;
        }
        while (text->positions[i * 2 + 1] == firstY) {
            i++;
            if (text->cols == i) {
                g->erasing = 0;
                if (g->pool != NULL) {
                    LayerPool_SetVisible(g->pool, g_Fonts[g->font]->layers[g->layer], 0);
                    LayerPool_SetVisible(g->pool, glow, 0);
                    LayerPool_SetVisible(g->pool, &g->header, 0);
                }
                return 5;
            }
        }
        text->tiles += i;
        text->positions += i * 2;
        text->cols -= i;
        firstY = (u16)text->positions[1];

        for (i = 0; text->positions[i * 2 + 1] == firstY; i++) {
            if (text->cols == i) {
                return event;
            }
        }
        count = i;
        hdr = &g->header;
    } else {
        if (g->started == 0) {
            goto done;
        }
        text = g_Fonts[g->font]->layers[g->layer];
        if (g->timer == 0.0f) {
            event = 1;
        }
        g->timer += dt;
        g->shown = (u16)(u32)(g->timer * (f32)g->rate);
        if (g->shown == 0) {
            g->shown = 1;
        }
        if ((s32)g->shown > (s32)g->total) {
            g->shown = (u16)g->total;
        }
        text->cols = g->shown;
        count = text->cols;
        hdr = &g->header;
        if (count > g->GlowLen) {
            count = g->GlowLen;
        }
    }

    f = g_Fonts[g->font];
    scale = g->scale;
    offX = ((f32)f->glyphWidth * (scale - 1.0f)) / (2.0f * scale);
    offY = ((f32)f->textureHeight * (scale - 1.0f)) / (2.0f * scale);

    for (i = 0; i < count; i++) {
        if (g->erasing == 0) {
            g->glowOffsets[i][0] = (s16)(((f32)text->positions[((text->cols - count) + i) * 2] - offX) / g->scale + 0.5f);
            g->glowOffsets[i][1] = (s16)(((f32)text->positions[((text->cols - count) + i) * 2 + 1] - offY) / g->scale + 0.5f);
        } else {
            g->glowOffsets[i][0] = (s16)(((f32)text->positions[i * 2] - offX) / g->scale + 0.5f);
            g->glowOffsets[i][1] = (s16)(((f32)text->positions[i * 2 + 1] - offY) / g->scale + 0.5f);
        }
    }

    hdr->positions = &g->glowOffsets[0][0];
    hdr->cols = count;
    hdr->tiles = (g->erasing != 0) ? text->tiles : text->tiles + (text->cols - count);
    hdr->x = text->x;
    hdr->y = text->y;

    v = (f32)text->rgba[0] * 1.2f;
    ch = 255;
    if (!(v > 255.0f)) {
        ch = (u8)v;
    }
    hdr->rgba[0] = ch;
    v = (f32)text->rgba[1] * 1.2f;
    ch = 255;
    if (!(v > 255.0f)) {
        ch = (u8)v;
    }
    hdr->rgba[1] = ch;
    v = (f32)text->rgba[2] * 1.2f;
    ch = 255;
    if (!(v > 255.0f)) {
        ch = (u8)v;
    }
    hdr->rgba[2] = ch;
    hdr->rgba[3] = g->alpha;
    hdr->scaleX = g->scale;
    hdr->scaleY = g->scale;

    glow->x = text->x + (f32)text->positions[text->cols * 2 - 2];
    glow->y = text->y + (f32)text->positions[text->cols * 2 - 1];
    v = (f32)text->rgba[0] * 1.8f;
    ch = 255;
    if (!(v > 255.0f)) {
        ch = (u8)v;
    }
    glow->rgba[0] = ch;
    v = (f32)text->rgba[1] * 1.8f;
    ch = 255;
    if (!(v > 255.0f)) {
        ch = (u8)v;
    }
    glow->rgba[1] = ch;
    v = (f32)text->rgba[2] * 1.8f;
    ch = 255;
    if (!(v > 255.0f)) {
        ch = (u8)v;
    }
    glow->rgba[2] = ch;
    glow->rgba[3] = (g->erasing != 0) ? 0 : 0x80;

    if (g->pool != NULL) {
        LayerPool_SetVisible(g->pool, glow, glow->rgba[3] != 0);
        LayerPool_SetVisible(g->pool, &g->header, hdr->cols != 0);
        LayerPool_SetVisible(g->pool, text, g->shown != 0);
    }

    if (g->erasing == 0 && (s32)g->shown == (s32)g->total) {
        if (g->pool != NULL) {
            LayerPool_SetVisible(g->pool, glow, 0);
        }
        if (g->endReported == 0) {
            g->endReported = 1;
            event = 2;
        }
        if (g->GlowLen > 0) {
            g->trailTimer += dt;
            if (g->trailTimer > 0.033333335f) {
                g->trailTimer = 0.0f;
                g->GlowLen--;
            }
        } else {
            g->started = 0;
        }
    }
done:
    return event;
}

GlowLayer *FontGlow_CreateGlowLayer(s16 xsize, s16 ysize) {
    extern void *heap_alloc(s32, s32);
    extern u16 hal_MaterialCreateAuto(HalMaterial_u11 *, HalTexInfo_u11 *, s32);

    HalMaterial_u11 mat = { 1, 0, 1.0f, 1.0f, 0, 0, "ZA_fnt" };
    HalTexInfo_u11 tex_info = { { NULL }, "ZA_fnt", 0, 0, 1, { 0, 0 }, 5, 0 };
    GlowLayer *b;
    b = heap_alloc(sizeof(GlowLayer), 0);
    mem_fill_byte_fast(b, 0, sizeof(GlowLayer));
    tex_info.width = xsize;
    tex_info.height = ysize;
    tex_info.mip[0] = heap_alloc(xsize * ysize, 0);
    mem_fill_byte_fast(tex_info.mip[0], 0xFF, xsize * ysize);
    b->matID = hal_MaterialCreateAuto(&mat, &tex_info, 0);
    heap_free(tex_info.mip[0]);
    b->prev = b->next = NULL;
    b->rows = b->cols = 1;
    b->x = b->y = 0.0f;
    b->scaleX = b->scaleY = 1.0f;
    b->fog = 0.0f;
    b->flags = 3;
    b->tiles = &b->matID;
    b->positions = NULL;
    b->rgba[0] = b->rgba[1] = b->rgba[2] = b->rgba[3] = 0xFF;
    return b;
}

s16 Font_GetMaterialWidth(u16 arg0, u16 arg1) {
    extern Font_800797dc *g_Fonts[];

    Font_800797dc *f = g_Fonts[arg0];
    u16 i, j;
    for (i = 0; i < f->count; i++) {
        if (f->mat1[i] == arg1 || f->mat2[i] == arg1) {
            if (f->isFixed != 0) {
                return f->fixedWidth;
            }
            return f->widths[i];
        }
    }
    for (j = 0; j < 6; j++) {
        if (FONTS_FX_MatIDs_ALPHA[j] == arg1) {
            return g_FxGlyphWidth[j];
        }
    }
    return 0;
}

void Font_InitAll(void) {
    extern Font_800798cc *g_Fonts[];
    extern u16 g_font_align_width;

    u32 i, j;
    for (i = 0; i < 12; i++) {
        Font_800798cc *f = g_Fonts[i];
        f->unk20 = 0;
        f->unk24 = 0;
        f->unk28 = 0;
        f->unk2C = 0;
        f->unk30 = 0;
        for (j = 0; j < 20; j++) {
            f->unk34[j] = 0;
            f->unk84[j] = 0;
        }
        f->unkF8 = i + 'A';
        f->unkEC = 0;
        f->unkF0 = 0;
        f->unkF4 = 0;
        f->unkFC = 0;
    }
    g_font_layout_flags = 1;
    g_font_align_width = 0x140;
    g_font_wrap_width = 0x140;
}

void Font_Detach(u32 arg0) {
    extern s32 g_Fonts[];

    s32 temp_v0;

    temp_v0 = g_Fonts[arg0 & 0xFFFF];
    (*(s32 *)((s8 *)(temp_v0) + 0x28)) = 0;
    (*(s32 *)((s8 *)(temp_v0) + 0x24)) = 0;
    (*(s32 *)((s8 *)(temp_v0) + 0x20)) = 0;
    (*(s32 *)((s8 *)(temp_v0) + 0x30)) = 0;
}

s32 Font_GetCharMap(u32 arg0) {
    extern s32 g_Fonts[];

    return (*(s32 *)((s8 *)(g_Fonts[arg0 & 0xFF]) + 0x20));
}

void *Font_GetLayer(u32 arg0, u16 arg1) {
    extern Font_800799b0 *g_Fonts[];

    return g_Fonts[arg0 & 0xFFFF]->layers[arg1];
}

void Font_AddLayersToPool(u32 arg0, u8 arg1) {
    extern void ui_layer_list_insert_sorted(void *, void *, u8);
    extern Font_800799e0 *g_Fonts[];

    Font_800799e0 *f = g_Fonts[arg0 & 0xFFFF];
    u32 i;
    if (f->pool != NULL) {
        for (i = 0; i < f->count; i++) {
            ui_layer_list_insert_sorted(f->pool, f->layers[i], arg1);
        }
    }
}

TextObj_80079a70 *Font_SetText(u16 arg0, char *arg1, u16 arg2, s16 arg3, s16 arg4) {
    extern void LayerPool_SetVisible(void *, void *, s32);
    extern Font_80079a70 *g_Fonts[];

    Font_80079a70 *f = g_Fonts[arg0];
    TextObj_80079a70 *o;
    f->mask |= 1 << arg2;
    f->pad84[arg2] = f->f1F;
    o = f->objs[arg2];
    o->verts = f->vertBuf + f->maxChars * arg2;
    o->idx = f->idxBuf + f->maxChars * arg2;
    Font_Layout(arg0, o, f->maxChars, arg1, arg3, arg4);
    if (f->layer != NULL) {
        LayerPool_SetVisible(f->layer, f->objs[arg2], o->count != 0);
    }
    if (f->f1F == 0) {
        o->flags |= 1;
    }
    f->pos[arg2][0] = arg3;
    f->pos[arg2][1] = arg4;
    return f->objs[arg2];
}

void Font_SetLayoutMode(u8 arg0, u16 arg1, s16 arg2) {
    extern u16 g_font_align_width;

    g_font_layout_flags = arg0;
    g_font_align_width = arg1;
    g_font_wrap_width = arg2;
}

void Font_SetLineOffsetFn(s32 arg0) {
    extern s32 g_FontLineOffsetFn;

    g_FontLineOffsetFn = arg0;
}

void Font_SetLayerColour(u32 arg0, u16 arg1, u8 *arg2) {
    extern Font_80079bc8 *g_Fonts[];

    u8 *temp_v1 = (u8 *)g_Fonts[arg0 & 0xFFFF]->layers[arg1];
    temp_v1[0x2C] = arg2[0];
    temp_v1[0x2D] = arg2[1];
    temp_v1[0x2E] = arg2[2];
}

void Font_SetTabStops(u32 arg0, s32 arg1, u8 arg2) {
    extern s32 g_Fonts[];

    s32 temp_v0;

    temp_v0 = g_Fonts[arg0 & 0xFFFF];
    (*(s32 *)((s8 *)(temp_v0) + 0xFC)) = arg1;
    (*(s16 *)((s8 *)(temp_v0) + 0x100)) = (s16) arg2;
}

void Font_ClearTabStops(u32 arg0) {
    extern s32 g_Fonts[];

    s32 temp_v0;

    temp_v0 = g_Fonts[arg0 & 0xFFFF];
    (*(s32 *)((s8 *)(temp_v0) + 0xFC)) = 0;
    (*(s16 *)((s8 *)(temp_v0) + 0x100)) = 0;
}

s32 FontFade_IsBusy(void *arg0) {
    return (*(s8 *)((s8 *)(arg0) + (1))) != 0;
}

s32 FontFade_GetFront(Arg_80079c64 *arg0) {
    extern Font_80079c64 *g_Fonts[];

    return g_Fonts[arg0->f8]->layers[arg0->f0 + arg0->f9];
}

s32 FontFade_GetBack(Arg_80079c9c *arg0) {
    extern Font_80079c9c *g_Fonts[];

    s32 a = arg0->f0 - 1;
    u16 idx = arg0->f9 - a;
    return g_Fonts[arg0->f8]->layers[idx];
}

s32 FontGlow_NoOp(s32 arg0) {
    return arg0;
}

s32 FontGlow_GetGlowLayer(void *arg0) {
    return (*(s32 *)((s8 *)(arg0) + (0x44C)));
}

void FontGlow_StartErase(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x454))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x456))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x454))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = 0;
    }
}

s32 FontGlow_IsIdle(void *arg0) {
    return ((*(s32 *)((s8 *)(arg0) + (0x454))) & 0xFF00FF00) == 0;
}

u16 Font_GetSolidMaterial(u16 arg0, u8 arg1) {
    extern FontData *g_Fonts[];

    FontData *f = g_Fonts[arg0];
    u16 i;
    for (i = 0; i < f->count; i++) {
        if (f->chars[i] == arg1) {
            return f->glyphs[i];
        }
    }
    return 0xFFFF;
}

u16 Font_GetAlphaMaterial(u16 arg0, u8 arg1) {
    extern FontData_u32 *g_Fonts[];

    FontData_u32 *f = g_Fonts[arg0];
    u16 i;
    for (i = 0; i < 6; i++) {
        if (arg1 == (u8)(i + 1)) {
            return FONTS_FX_MatIDs_SOLID[i];
        }
    }
    for (i = 0; i < f->count; i++) {
        if (f->chars[i] == arg1) {
            return f->glyphs_24[i];
        }
    }
    return 0xFFFF;
}

u8 Font_GetCharWidth(u16 arg0, u8 arg1) {
    extern FontData *g_Fonts[];

    FontData *f = g_Fonts[arg0];
    u16 i;
    for (i = 0; i < f->count; i++) {
        if (f->chars[i] == arg1) {
            return f->widths[i];
        }
    }
    return 0;
}

s16 Font_GetHeight(u32 arg0) {
    extern s32 g_Fonts[];

    return (*(s16 *)((s8 *)(g_Fonts[arg0 & 0xFFFF]) + 6));
}

s16 Font_GetLayerHeight(u32 arg0, u16 arg1) {
    extern Font_80079eec *g_Fonts[];

    Font_80079eec *temp_a2 = g_Fonts[arg0 & 0xFFFF];
    void *temp_a1 = temp_a2->layers[arg1];
    void *temp_a0 = *(void **)((s8 *)temp_a1 + 0x10);
    return (s16)(s32)((f32)(s16)(temp_a2->unk6 + (*(u16 *)((s8 *)temp_a0 + (*(u16 *)((s8 *)temp_a1 + 8)) * 4 - 2) - *(u16 *)((s8 *)temp_a0 + 2))) * (*(f32 *)((s8 *)temp_a1 + 0x28)));
}

s16 Font_GetLineAdvance(u32 arg0) {
    extern s32 g_Fonts[];

    s32 temp_v1;

    temp_v1 = g_Fonts[arg0 & 0xFFFF];
    return (s16) ((*(u16 *)((s8 *)(temp_v1) + 4)) + (*(u16 *)((s8 *)(temp_v1) + 0xA)));
}

void Font_UseSolidMaterials(u32 arg0, u8 arg1) {
    extern s32 g_Fonts[];

    (*(s8 *)((s8 *)(g_Fonts[arg0 & 0xFFFF]) + 0x102)) = (s8) (arg1 == 0);
}

s16 Font_GetLineOffset(s16 arg0) {
    extern s16 (*g_FontLineOffsetFn)(s16);

    s16 res;
    if (g_font_layout_flags & 8) {
        res = g_FontLineOffsetFn(arg0);
    } else {
        res = 0;
    }
    return res;
}
