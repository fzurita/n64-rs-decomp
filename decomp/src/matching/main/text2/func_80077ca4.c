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
} FontLayer;

typedef struct {
    u8 pad_0[6];
    u16 textureHeight;
    u8 pad_8[0x2c];
    FontLayer *layers[20];
    u8 pad_84[0x14];
    struct { s16 x; s16 y; } pos[20];
} Font;

extern Font *D_80094ff0[];
extern s16 func_800797dc(u16, u16);

f32 func_80077ca4(u16 font_id, u16 layer_id, f32 scale) {
    Font *f = D_80094ff0[font_id];
    FontLayer *l = f->layers[layer_id];
    s16 minX = 10000;
    s16 maxX = -10000;
    s16 i;
    f32 dx, dy;
    for (i = 0; i < l->cols; i++) {
        s16 w = func_800797dc(font_id, l->tiles[i]);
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
