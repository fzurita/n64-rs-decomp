typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[2];
    u8 flag16;
} GlobalFlags;

typedef struct {
    u8 pad0[8];
    u16 cols;
    u16 padA;
    u16 *tiles;
    s16 *positions;
} FontLayer;

typedef struct {
    u16 textIndex;
    u8 laidOut;
    u8 page;
    u8 lineCount;
    u8 lineHeight;
    u8 pad6[2];
    s32 speechId;
    s16 yOffset;
    u16 glyphsDone;
    u16 glyphsTotal;
    u8 pad12[4];
    s16 width;
    f32 timer;
    f32 duration;
} SubtitleState;

extern void func_8004d178(u16);
extern u8 *func_8004d220(u16);
extern u16 func_8005fe50(void);
extern u8 *func_8007998c(u8);
extern FontLayer *func_800799b0(u16, s32);
extern void func_80079a70(u16, u8 *, s32, s16, s32);
extern f32 func_8008f878(s32, f32 *);

extern GlobalFlags D_80121710;
extern SubtitleState *D_80129be0;
extern u16 D_80129be4;

void func_8004d544(f32 arg0) {
    s32 maxWidth = D_80129be0->width;
    u8 *text;
    FontLayer *layer;
    s32 lineY;

    if (D_80121710.flag16 != 0) {
        if (D_80129be0->textIndex != 0x222) {
            D_80129be0->textIndex = 0x222;
            func_8004d178(0x222);
            D_80129be0->speechId = -1;
            D_80129be0->page = 0;
            D_80129be0->laidOut = 0;
        }
    } else if (D_80121710.flags10 & 0x20) {
        if (D_80129be0->textIndex != 0x223) {
            D_80129be0->textIndex = 0x223;
            func_8004d178(0x223);
            D_80129be0->speechId = -1;
            D_80129be0->page = 0;
            D_80129be0->laidOut = 0;
        }
    }

    if (D_80129be0->textIndex == 0xFFFF) {
        return;
    }
    text = func_8004d220(D_80129be0->textIndex);
    if (text == NULL) {
        return;
    }

    if (D_80129be0->laidOut == 0) {
        s16 *off;
        s32 shift;
        s32 lastSpace;
        s32 glyph;
        s32 i;

        func_80079a70(D_80129be4, text, 0, (s16)(-(func_8005fe50() * 100) / 320), 10);
        layer = func_800799b0(D_80129be4, 0);
        if (layer->cols == 0) {
            D_80129be0->textIndex = 0xFFFF;
            return;
        }
        shift = 0;
        lineY = 0;
        lastSpace = 0;
        D_80129be0->laidOut = 1;
        D_80129be0->glyphsDone = 0;
        off = layer->positions;
        glyph = 0;
        for (i = 0; text[i] != 0; i++) {
            if (text[i] == ' ') {
                lastSpace = glyph;
            }
            if (func_8007998c((u8)D_80129be4)[text[i]] != 0xFF) {
                off[glyph * 2] -= shift;
                if (off[glyph * 2] > maxWidth) {
                    s32 j;
                    lineY += D_80129be0->lineHeight;
                    shift += off[lastSpace * 2];
                    for (j = glyph; j >= lastSpace; j--) {
                        off[j * 2] -= off[lastSpace * 2];
                        off[j * 2 + 1] = lineY;
                    }
                }
                off[glyph * 2 + 1] = lineY;
                glyph++;
            }
        }
        D_80129be0->lineCount = (u8)((lineY / D_80129be0->lineHeight) + 1);
        D_80129be0->glyphsTotal = layer->cols;
        D_80129be0->page = 0;
    }

    if (D_80129be0->page == 0) {
        if (D_80129be0->textIndex == 0x222 || D_80129be0->textIndex == 0x223) {
            D_80129be0->timer = 0.0f;
            D_80129be0->duration = 2000000.0f;
            D_80129be0->page = 1;
        } else {
            f32 length;
            if (func_8008f878(D_80129be0->speechId, &length) > 0.0f) {
                D_80129be0->timer = 0.0f;
                D_80129be0->duration = length;
                D_80129be0->page = 1;
            }
        }
    }

    if (D_80129be0->page != 0) {
        D_80129be0->timer -= arg0;
        if (D_80129be0->timer <= 0.0f) {
            s32 n;
            s32 lines;

            layer = func_800799b0(D_80129be4, 0);

            if (D_80129be0->glyphsDone >= D_80129be0->glyphsTotal) {
                D_80129be0->textIndex = 0xFFFF;
                func_800799b0(D_80129be4, 0);
                return;
            }
            if (D_80129be0->page >= 2) {
                layer->tiles += layer->cols;
                layer->positions += layer->cols * 2;
            }
            lineY = layer->positions[1];
            n = 1;
            lines = 1;
            for (; n + D_80129be0->glyphsDone < D_80129be0->glyphsTotal; n++) {
                if (layer->positions[n * 2 + 1] > lineY) {
                    if (lines >= 3) {
                        break;
                    }
                    lineY = layer->positions[n * 2 + 1];
                    lines++;
                }
            }
            D_80129be0->glyphsDone += n;
            layer->cols = n;
            D_80129be0->yOffset = -(D_80129be0->lineHeight + lineY);
            if (D_80129be0->glyphsDone >= D_80129be0->glyphsTotal) {
                D_80129be0->timer += 0.5f;
            } else {
                D_80129be0->page++;
            }
            D_80129be0->timer = (D_80129be0->duration * (f32)lines) / (f32)D_80129be0->lineCount;
        }
    }
}
