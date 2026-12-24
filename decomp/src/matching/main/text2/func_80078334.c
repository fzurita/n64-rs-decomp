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

extern Font *D_80094ff0[];
extern void *func_800020c0(s32, s32);
extern void func_800590cc(void *, void *, s32);
extern void func_80077e78(u16, FontLayer *, u16, char *, s16, s16);
extern void func_80078874(FontFade *, f32, f32);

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

FontFade *func_80078334(u16 font_id, char *text, u16 rate, u16 layer, s16 x, s16 y) {
    Font *f = D_80094ff0[font_id];
    FontFade *fi;

    Font_SetText(font_id, text, layer, x, y);
    Font_SetText(font_id, text, (u16)(layer + 1), x, y);
    fi = (FontFade *)func_800020c0(0x18, 0);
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
    func_80078874(fi, 1.0f, 0.0f);
    return fi;
}
