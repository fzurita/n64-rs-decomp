/* @rodata_f32 0x3f800000=D_80034c7c */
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

extern void *func_800020c0(u32, s32);
extern void func_8000227c(void *);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, char *);
extern u8 func_800055a0(s32, s32, s32, s32, u32, u8 *);
extern void func_80007ff0(void *, s32, s32);
extern void c_memcpy(void *, void *, u32);
extern u16 func_8001d284(HalMaterial *, HalTexInfo *, s32);
extern s32 sprintf(char *, const char *, ...);

extern Font *D_80094ff0[];
extern s32 D_801288cc;
extern s32 D_801294f0;

static inline void build_char_map(u8 font_id) {
    Font *f = D_80094ff0[font_id];
    u32 c;

    f->mapping = (u8 *)func_800020c0(0x100, 0);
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

void func_80077130(void *pool, u16 font_id, u16 num_layers, u16 maxChars) {
    char name[64];
    u8 mipmap_level = 0;
    HalMaterial mat = { 0x00010000, 1.0f, 1.0f, 0, 0, "___" };
    HalTexInfo tex = { { NULL }, "___", 0, 0, 1, 0, 4, { 0, 0, 0, 0 } };
    u8 *fontMem[8];
    char suffix[8];
    Font *f;
    u32 i;

    f = D_80094ff0[font_id];
    build_char_map((u8)font_id);
    f->matSolid = (u16 *)func_800020c0(f->numGlyphs * 2, 0);
    f->matAlpha = (u16 *)func_800020c0(f->numGlyphs * 2, 0);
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
        len = func_8000548c(-1, name);
        if (len == 0xFFFFFFFFU || len == 0) {
            break;
        }
        fontMem[i] = (u8 *)func_800020c0(len, 0);
        slot = func_800051dc(D_801294f0, 0, D_801288cc, name, 0);
        func_800055a0(D_801294f0, 0, slot, 0, len, fontMem[i]);
        func_800053a0(D_801294f0, slot);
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
            f->matSolid[i] = func_8001d284(&mat, &tex, 0);
        } else {
            f->matSolid[i] = 0xFFFF;
        }
        if (f->hasAlpha == 1) {
            mat.name[2] = 'A';
            tex.name[2] = 'A';
            tex.flags = 0x2004;
            f->matAlpha[i] = func_8001d284(&mat, &tex, 0);
        } else {
            f->matAlpha[i] = 0xFFFF;
        }
    }
    for (i = 0; i < 8; i++) {
        if (fontMem[i] != NULL) {
            func_8000227c(fontMem[i]);
            fontMem[i] = NULL;
        }
    }
    for (i = 0; i < 20; i++) {
        f->solidState[i] = 1;
        f->layers[i] = NULL;
    }
    for (i = 0; i < num_layers; i++) {
        f->layers[i] = (FontLayer *)func_800020c0(0x30, 0);
    }
    for (i = 0; i < num_layers; i++) {
        FontLayer *l = f->layers[i];
        func_80007ff0(l, 0, 0x30);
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
    f->offsetPool = (s16 *)func_800020c0((u32)maxChars * 4 * num_layers, 0);
    f->matPool = (u16 *)func_800020c0((u32)maxChars * 2 * num_layers, 0);
    f->useSolid = f->hasSolid;
}
