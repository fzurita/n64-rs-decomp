/* @rodata_f32 0x3d4ccccd=D_80034cbc 0x4f000000=D_80034cc0,D_80034cd4,D_80034ce0,D_80034cec,D_80034cf8,D_80034d04,D_80034d10 0x3f800000=D_80034cc4 0x3f000000=D_80034cc8 0x3f99999a=D_80034ccc,D_80034cd8,D_80034ce4 0x437f0000=D_80034cd0,D_80034cdc,D_80034ce8,D_80034cf4,D_80034d00,D_80034d0c 0x3fe66666=D_80034cf0,D_80034cfc,D_80034d08 0x3d088889=D_80034d14 */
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
} FontLayer;

typedef struct {
    u16 pad_0;
    u16 glyphWidth;
    u16 pad_4;
    u16 textureHeight;
    u8 pad_8[0x2C];
    FontLayer *layers[1];
} Font;

typedef struct {
    FontLayer header;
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
    FontLayer *glowLayer;
    void *pool;
    u8 erasing;
    u8 endReported;
    u8 started;
} FontGlow;

extern void func_800590cc(void *, FontLayer *, u8);
extern Font *D_80094ff0[];

u8 func_80078de0(FontGlow *g, f32 dt) {
    u8 event = 0;
    FontLayer *glow = g->glowLayer;
    FontLayer *hdr;
    FontLayer *text;
    Font *f;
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
        text = D_80094ff0[g->font]->layers[g->layer];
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
                    func_800590cc(g->pool, D_80094ff0[g->font]->layers[g->layer], 0);
                    func_800590cc(g->pool, glow, 0);
                    func_800590cc(g->pool, &g->header, 0);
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
        text = D_80094ff0[g->font]->layers[g->layer];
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

    f = D_80094ff0[g->font];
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
        func_800590cc(g->pool, glow, glow->rgba[3] != 0);
        func_800590cc(g->pool, &g->header, hdr->cols != 0);
        func_800590cc(g->pool, text, g->shown != 0);
    }

    if (g->erasing == 0 && (s32)g->shown == (s32)g->total) {
        if (g->pool != NULL) {
            func_800590cc(g->pool, glow, 0);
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
