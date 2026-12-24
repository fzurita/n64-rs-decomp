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
    u16 f_0x8;
    u8 pad_a[2];
    void *f_0xc;
    void *f_0x10;
    s32 f_0x14;
} FontLayer;

typedef struct {
    u8 pad_0[0x1f];
    u8 f_0x1f;
    u8 pad_20[0x10];
    s32 f_0x30;
    FontLayer *layers[20];
    u8 f_0x84[20];
    struct { s16 x; s16 y; } pos[20];
    u16 f_0xe8;
    u8 pad_ea[2];
    u8 *f_0xec;
    u8 *f_0xf0;
    s32 f_0xf4;
} Font;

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

extern Font *D_80094ff0[];
extern void func_80077e78(u8, FontLayer *, u16, s32, s32, s32);
extern void func_800590cc(s32, FontLayer *, s32);

void func_80078c4c(TextBox *arg0, s32 arg1, u8 arg2) {
    Font *font;
    FontLayer *layer;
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
    font = D_80094ff0[font_id];
    y = arg0->f_0x42;
    font->f_0x30 |= 1 << layer_id;
    font->f_0x84[layer_id] = font->f_0x1f;
    {
        void *tmp = font->f_0xec + font->f_0xe8 * layer_id * 4;
        layer = font->layers[layer_id];
        layer->f_0x10 = tmp;
    }
    layer->f_0xc = font->f_0xf0 + font->f_0xe8 * layer_id * 2;
    func_80077e78(font_id, layer, font->f_0xe8, arg1, x, y);
    if (font->f_0xf4 != 0) {
        func_800590cc(font->f_0xf4, font->layers[layer_id], layer->f_0x8 != 0);
    }
    if (font->f_0x1f == 0) {
        layer->f_0x14 |= 1;
    }
    font->pos[layer_id].x = x;
    font->pos[layer_id].y = y;
    {
        FontLayer *layer2 = D_80094ff0[arg0->f_0x3c]->layers[arg0->f_0x3d];
        func_800590cc(arg0->f_0x450, layer2, 0);
        arg0->f_0x44 = layer2->f_0x8;
        arg0->f_0x456 = 1;
    }
}
