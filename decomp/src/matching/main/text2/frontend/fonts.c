/* Merged Pure-C TU: main/text2/frontend/fonts (39 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 flags;
    u16 pad02;
    f32 scaleU;
    f32 scaleV;
    u32 texHandle;
    u32 palHandle;
    char name[16];
} HalMaterial;
typedef struct {
    F5_PTR_CELL(u8) mip[9];
    F5_PTR_CELL(char) name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad2D;
    s16 flags;
    u8 colorKey[4];
} HalTexInfo;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    s16 rows;
    s16 cols;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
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
    F5_PTR_CELL(u8) charList;
    F5_PTR_CELL(char) fileName;
    u8 monospace;
    u8 pad15[3];
    F5_PTR_CELL(u8) widthTable;
    s8 spaceExtra;
    u8 numMips;
    u8 hasAlpha;
    u8 hasSolid;
    F5_PTR_CELL(u8) mapping;
    F5_PTR_CELL(u16) matAlpha;
    F5_PTR_CELL(u16) matSolid;
    u16 maxLayers;
    u16 pad2E;
    u32 visibleMask;
    F5_PTR_CELL(FontLayer) layers[20];
    u8 solidState[20];
    u8 pad98[0x50];
    u16 maxChars;
    u16 padEA;
    F5_PTR_CELL(s16) offsetPool;
    F5_PTR_CELL(u16) matPool;
    F5_PTR_CELL(void) pool;
    u8 idChar;
    u8 padF9[3];
    F5_PTR_CELL(s16) tabStops;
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
} HalMaterialDef;
typedef struct {
    F5_PTR_CELL(void) mip[9];
    F5_PTR_CELL(char) name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad_2d;
    u16 flags;
    u8 colourKey[3];
    u8 pad_33;
} HalFxTexInfo;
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
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(void) positions;
    s32 flags;
    u8 pad_18[0x14];
    u8 rgba[4];
} FontAlphaLayer;
typedef struct {
    u16 numGlyphs;
    u8 pad_2[0x1c];
    u8 hasAlpha;
    u8 hasSolid;
    u8 pad_20[4];
    F5_PTR_CELL(u16) matAlpha;
    F5_PTR_CELL(u16) matSolid;
    u8 pad_2c[4];
    u32 visibleMask;
    F5_PTR_CELL(FontAlphaLayer) layers[20];
    u8 solidState[20];
    u8 pad_98[0x5c];
    F5_PTR_CELL(void) pool;
} FontAlphaInfo;
typedef struct {
    u8 pad_0[8];
    u16 cols;
    u8 pad_a[2];
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
    u8 pad_14[4];
    f32 x;
    f32 y;
    u8 pad_20[4];
    f32 scaleX;
    f32 scaleY;
} FontCentreLayer;
typedef struct {
    u8 pad_0[6];
    u16 textureHeight;
    u8 pad_8[0x2c];
    F5_PTR_CELL(FontCentreLayer) layers[20];
    u8 pad_84[0x14];
    struct { s16 x; s16 y; } pos[20];
} FontCentreInfo;
typedef struct {
    s16 x;
    s16 y;
} Offset2;
typedef struct {
    u8 pad00[0x08];
    u16 cols;
    u16 pad0A;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(Offset2) positions;
    u32 pad14;
    f32 x;
    f32 y;
} FontLayoutLayer;
typedef struct {
    u16 numGlyphs;
    u16 glyphWidth;
    u16 glyphHeight;
    u16 textureHeight;
    s16 letterSpacing;
    u16 lineSpacing;
    F5_PTR_CELL(u8) charList;
    F5_PTR_CELL(char) fileName;
    u8 monospace;
    u8 pad15[3];
    F5_PTR_CELL(u8) widthTable;
    s8 spaceExtra;
    u8 pad1D[3];
    F5_PTR_CELL(u8) mapping;
    F5_PTR_CELL(u16) matAlpha;
    F5_PTR_CELL(u16) matSolid;
    u8 pad2C[0xD0];
    F5_PTR_CELL(s16) tabStops;
    s16 numTabStops;
    u8 useSolid;
} FontLayoutInfo;
typedef struct {
    u8 pad_0x00[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
    u8 pad_0x30[8];
} FontTextLayer;
typedef struct {
    u16 pad_0x00;
    s16 glyphWidth;
    u16 pad_0x04;
    s16 textureHeight;
    u8 pad_0x08[0x17];
    u8 hasSolidMaterials;
    u8 pad_0x20[0x10];
    u32 visibleMask;
    F5_PTR_CELL(FontTextLayer) layers[20];
    u8 solidState[20];
    s16 layerOrigin[20][2];
    u16 maxChars;
    u16 pad_0xea;
    F5_PTR_CELL(s16) offsetPool;
    F5_PTR_CELL(u16) materialPool;
    F5_PTR_CELL(void) pool;
} FontTextInfo;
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
    F5_PTR_CELL(char) text;
    F5_PTR_CELL(void) pool;
} FontFade;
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
    F5_PTR_CELL(char) text;
    F5_PTR_CELL(void) pool;
} FontFadeState;
typedef struct {
    FontTextLayer header;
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
    F5_PTR_CELL(FontTextLayer) glowLayer;
    F5_PTR_CELL(void) pool;
    u8 pad_0x454[4];
} FontGlow;
typedef struct {
    u8 pad_0[8];
    u16 cols;
    u8 pad_a[2];
    F5_PTR_CELL(void) tiles;
    F5_PTR_CELL(void) positions;
    s32 flags;
} FontStartLayer;
typedef struct {
    u8 pad_0[0x1f];
    u8 hasSolid;
    u8 pad_20[0x10];
    s32 visibleMask;
    F5_PTR_CELL(FontStartLayer) layers[20];
    u8 solidState[20];
    struct { s16 x; s16 y; } pos[20];
    u16 maxChars;
    u8 pad_ea[2];
    F5_PTR_CELL(u8) offsetPool;
    F5_PTR_CELL(u8) materialPool;
    s32 pool;
} FontStartInfo;
typedef struct {
    u8 pad_0[0x30];
    s32 timerBits;
    s32 trailTimerBits;
    u8 pad_38[4];
    u8 font;
    u8 layer;
    u8 pad_3e[2];
    s16 x;
    s16 y;
    u16 total;
    u8 pad_46;
    u8 glowLen;
    u8 pad_48[0x408];
    s32 pool;
    u8 erasing;
    u8 endReported;
    u8 started;
} TextBox;
typedef struct {
    u8 pad_0[0x8];
    u16 cols;
    u8 pad_A[0x2];
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
    u8 pad_14[0x4];
    f32 x;
    f32 y;
    u8 pad_20[0x4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontGlowHeader;
typedef struct {
    u16 pad_0;
    u16 glyphWidth;
    u16 pad_4;
    u16 textureHeight;
    u8 pad_8[0x2C];
    F5_PTR_CELL(FontGlowHeader) layers[1];
} FontGlowFont;
typedef struct {
    FontGlowHeader header;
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
    F5_PTR_CELL(FontGlowHeader) glowLayer;
    F5_PTR_CELL(void) pool;
    u8 erasing;
    u8 endReported;
    u8 started;
} FontGlowState;
typedef struct {
    F5_PTR_CELL(void) mip[9];
    F5_PTR_CELL(const char) name;
    s16 width;
    s16 height;
    u8 mipCount;
    u8 pad_2d;
    u16 flags;
    s32 pad_30;
} HalGlowTexInfo;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    s16 rows;
    s16 cols;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(void) positions;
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
    F5_PTR_CELL(u8) widths;
    u8 pad1C[8];
    F5_PTR_CELL(u16) mat1;
    F5_PTR_CELL(u16) mat2;
} FontWidthInfo;
typedef struct {
    u8 pad0[0x20];
    s32 mapping;
    s32 matAlpha;
    s32 matSolid;
    s16 maxLayers;
    s32 visibleMask;
    s32 layers[20];
    u8 solidState[20];
    u8 pad98[0x54];
    s32 offsetPool;
    s32 matPool;
    s32 pool;
    s8 idChar;
    s32 tabStops;
} FontInitInfo;
typedef struct { u8 pad[0x34]; F5_PTR_CELL(void) layers[20]; } FontLayersRef;
typedef struct { u8 pad0[0x2C]; u16 count; u8 pad2E[6]; F5_PTR_CELL(void) layers[20]; u8 pad84[0x70]; F5_PTR_CELL(void) pool; } FontPoolInfo;
typedef struct {
    u8 pad0[8];
    u16 count;
    u16 padA;
    F5_PTR_CELL(u16) idx;
    F5_PTR_CELL(u32) verts;
    u32 flags;
} FontSetTextLayer;
typedef struct {
    u8 pad0[0x1F];
    u8 hasSolid;
    u8 pad20[0x10];
    u32 mask;
    F5_PTR_CELL(FontSetTextLayer) objs[20];
    u8 solidState[0x14];
    s16 pos[20][2];
    u16 maxChars;
    u16 padEA;
    F5_PTR_CELL(u32) vertBuf;
    F5_PTR_CELL(u16) idxBuf;
    F5_PTR_CELL(void) layer;
} FontSetTextInfo;
typedef struct { u8 pad[0x34]; s32 layers[20]; } FontFadeLayers;
typedef struct { u8 front; u8 pad[7]; u8 font; u8 layer; } FontFadeArg;
typedef struct {
    u16 count;
    u8 pad_2[0xa];
    F5_PTR_CELL(u8) chars;
    u8 pad_10[0x8];
    F5_PTR_CELL(u8) widths;
    u8 pad_1c[0xc];
    F5_PTR_CELL(u16) glyphs;
} FontData;
typedef struct {
    u16 count;
    u8 pad_2[0xa];
    F5_PTR_CELL(u8) chars;
    u8 pad_10[0x14];
    F5_PTR_CELL(u16) glyphs_24;
} FontAlphaMatInfo;
typedef struct {
    u8 pad_0[0x30];
    s32 timerBits;
    u8 pad_34[0x418];
    F5_PTR_CELL(void) glowLayer;
    F5_PTR_CELL(void) pool;
    union {
        struct {
            u8 erasing;
            u8 endReported;
            u8 started;
            u8 pad_457;
        } b;
        u32 word;
    } status;
} FontGlowCtrl;
typedef struct { u8 pad[6]; u16 textureHeight; u8 pad2[0x2C]; F5_PTR_CELL(FontCentreLayer) layers[20]; } FontHeightInfo;

extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern const HalMaterialDef k_font_default_material;
extern char k_str_font_placeholder[];
extern F5_PTR_CELL(char) s_fxBitmapNames[];
extern u16 FONTS_FX_MatIDs_ALPHA[];
extern u16 FONTS_FX_MatIDs_SOLID[];
extern s8 g_FxGlyphWidth[];
extern Offset2 g_FxGlyphOffset[];
extern u8 g_font_layout_flags;
extern s16 g_font_wrap_width;
extern s16 g_font_align_width;
extern F5_PTR_CELL(Font) g_Fonts[];
typedef s16 (*FontLineOffsetCb)(s16);
extern F5_FPTR_CELL(FontLineOffsetCb) g_FontLineOffsetFn;

extern void *heap_alloc(u32, u16);
extern void heap_free(void *);
extern u16 hal_MaterialCreateAuto(void *, void *, u8);
extern void LayerPool_SetVisible(void *, void *, s8);
extern void ui_layer_list_insert_sorted(void *, void *, u8);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void c_memcpy(void *, void *, u32);
extern s32 sprintf(char *, const char *, ...);
extern HalImage *asset_load_file(char *);
void FontFade_Update(FontFade *fade, f32 masterAlpha, f32 dt);
GlowLayer *FontGlow_CreateGlowLayer(s16 xsize, s16 ysize);
s16 Font_GetMaterialWidth(u16 font_id, u16 mat_id);
void *Font_GetLayer(u32 font_id, u16 layer_id);
s16 Font_GetLineOffset(s16 line_y);

static inline void build_char_map(u8 font_id) {
    Font *f = F5_PTR_GET(g_Fonts[font_id], Font);
    u32 c;

    F5_PTR_SET(f->mapping, u8, (u8 *)heap_alloc(0x100, 0));
    for (c = 0; c < 0x100; c++) {
        u8 val = 0xFF;
        if (c >= 1 && c <= 6) {
            val = 0;
        } else {
            u32 g;
            for (g = 0; g < f->numGlyphs; g++) {
                if (F5_PTR_GET(f->charList, u8)[g] == c) {
                    val = g;
                    break;
                }
            }
        }
        F5_PTR_GET(f->mapping, u8)[c] = val;
    }
}

void Font_Load(void *pool, u16 font_id, u16 num_layers, u16 maxChars) {
    char name[64];
    u8 mipmap_level = 0;
    HalMaterial mat = { 1, 0, 1.0f, 1.0f, 0, 0, "___" };
#ifdef PC_PORT
    HalTexInfo tex = { { 0 }, 0, 0, 0, 1, 0, 4, { 0, 0, 0, 0 } };
#else
    HalTexInfo tex = { { NULL }, "___", 0, 0, 1, 0, 4, { 0, 0, 0, 0 } };
#endif
    u8 *fontMem[8];
    char suffix[8];
    Font *f;
    u32 i;

#ifdef PC_PORT
    /* On N64, string literals live in writable RDRAM; on PC (Win64/ELF),
     * "___" is in read-only .rdata/.rodata and faults when tex.name[0..2]
     * is mutated below. Use writable .data (<4 GiB) for F5_PTR_SET safety. */
    static char s_pc_font_tex_name[8] = "___";
    F5_PTR_SET(tex.name, char, s_pc_font_tex_name);
