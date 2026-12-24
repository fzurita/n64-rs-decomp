#include "types.h"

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
} FontLayer;

typedef struct {
    u16 pad_0x00;
    s16 glyphWidth;
    u16 pad_0x04;
    s16 textureHeight;
    u8 pad_0x08[0x17];
    u8 hasSolidMaterials;
    u8 pad_0x20[0x10];
    u32 visibleMask;
    FontLayer *layers[20];
    u8 solidState[20];
    s16 layerOrigin[20][2];
    u16 maxChars;
    u16 pad_0xea;
    s16 *offsetPool;
    u16 *materialPool;
    void *pool;
} Font;

typedef struct {
    FontLayer header;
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
    FontLayer *glowLayer;
    void *pool;
    u8 pad_0x454[4];
} FontGlow;

extern Font *D_80094ff0[];
extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern FontLayer *func_80079638(s16, s16);
extern void func_80058cc0(void *, void *, s32);
extern void func_800590cc(void *, void *, s32);
extern void func_80077e78(u16, FontLayer *, u16, char *, s16, s16);

static inline FontLayer *Font_SetText(u16 font_id, char *text, u16 layer_num, s16 x, s16 y) {
    Font *f = D_80094ff0[font_id];
    FontLayer *l;

    f->visibleMask |= 1u << layer_num;
    f->solidState[layer_num] = f->hasSolidMaterials;
    l = f->layers[layer_num];
    l->positions = f->offsetPool + (u32)f->maxChars * layer_num * 2;
    l->tiles = f->materialPool + (u32)f->maxChars * layer_num;
    func_80077e78(font_id, l, f->maxChars, text, x, y);
    if (f->pool != NULL) {
        func_800590cc(f->pool, f->layers[layer_num], l->cols != 0);
    }
    if (f->hasSolidMaterials == 0) {
        l->flags |= 1;
    }
    f->layerOrigin[layer_num][0] = x;
    f->layerOrigin[layer_num][1] = y;
    return f->layers[layer_num];
}

FontGlow *func_800789ec(u16 font_id, u8 rate, u16 layer, s16 x, s16 y, u8 alpha, f32 scale) {
    Font *f = D_80094ff0[font_id];
    FontGlow *gl = (FontGlow *)func_800020c0(0x458, 0);
    FontLayer *asLayer;

    func_80007ff0(gl, 0, 0x458);
    gl->font = (u8)font_id;
    gl->layer = layer;
    gl->x = x;
    gl->y = y;
    gl->alpha = alpha;
    gl->scale = scale;
    gl->rate = rate;
    gl->pool = f->pool;
    gl->glowLayer = func_80079638(f->glyphWidth, f->textureHeight);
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
        func_80058cc0(f->pool, asLayer, 10);
        func_80058cc0(f->pool, gl->glowLayer, 10);
        func_800590cc(f->pool, asLayer, 0);
        func_800590cc(f->pool, gl->glowLayer, 0);
    }
    Font_SetText(gl->font, "", gl->layer, gl->x, gl->y);
    return gl;
}