#endif
    f = F5_PTR_GET(g_Fonts[font_id], Font);
    build_char_map((u8)font_id);
    F5_PTR_SET(f->matSolid, u16, (u16 *)heap_alloc(f->numGlyphs * 2, 0));
    F5_PTR_SET(f->matAlpha, u16, (u16 *)heap_alloc(f->numGlyphs * 2, 0));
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
        sprintf(name, "fonts/%s%s", F5_PTR_GET(f->fileName, char), suffix);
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
    F5_PTR_GET(tex.name, char)[0] = f->idChar;
    mat.name[0] = f->idChar;
    for (i = 0; i < f->numGlyphs; i++) {
        u32 lvl;
        mat.name[1] = F5_PTR_GET(f->charList, u8)[i];
        F5_PTR_GET(tex.name, char)[1] = F5_PTR_GET(f->charList, u8)[i];
        for (lvl = 0; lvl < mipmap_level; lvl++) {
            u32 div = 1 << lvl;
            F5_PTR_SET(tex.mip[lvl], u8, fontMem[lvl] + 12 + ((((f->glyphWidth / div) + 1) >> 1) * f->glyphHeight / div) * i);
        }
        if (mipmap_level == 1 && font_id != 3) {
            u16 w = F5_PTR_GET(f->widthTable, u8)[i];
            u16 row;
            if (font_id == 0 || font_id == 5) {
                w += 3;
                if (w > f->glyphWidth) {
                    w = f->glyphWidth;
                }
            }
            w = (w + 1) & 0xFFFE;
            for (row = 0; row < f->textureHeight; row++) {
                c_memcpy(F5_PTR_GET(tex.mip[0], u8) + (s32)(row * w) / 2, F5_PTR_GET(tex.mip[0], u8) + (s32)(row * f->glyphWidth) / 2, (u16)(w >> 1));
            }
            tex.width = w;
        } else {
            tex.width = f->glyphWidth;
        }
        tex.mipCount = mipmap_level;
        if (f->hasSolid == 1) {
            mat.name[2] = 'S';
            F5_PTR_GET(tex.name, char)[2] = 'S';
            tex.flags = 0x4004;
            F5_PTR_GET(f->matSolid, u16)[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        } else {
            F5_PTR_GET(f->matSolid, u16)[i] = 0xFFFF;
        }
        if (f->hasAlpha == 1) {
            mat.name[2] = 'A';
            F5_PTR_GET(tex.name, char)[2] = 'A';
            tex.flags = 0x2004;
            F5_PTR_GET(f->matAlpha, u16)[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        } else {
            F5_PTR_GET(f->matAlpha, u16)[i] = 0xFFFF;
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
        F5_PTR_SET(f->layers[i], FontLayer, NULL);
    }
    for (i = 0; i < num_layers; i++) {
        F5_PTR_SET(f->layers[i], FontLayer, (FontLayer *)heap_alloc(0x30, 0));
    }
    for (i = 0; i < num_layers; i++) {
        FontLayer *l = F5_PTR_GET(f->layers[i], FontLayer);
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
    F5_PTR_SET(f->pool, void, pool);
    F5_PTR_SET(f->tabStops, s16, NULL);
    f->maxChars = maxChars;
    F5_PTR_SET(f->offsetPool, s16, (s16 *)heap_alloc((u32)maxChars * 4 * num_layers, 0));
    F5_PTR_SET(f->matPool, u16, (u16 *)heap_alloc((u32)maxChars * 2 * num_layers, 0));
    f->useSolid = f->hasSolid;
}

void terrain_tex_cache_init(u8 skipSolid) {
    char path[64];
    HalMaterialDef mat = k_font_default_material;
    HalFxTexInfo tex;
    u32 i;

    mem_fill_byte_fast(&tex, 0, sizeof(HalFxTexInfo));
    F5_PTR_SET(tex.name, char, k_str_font_placeholder);
    tex.mipCount = 1;
    for (i = 0; i < 6; i++) {
        HalImage *img;
        sprintf(path, "fonts/%s", F5_PTR_GET(s_fxBitmapNames[i], char));
        img = asset_load_file(path);
        tex.colourKey[0] = img->colourKey[0];
        tex.colourKey[1] = img->colourKey[1];
        tex.colourKey[2] = img->colourKey[2];
        tex.width = img->width;
        tex.height = img->height;
        F5_PTR_GET(tex.name, char)[0] = 'X';
        F5_PTR_GET(tex.name, char)[1] = '0' + i;
        mat.name[0] = 'X';
        mat.name[1] = '0' + i;
        F5_PTR_SET(tex.mip[0], void, img->data);
        mat.name[2] = 'A';
        F5_PTR_GET(tex.name, char)[2] = 'A';
        tex.flags = 0x8002;
        FONTS_FX_MatIDs_SOLID[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        if (skipSolid == 0) {
            mat.name[2] = 'S';
            F5_PTR_GET(tex.name, char)[2] = 'S';
            tex.flags = 0x4002;
            FONTS_FX_MatIDs_ALPHA[i] = hal_MaterialCreateAuto(&mat, &tex, 0);
        } else {
            FONTS_FX_MatIDs_ALPHA[i] = FONTS_FX_MatIDs_SOLID[i];
        }
        heap_free(img);
    }
}

void Font_SetLayerAlpha(u16 font_id, u16 layer, u8 alpha) {
    FontAlphaInfo *f = (FontAlphaInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    FontAlphaLayer *l;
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
                    if (F5_PTR_GET(l->tiles, u16)[i] == F5_PTR_GET(f->matAlpha, u16)[j]) {
                        F5_PTR_GET(l->tiles, u16)[i] = F5_PTR_GET(f->matSolid, u16)[j];
                        break;
                    }
                }
                for (j = 0; j < 6; j++) {
                    if (F5_PTR_GET(l->tiles, u16)[i] == FONTS_FX_MatIDs_SOLID[j]) {
                        F5_PTR_GET(l->tiles, u16)[i] = FONTS_FX_MatIDs_ALPHA[j];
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
                    if (F5_PTR_GET(l->tiles, u16)[i] == F5_PTR_GET(f->matSolid, u16)[j]) {
                        F5_PTR_GET(l->tiles, u16)[i] = F5_PTR_GET(f->matAlpha, u16)[j];
                        break;
                    }
                }
                for (j = 0; j < 6; j++) {
                    if (F5_PTR_GET(l->tiles, u16)[i] == FONTS_FX_MatIDs_ALPHA[j]) {
                        F5_PTR_GET(l->tiles, u16)[i] = FONTS_FX_MatIDs_SOLID[j];
                        break;
                    }
                }
            }
            f->solidState[layer] = 0;
        }
        l->flags |= 1;
    }
    l->rgba[3] = alpha;
    if (F5_PTR_GET(f->pool, void) != NULL) {
        LayerPool_SetVisible(F5_PTR_GET(f->pool, void), l, (alpha != 0 && l->cols != 0));
    }
}

f32 Font_CentreLayer(u16 font_id, u16 layer_id, f32 scale) {
    FontCentreInfo *f = (FontCentreInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    FontCentreLayer *l = F5_PTR_GET(f->layers[layer_id], FontCentreLayer);
    s16 minX = 10000;
    s16 maxX = -10000;
    s16 i;
    f32 dx, dy;
    for (i = 0; i < l->cols; i++) {
        s16 w = Font_GetMaterialWidth(font_id, F5_PTR_GET(l->tiles, u16)[i]);
        s16 x = F5_PTR_GET(l->positions, s16)[i * 2];
        if ((s16)(x + w) > maxX) {
            maxX = x + w;
        }
        if (x < minX) {
            minX = x;
        }
    }
    {
        s32 width = maxX - minX;
        dy = (1.0f - scale) * (f32)(F5_PTR_GET(l->positions, s16)[l->cols * 2 - 1] + f->textureHeight - F5_PTR_GET(l->positions, s16)[1]) * 0.5f;
        dx = (f32)width * 0.5f + (f32)minX;
        l->scaleX = scale;
        l->scaleY = scale;
        l->x = (f32)f->pos[layer_id].x + (1.0f - scale) * dx;
        l->y = (f32)f->pos[layer_id].y + dy;
    }
    return dy;
}

void Font_Layout(u16 font_id, FontLayoutLayer *l, u32 max_len, u8 *text, s16 x, s16 y) {
    FontLayoutInfo *f;
    u16 *materials;
    Offset2 *offsets;
    u8 tab = 0;
    s16 lineY = 0;
    u32 count = 0;
    s16 curX;

    f = (FontLayoutInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    materials = F5_PTR_GET(l->tiles, u16);
    offsets = F5_PTR_GET(l->positions, Offset2);
    curX = Font_GetLineOffset(0);

    for (;;) {
        u8 c = *text++;

        switch (c) {
        case ' ':
            curX += f->glyphWidth + f->letterSpacing + f->spaceExtra;
            break;
        case '\t':
            if (F5_PTR_GET(f->tabStops, s16) != NULL) {
                curX = F5_PTR_GET(f->tabStops, s16)[tab];
                if ((s32)tab < f->numTabStops - 1) {
                    tab++;
                }
            }
            break;
        case '~':
            lineY += 1;
            curX = Font_GetLineOffset(lineY);
            tab = 0;
            break;
        case '\n':
            lineY += f->glyphHeight + f->lineSpacing;
            curX = Font_GetLineOffset(lineY);
            tab = 0;
            break;
        case '\0':
            goto done;
        default:
            if (c >= 0x20) {
                c = F5_PTR_GET(f->mapping, u8)[c];
                if (c == 0xFF) {
                    curX += f->glyphWidth + f->letterSpacing;
                    break;
                }
                materials[count] = (f->useSolid != 0) ? F5_PTR_GET(f->matSolid, u16)[c] : F5_PTR_GET(f->matAlpha, u16)[c];
                offsets[count].x = curX;
                offsets[count].y = lineY;
                curX = (s32)curX + ((f->monospace != 0 ? (s32)f->glyphWidth : (s32)F5_PTR_GET(f->widthTable, u8)[c]) + f->letterSpacing);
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
                    if (F5_PTR_GET(f->mapping, u8)[ch] != 0xFF) {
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

static inline FontTextLayer *Font_SetTextInline(u16 font_id, char *text, u16 layer_num, s16 x, s16 y) {
    FontTextInfo *f = (FontTextInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    FontTextLayer *l;

    f->visibleMask |= 1u << layer_num;
    f->solidState[layer_num] = f->hasSolidMaterials;
    l = F5_PTR_GET(f->layers[layer_num], FontTextLayer);
    F5_PTR_SET(l->positions, s16, F5_PTR_GET(f->offsetPool, s16) + (u32)f->maxChars * layer_num * 2);
    F5_PTR_SET(l->tiles, u16, F5_PTR_GET(f->materialPool, u16) + (u32)f->maxChars * layer_num);
    Font_Layout(font_id, l, f->maxChars, text, x, y);
    if (F5_PTR_GET(f->pool, void) != NULL) {
        LayerPool_SetVisible(F5_PTR_GET(f->pool, void), F5_PTR_GET(f->layers[layer_num], FontTextLayer), l->cols != 0);
    }
    if (f->hasSolidMaterials == 0) {
        l->flags |= 1;
    }
    f->layerOrigin[layer_num][0] = x;
    f->layerOrigin[layer_num][1] = y;
    return F5_PTR_GET(f->layers[layer_num], FontTextLayer);
}

FontFade *FontFade_Create(u16 font_id, char *text, u16 rate, u16 layer, s16 x, s16 y) {
    FontTextInfo *f = (FontTextInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    FontFade *fi;

    Font_SetTextInline(font_id, text, layer, x, y);
    Font_SetTextInline(font_id, text, (u16)(layer + 1), x, y);
    fi = (FontFade *)heap_alloc(0x18, 0);
    fi->front = 0;
    fi->direction = 0;
    fi->alpha = 0.0f;
    fi->font = (u8)font_id;
    fi->layer = (u8)layer;
    fi->x = x;
    fi->y = y;
    fi->rate = rate;
    F5_PTR_SET(fi->text, char, text);
    F5_PTR_SET(fi->pool, void, F5_PTR_GET(f->pool, void));
    FontFade_Update(fi, 1.0f, 0.0f);
    return fi;
}

u8 FontFade_SetText(FontFadeState *fade, char *text) {
    fade->front = (u8)(1 - fade->front);
    Font_SetTextInline(fade->font, text, (u16)(fade->front + fade->layer), fade->x, fade->y);
    Font_SetTextInline(fade->font, F5_PTR_GET(fade->text, char), (u16)(fade->layer + 1 - fade->front), fade->x, fade->y);
    if (fade->direction != 0) {
        fade->alpha = (fade->direction != -1) ? 255.0f : 0.0f;
    }
    fade->direction = (fade->alpha == 255.0f) ? -1 : 1;
    F5_PTR_SET(fade->text, char, text);
    return (u8)(fade->front + fade->layer);
}

void FontFade_Update(FontFade *fade, f32 masterAlpha, f32 dt) {
    f32 alpha;
    s32 step;
    s8 dir;

    dir = fade->direction;
    if ((dir != 0) && ((step = dir * fade->rate, alpha = fade->alpha + ((f32)step * dt * 30.0f), fade->alpha = alpha, (alpha < 0.0f)) || (alpha > 255.0f))) {
        fade->direction = 0;
        if (fade->alpha < 0.0f) {
            fade->alpha = 0.0f;
        }
        if (fade->alpha > 255.0f) {
            fade->alpha = 255.0f;
        }
    }
    Font_SetLayerAlpha(fade->font, fade->layer, (u8)(u32)(masterAlpha * (255.0f - fade->alpha)));
    Font_SetLayerAlpha(fade->font, fade->layer + 1, (u8)(u32)(masterAlpha * fade->alpha));
}

FontGlow *FontGlow_Create(u16 font_id, u8 rate, u16 layer, s16 x, s16 y, u8 alpha, f32 scale) {
    FontTextInfo *f = (FontTextInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    FontGlow *gl = (FontGlow *)heap_alloc(0x458, 0);
    FontTextLayer *asLayer;

    mem_fill_byte_fast(gl, 0, 0x458);
    gl->font = (u8)font_id;
    gl->layer = layer;
    gl->x = x;
    gl->y = y;
    gl->alpha = alpha;
    gl->scale = scale;
    gl->rate = rate;
    F5_PTR_SET(gl->pool, void, F5_PTR_GET(f->pool, void));
    F5_PTR_SET(gl->glowLayer, FontTextLayer, FontGlow_CreateGlowLayer(f->glyphWidth, f->textureHeight));
    F5_PTR_GET(gl->glowLayer, FontTextLayer)->rgba[3] = 0;
    asLayer = &gl->header;
    asLayer->scaleX = 1.0f;
    asLayer->scaleY = 1.0f;
    asLayer->flags = 0x12;
    asLayer->cols = 1;
    asLayer->rows = 1;
    if (f->hasSolidMaterials == 0) {
        asLayer->flags |= 1;
    }
    if (F5_PTR_GET(f->pool, void) != NULL) {
        ui_layer_list_insert_sorted(F5_PTR_GET(f->pool, void), asLayer, 10);
        ui_layer_list_insert_sorted(F5_PTR_GET(f->pool, void), F5_PTR_GET(gl->glowLayer, FontTextLayer), 10);
        LayerPool_SetVisible(F5_PTR_GET(f->pool, void), asLayer, 0);
        LayerPool_SetVisible(F5_PTR_GET(f->pool, void), F5_PTR_GET(gl->glowLayer, FontTextLayer), 0);
    }
    Font_SetTextInline(gl->font, "", gl->layer, gl->x, gl->y);
    return gl;
}

void FontGlow_Start(TextBox *glow, s32 text, u8 glowLen) {
    FontStartInfo *font;
    FontStartLayer *layer;
    s32 font_id;
    s32 layer_id;
    s16 x, y;
    if (glow->erasing != 0) {
        return;
    }
    font_id = glow->font;
    layer_id = glow->layer;
    x = glow->x;
    glow->timerBits = 0;
    glow->trailTimerBits = 0;
    glow->glowLen = glowLen;
    glow->endReported = 0;
    font = (FontStartInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    y = glow->y;
    font->visibleMask |= 1 << layer_id;
    font->solidState[layer_id] = font->hasSolid;
    {
        void *positions = F5_PTR_GET(font->offsetPool, u8) + font->maxChars * layer_id * 4;
        layer = F5_PTR_GET(font->layers[layer_id], FontStartLayer);
        F5_PTR_SET(layer->positions, void, positions);
    }
    F5_PTR_SET(layer->tiles, void, F5_PTR_GET(font->materialPool, u8) + font->maxChars * layer_id * 2);
    Font_Layout(font_id, layer, font->maxChars, F5_PTR(u8, text), x, y);
    if (font->pool != 0) {
        LayerPool_SetVisible(F5_PTR(void, font->pool), F5_PTR_GET(font->layers[layer_id], FontStartLayer), layer->cols != 0);
    }
    if (font->hasSolid == 0) {
        layer->flags |= 1;
    }
    font->pos[layer_id].x = x;
    font->pos[layer_id].y = y;
    {
        FontStartLayer *layer2 = F5_PTR_GET(((FontStartInfo *)F5_PTR_GET(g_Fonts[glow->font], Font))->layers[glow->layer], FontStartLayer);
        LayerPool_SetVisible(F5_PTR(void, glow->pool), layer2, 0);
        glow->total = layer2->cols;
        glow->started = 1;
    }
}

u8 FontGlow_Update(FontGlowState *g, f32 dt) {
    u8 event = 0;
    FontGlowHeader *glow = F5_PTR_GET(g->glowLayer, FontGlowHeader);
    FontGlowHeader *hdr;
    FontGlowHeader *text;
    FontGlowFont *f;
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
        text = F5_PTR_GET(((FontGlowFont *)F5_PTR_GET(g_Fonts[g->font], Font))->layers[g->layer], FontGlowHeader);
        firstY = (u16)F5_PTR_GET(text->positions, s16)[1];
        i = 0;
        if (event != 3) {
            event = 4;
        }
        while (F5_PTR_GET(text->positions, s16)[i * 2 + 1] == firstY) {
            i++;
            if (text->cols == i) {
                g->erasing = 0;
                if (F5_PTR_GET(g->pool, void) != NULL) {
                    LayerPool_SetVisible(F5_PTR_GET(g->pool, void), F5_PTR_GET(((FontGlowFont *)F5_PTR_GET(g_Fonts[g->font], Font))->layers[g->layer], FontGlowHeader), 0);
                    LayerPool_SetVisible(F5_PTR_GET(g->pool, void), glow, 0);
                    LayerPool_SetVisible(F5_PTR_GET(g->pool, void), &g->header, 0);
                }
                return 5;
            }
        }
        F5_PTR_ADD(text->tiles, u16, i);
        F5_PTR_ADD(text->positions, s16, i * 2);
        text->cols -= i;
        firstY = (u16)F5_PTR_GET(text->positions, s16)[1];

        for (i = 0; F5_PTR_GET(text->positions, s16)[i * 2 + 1] == firstY; i++) {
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
        text = F5_PTR_GET(((FontGlowFont *)F5_PTR_GET(g_Fonts[g->font], Font))->layers[g->layer], FontGlowHeader);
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

    f = (FontGlowFont *)F5_PTR_GET(g_Fonts[g->font], Font);
    scale = g->scale;
    offX = ((f32)f->glyphWidth * (scale - 1.0f)) / (2.0f * scale);
    offY = ((f32)f->textureHeight * (scale - 1.0f)) / (2.0f * scale);

    for (i = 0; i < count; i++) {
        if (g->erasing == 0) {
            g->glowOffsets[i][0] = (s16)(((f32)F5_PTR_GET(text->positions, s16)[((text->cols - count) + i) * 2] - offX) / g->scale + 0.5f);
            g->glowOffsets[i][1] = (s16)(((f32)F5_PTR_GET(text->positions, s16)[((text->cols - count) + i) * 2 + 1] - offY) / g->scale + 0.5f);
        } else {
            g->glowOffsets[i][0] = (s16)(((f32)F5_PTR_GET(text->positions, s16)[i * 2] - offX) / g->scale + 0.5f);
            g->glowOffsets[i][1] = (s16)(((f32)F5_PTR_GET(text->positions, s16)[i * 2 + 1] - offY) / g->scale + 0.5f);
        }
    }

    F5_PTR_SET(hdr->positions, s16, &g->glowOffsets[0][0]);
    hdr->cols = count;
    F5_PTR_SET(hdr->tiles, u16, (g->erasing != 0) ? F5_PTR_GET(text->tiles, u16) : F5_PTR_GET(text->tiles, u16) + (text->cols - count));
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

    glow->x = text->x + (f32)F5_PTR_GET(text->positions, s16)[text->cols * 2 - 2];
    glow->y = text->y + (f32)F5_PTR_GET(text->positions, s16)[text->cols * 2 - 1];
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

    if (F5_PTR_GET(g->pool, void) != NULL) {
        LayerPool_SetVisible(F5_PTR_GET(g->pool, void), glow, glow->rgba[3] != 0);
        LayerPool_SetVisible(F5_PTR_GET(g->pool, void), &g->header, hdr->cols != 0);
        LayerPool_SetVisible(F5_PTR_GET(g->pool, void), text, g->shown != 0);
    }

    if (g->erasing == 0 && (s32)g->shown == (s32)g->total) {
        if (F5_PTR_GET(g->pool, void) != NULL) {
            LayerPool_SetVisible(F5_PTR_GET(g->pool, void), glow, 0);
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
    HalMaterialDef mat = { 1, 0, 1.0f, 1.0f, 0, 0, "ZA_fnt" };
#ifdef PC_PORT
    /* N64 uses 32-bit char* directly in static aggregate; on 64-bit PC_PORT
     * zero-init F5Ptr32 slot and populate via F5_PTR_SET below. */
    HalGlowTexInfo tex_info = { { 0 }, 0, 0, 0, 1, 0, 5, 0 };
#else
    HalGlowTexInfo tex_info = { { NULL }, "ZA_fnt", 0, 0, 1, 0, 5, 0 };
#endif
    GlowLayer *b;
#ifdef PC_PORT
    F5_PTR_SET(tex_info.name, const char, "ZA_fnt");
#endif
    b = heap_alloc(sizeof(GlowLayer), 0);
    mem_fill_byte_fast(b, 0, sizeof(GlowLayer));
    tex_info.width = xsize;
    tex_info.height = ysize;
    F5_PTR_SET(tex_info.mip[0], void, heap_alloc(xsize * ysize, 0));
    mem_fill_byte_fast(F5_PTR_GET(tex_info.mip[0], void), 0xFF, xsize * ysize);
    b->matID = hal_MaterialCreateAuto(&mat, &tex_info, 0);
    heap_free(F5_PTR_GET(tex_info.mip[0], void));
    F5_PTR_SET(b->prev, void, F5_PTR_SET(b->next, void, NULL));
    b->rows = b->cols = 1;
    b->x = b->y = 0.0f;
    b->scaleX = b->scaleY = 1.0f;
    b->fog = 0.0f;
    b->flags = 3;
    F5_PTR_SET(b->tiles, u16, &b->matID);
    F5_PTR_SET(b->positions, void, NULL);
    b->rgba[0] = b->rgba[1] = b->rgba[2] = b->rgba[3] = 0xFF;
    return b;
}

s16 Font_GetMaterialWidth(u16 font_id, u16 mat_id) {
    FontWidthInfo *f = (FontWidthInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    u16 i, j;
    for (i = 0; i < f->count; i++) {
        if (F5_PTR_GET(f->mat1, u16)[i] == mat_id || F5_PTR_GET(f->mat2, u16)[i] == mat_id) {
            if (f->isFixed != 0) {
                return f->fixedWidth;
            }
            return F5_PTR_GET(f->widths, u8)[i];
        }
    }
    for (j = 0; j < 6; j++) {
        if (FONTS_FX_MatIDs_ALPHA[j] == mat_id) {
            return g_FxGlyphWidth[j];
        }
    }
    return 0;
}

void Font_InitAll(void) {
    u32 i, j;
    for (i = 0; i < 12; i++) {
        FontInitInfo *f = (FontInitInfo *)F5_PTR_GET(g_Fonts[i], Font);
        f->mapping = 0;
        f->matAlpha = 0;
        f->matSolid = 0;
        f->maxLayers = 0;
        f->visibleMask = 0;
        for (j = 0; j < 20; j++) {
            f->layers[j] = 0;
            f->solidState[j] = 0;
        }
        f->idChar = i + 'A';
        f->offsetPool = 0;
        f->matPool = 0;
        f->pool = 0;
        f->tabStops = 0;
    }
    g_font_layout_flags = 1;
    g_font_align_width = 0x140;
    g_font_wrap_width = 0x140;
}

void Font_Detach(u32 font_id) {
    Font *f = F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font);
    F5_PTR_SET(f->matSolid, u16, NULL);
    F5_PTR_SET(f->matAlpha, u16, NULL);
    F5_PTR_SET(f->mapping, u8, NULL);
    f->visibleMask = 0;
}

u8 *Font_GetCharMap(u32 font_id) {
    return F5_PTR_GET(F5_PTR_GET(g_Fonts[font_id & 0xFF], Font)->mapping, u8);
}

void *Font_GetLayer(u32 font_id, u16 layer_id) {
    return F5_PTR_GET(F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font)->layers[layer_id], FontLayer);
}

void Font_AddLayersToPool(u32 font_id, u8 priority) {
    FontPoolInfo *f = (FontPoolInfo *)F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font);
    u32 i;
    if (F5_PTR_GET(f->pool, void) != NULL) {
        for (i = 0; i < f->count; i++) {
            ui_layer_list_insert_sorted(F5_PTR_GET(f->pool, void), F5_PTR_GET(f->layers[i], void), priority);
        }
    }
}

FontSetTextLayer *Font_SetText(u16 font_id, char *text, u16 layer_id, s16 x, s16 y) {
    FontSetTextInfo *f = (FontSetTextInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    FontSetTextLayer *o;
    f->mask |= 1 << layer_id;
    f->solidState[layer_id] = f->hasSolid;
    o = F5_PTR_GET(f->objs[layer_id], FontSetTextLayer);
    F5_PTR_SET(o->verts, u32, F5_PTR_GET(f->vertBuf, u32) + f->maxChars * layer_id);
    F5_PTR_SET(o->idx, u16, F5_PTR_GET(f->idxBuf, u16) + f->maxChars * layer_id);
    Font_Layout(font_id, o, f->maxChars, text, x, y);
    if (F5_PTR_GET(f->layer, void) != NULL) {
        LayerPool_SetVisible(F5_PTR_GET(f->layer, void), F5_PTR_GET(f->objs[layer_id], FontSetTextLayer), o->count != 0);
    }
    if (f->hasSolid == 0) {
        o->flags |= 1;
    }
    f->pos[layer_id][0] = x;
    f->pos[layer_id][1] = y;
    return F5_PTR_GET(f->objs[layer_id], FontSetTextLayer);
}

void Font_SetLayoutMode(u8 flags, u16 align_width, s16 wrap_width) {
    g_font_layout_flags = flags;
    g_font_align_width = align_width;
    g_font_wrap_width = wrap_width;
}

void Font_SetLineOffsetFn(void *fn) {
    F5_FPTR_SET(g_FontLineOffsetFn, FontLineOffsetCb, (FontLineOffsetCb)fn);
}

void Font_SetLayerColour(u32 font_id, u16 layer_id, u8 *rgb) {
    FontLayer *l = F5_PTR_GET(F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font)->layers[layer_id], FontLayer);
    l->rgba[0] = rgb[0];
    l->rgba[1] = rgb[1];
    l->rgba[2] = rgb[2];
}

void Font_SetTabStops(u32 font_id, s16 *stops, u8 count) {
    Font *f = F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font);
    F5_PTR_SET(f->tabStops, s16, stops);
    f->numTabStops = (s16)count;
}

void Font_ClearTabStops(u32 font_id) {
    Font *f = F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font);
    F5_PTR_SET(f->tabStops, s16, NULL);
    f->numTabStops = 0;
}

s32 FontFade_IsBusy(FontFade *fade) {
    return fade->direction != 0;
}

FontLayer *FontFade_GetFront(FontFadeArg *fade) {
    return F5_PTR_GET(F5_PTR_GET(g_Fonts[fade->font], Font)->layers[fade->front + fade->layer], FontLayer);
}

FontLayer *FontFade_GetBack(FontFadeArg *fade) {
    s32 a = fade->front - 1;
    u16 idx = fade->layer - a;
    return F5_PTR_GET(F5_PTR_GET(g_Fonts[fade->font], Font)->layers[idx], FontLayer);
}

s32 FontGlow_NoOp(s32 val) {
    return val;
}

s32 FontGlow_GetGlowLayer(FontGlowCtrl *glow) {
    return (s32)F5_PTR_ADDR(F5_PTR_GET(glow->glowLayer, void));
}

void FontGlow_StartErase(FontGlowCtrl *glow) {
    if (glow->status.b.erasing == 0) {
        glow->status.b.started = 0;
        glow->status.b.erasing = 1U;
        glow->timerBits = 0;
    }
}

s32 FontGlow_IsIdle(FontGlowCtrl *glow) {
#ifdef PC_PORT
    /* On N64 BE, 0xFF00FF00 at +0x454 tests erasing (+0x454) and started (+0x456);
     * on PC LE, test those two bytes directly. */
    return (glow->status.b.erasing == 0) && (glow->status.b.started == 0);
#else
    return (glow->status.word & 0xFF00FF00) == 0;
#endif
}

u16 Font_GetSolidMaterial(u16 font_id, u8 ch) {
    FontData *f = (FontData *)F5_PTR_GET(g_Fonts[font_id], Font);
    u16 i;
    for (i = 0; i < f->count; i++) {
        if (F5_PTR_GET(f->chars, u8)[i] == ch) {
            return F5_PTR_GET(f->glyphs, u16)[i];
        }
    }
    return 0xFFFF;
}

u16 Font_GetAlphaMaterial(u16 font_id, u8 ch) {
    FontAlphaMatInfo *f = (FontAlphaMatInfo *)F5_PTR_GET(g_Fonts[font_id], Font);
    u16 i;
    for (i = 0; i < 6; i++) {
        if (ch == (u8)(i + 1)) {
            return FONTS_FX_MatIDs_SOLID[i];
        }
    }
    for (i = 0; i < f->count; i++) {
        if (F5_PTR_GET(f->chars, u8)[i] == ch) {
            return F5_PTR_GET(f->glyphs_24, u16)[i];
        }
    }
    return 0xFFFF;
}

u8 Font_GetCharWidth(u16 font_id, u8 ch) {
    FontData *f = (FontData *)F5_PTR_GET(g_Fonts[font_id], Font);
    u16 i;
    for (i = 0; i < f->count; i++) {
        if (F5_PTR_GET(f->chars, u8)[i] == ch) {
            return F5_PTR_GET(f->widths, u8)[i];
        }
    }
    return 0;
}

s16 Font_GetHeight(u32 font_id) {
    return F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font)->textureHeight;
}

s16 Font_GetLayerHeight(u32 font_id, u16 layer_id) {
    FontHeightInfo *font = (FontHeightInfo *)F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font);
    FontCentreLayer *layer = F5_PTR_GET(font->layers[layer_id], FontCentreLayer);
    u16 *positions = (u16 *)F5_PTR_GET(layer->positions, s16);
    return (s16)(s32)((f32)(s16)(font->textureHeight + (positions[layer->cols * 2 - 1] - positions[1])) * layer->scaleY);
}

s16 Font_GetLineAdvance(u32 font_id) {
    Font *f = F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font);
    return (s16)(f->glyphHeight + f->lineSpacing);
}

void Font_UseSolidMaterials(u32 font_id, u8 use_alpha) {
    F5_PTR_GET(g_Fonts[font_id & 0xFFFF], Font)->useSolid = (use_alpha == 0);
}

s16 Font_GetLineOffset(s16 line_y) {
    s16 res;
    if (g_font_layout_flags & 8) {
        res = F5_FPTR_GET(g_FontLineOffsetFn, FontLineOffsetCb)(line_y);
    } else {
        res = 0;
    }
    return res;
}
