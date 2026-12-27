/* Merged Pure-C TU: main/text2/main/subtitles (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u8 b[4]; } RgbaColor;
typedef struct FontLayer {
    F5_PTR_CELL(struct FontLayer) next;
    F5_PTR_CELL(struct FontLayer) prev;
    u16 cols;
    u16 padA;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
    u32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
} FontLayer;
typedef struct { u8 pad_0[0x8]; F5_PTR_CELL(FontLayer) bitmaps; u8 pad_1[0x4]; s32 width; s32 height; } HalView;
typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[2];
    u8 flag16;
} GlobalFlags;
typedef union {
    s16 val;
    struct {
        u8 hi;
        u8 lo;
    } be;
} GlyphCoord;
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
    s16 x;
    s16 y;
    s16 width;
    f32 timer;
    f32 duration;
} SubtitleState;

extern RgbaColor k_subtitle_text_color;
extern s32 k_str_subtitle_measure_sample;
extern s32 k_str_voice_txt;
extern s32 g_GameInfoFlags;
extern u16 g_subtitleWindow;
extern GlobalFlags g_GameInfo;
extern F5_PTR_CELL(SubtitleState) g_subtitle;

extern void *heap_alloc(u32, s32);
extern s32 TextRes_LoadSay(void *);
extern void Font_Load(void *, u16, u16, u16);
extern void Font_SetLayoutMode(s32, s32, s32);
extern void Font_SetLayerColour(u16, s32, RgbaColor *);
extern u8 *TextRes_GetSayString(u16);
extern u8 *Font_GetCharMap(u8);
extern f32 speech_player_get_progress(s32, f32 *);
extern void heap_free(void *);
extern void Font_Detach(u32);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void *Font_GetLayer(u32, u16);
extern void *Font_SetText(u16, void *, u16, s16, s16);
extern void TextRes_DecodeSay(s32);
void Subtitles_SetPosition(s16 x, s16 y);

void Subtitles_Init(void) {
    RgbaColor color = k_subtitle_text_color;
    u16 h;
    FontLayer *layer;
    F5_PTR_SET(g_subtitle, SubtitleState, (SubtitleState *)heap_alloc(0x20, 0));
    h = Subtitles_LayoutHeight();
    if (((f32)h / (f32)Subtitles_LayoutWidth()) < 0.5f) {
        g_subtitleWindow = 0xA;
    } else {
        g_subtitleWindow = (g_GameInfoFlags & 1) ? 0xB : 4;
    }
    Font_Load(0, g_subtitleWindow, 1, 0x12C);
    Font_SetLayoutMode(1, 0, 0);
    Font_SetLayerColour(g_subtitleWindow, 0, &color);
    Font_SetText(g_subtitleWindow, &k_str_subtitle_measure_sample, 0, -0x64, 0xA);
    layer = Font_GetLayer(g_subtitleWindow, 0);
    layer->flags |= 0x20;
#ifdef PC_PORT
    /* On N64 big-endian, byte +7 of layer->positions (s16[2] pairs) is the low
     * byte of glyph[1].y; on little-endian PC hosts, read s16 positions[3]. */
    F5_PTR_GET(g_subtitle, SubtitleState)->lineHeight = (u8)(F5_PTR_GET(layer->positions, s16)[3]);
#else
    F5_PTR_GET(g_subtitle, SubtitleState)->lineHeight = ((GlyphCoord *)F5_PTR_GET(layer->positions, s16))[3].be.lo;
#endif
    if ((Subtitles_LayoutHeight() == 0x154) && (Subtitles_LayoutWidth() == 0x140)) {
        layer->scaleY = 2.0f;
    }
    TextRes_LoadSay(&k_str_voice_txt);
    F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = 0xFFFFU;
    Subtitles_SetPosition(0, 0);
}

void Subtitles_Draw(HalView *view) {
    FontLayer *layer;
    FontLayer *head;

    if ((F5_PTR_GET(g_subtitle, SubtitleState)->textIndex != 0xFFFF) && (F5_PTR_GET(g_subtitle, SubtitleState)->page != 0)) {
        layer = Font_GetLayer(g_subtitleWindow, 0);
        head = F5_PTR_GET(view->bitmaps, FontLayer);
        F5_PTR_SET(layer->next, FontLayer, head);
        if (head != NULL) {
            F5_PTR_SET(head->prev, FontLayer, layer);
        }
        F5_PTR_SET(layer->prev, FontLayer, NULL);
        F5_PTR_SET(view->bitmaps, FontLayer, layer);
        layer->x = (f32)((-view->width / 2) + F5_PTR_GET(g_subtitle, SubtitleState)->x);
        layer->y = (f32)((view->height / 2) + F5_PTR_GET(g_subtitle, SubtitleState)->y + F5_PTR_GET(g_subtitle, SubtitleState)->yOffset);
        if ((Subtitles_LayoutHeight() == 0x154) && (Subtitles_LayoutWidth() == 0x140)) {
            layer->y += (f32)F5_PTR_GET(g_subtitle, SubtitleState)->yOffset;
        }
        if ((F5_PTR_GET(g_subtitle, SubtitleState)->textIndex == 0x222) || (F5_PTR_GET(g_subtitle, SubtitleState)->textIndex == 0x223)) {
            s16 *positions = F5_PTR_GET(layer->positions, s16);
            layer->x = (f32)(((view->width / 2) - positions[layer->cols * 2 - 2]) - (positions[2] * 5));
        }
    }
}

void Subtitles_Update(f32 dt) {
    s32 maxWidth = F5_PTR_GET(g_subtitle, SubtitleState)->width;
    u8 *text;
    FontLayer *layer;
    s32 lineY;

    if (g_GameInfo.flag16 != 0) {
        if (F5_PTR_GET(g_subtitle, SubtitleState)->textIndex != 0x222) {
            F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = 0x222;
            TextRes_DecodeSay(0x222);
            F5_PTR_GET(g_subtitle, SubtitleState)->speechId = -1;
            F5_PTR_GET(g_subtitle, SubtitleState)->page = 0;
            F5_PTR_GET(g_subtitle, SubtitleState)->laidOut = 0;
        }
    } else if (g_GameInfo.flags10 & 0x20) {
        if (F5_PTR_GET(g_subtitle, SubtitleState)->textIndex != 0x223) {
            F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = 0x223;
            TextRes_DecodeSay(0x223);
            F5_PTR_GET(g_subtitle, SubtitleState)->speechId = -1;
            F5_PTR_GET(g_subtitle, SubtitleState)->page = 0;
            F5_PTR_GET(g_subtitle, SubtitleState)->laidOut = 0;
        }
    }

    if (F5_PTR_GET(g_subtitle, SubtitleState)->textIndex == 0xFFFF) {
        return;
    }
    text = TextRes_GetSayString(F5_PTR_GET(g_subtitle, SubtitleState)->textIndex);
    if (text == NULL) {
        return;
    }

    if (F5_PTR_GET(g_subtitle, SubtitleState)->laidOut == 0) {
        s16 *off;
        s32 shift;
        s32 lastSpace;
        s32 glyph;
        s32 i;

        Font_SetText(g_subtitleWindow, text, 0, (s16)(-(Subtitles_LayoutWidth() * 100) / 320), 10);
        layer = Font_GetLayer(g_subtitleWindow, 0);
        if (layer->cols == 0) {
            F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = 0xFFFF;
            return;
        }
        shift = 0;
        lineY = 0;
        lastSpace = 0;
        F5_PTR_GET(g_subtitle, SubtitleState)->laidOut = 1;
        F5_PTR_GET(g_subtitle, SubtitleState)->glyphsDone = 0;
        off = F5_PTR_GET(layer->positions, s16);
        glyph = 0;
        for (i = 0; text[i] != 0; i++) {
            if (text[i] == ' ') {
                lastSpace = glyph;
            }
            if (Font_GetCharMap((u8)g_subtitleWindow)[text[i]] != 0xFF) {
                off[glyph * 2] -= shift;
                if (off[glyph * 2] > maxWidth) {
                    s32 j;
                    lineY += F5_PTR_GET(g_subtitle, SubtitleState)->lineHeight;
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
        F5_PTR_GET(g_subtitle, SubtitleState)->lineCount = (u8)((lineY / F5_PTR_GET(g_subtitle, SubtitleState)->lineHeight) + 1);
        F5_PTR_GET(g_subtitle, SubtitleState)->glyphsTotal = layer->cols;
        F5_PTR_GET(g_subtitle, SubtitleState)->page = 0;
    }

    if (F5_PTR_GET(g_subtitle, SubtitleState)->page == 0) {
        if (F5_PTR_GET(g_subtitle, SubtitleState)->textIndex == 0x222 || F5_PTR_GET(g_subtitle, SubtitleState)->textIndex == 0x223) {
            F5_PTR_GET(g_subtitle, SubtitleState)->timer = 0.0f;
            F5_PTR_GET(g_subtitle, SubtitleState)->duration = 2000000.0f;
            F5_PTR_GET(g_subtitle, SubtitleState)->page = 1;
        } else {
            f32 length;
            if (speech_player_get_progress(F5_PTR_GET(g_subtitle, SubtitleState)->speechId, &length) > 0.0f) {
                F5_PTR_GET(g_subtitle, SubtitleState)->timer = 0.0f;
                F5_PTR_GET(g_subtitle, SubtitleState)->duration = length;
                F5_PTR_GET(g_subtitle, SubtitleState)->page = 1;
            }
        }
    }

    if (F5_PTR_GET(g_subtitle, SubtitleState)->page != 0) {
        F5_PTR_GET(g_subtitle, SubtitleState)->timer -= dt;
        if (F5_PTR_GET(g_subtitle, SubtitleState)->timer <= 0.0f) {
            s32 n;
            s32 lines;

            layer = Font_GetLayer(g_subtitleWindow, 0);

            if (F5_PTR_GET(g_subtitle, SubtitleState)->glyphsDone >= F5_PTR_GET(g_subtitle, SubtitleState)->glyphsTotal) {
                F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = 0xFFFF;
                Font_GetLayer(g_subtitleWindow, 0);
                return;
            }
            if (F5_PTR_GET(g_subtitle, SubtitleState)->page >= 2) {
                F5_PTR_ADD(layer->tiles, u16, layer->cols);
                F5_PTR_ADD(layer->positions, s16, layer->cols * 2);
            }
            lineY = F5_PTR_GET(layer->positions, s16)[1];
            n = 1;
            lines = 1;
            for (; n + F5_PTR_GET(g_subtitle, SubtitleState)->glyphsDone < F5_PTR_GET(g_subtitle, SubtitleState)->glyphsTotal; n++) {
                if (F5_PTR_GET(layer->positions, s16)[n * 2 + 1] > lineY) {
                    if (lines >= 3) {
                        break;
                    }
                    lineY = F5_PTR_GET(layer->positions, s16)[n * 2 + 1];
                    lines++;
                }
            }
            F5_PTR_GET(g_subtitle, SubtitleState)->glyphsDone += n;
            layer->cols = n;
            F5_PTR_GET(g_subtitle, SubtitleState)->yOffset = -(F5_PTR_GET(g_subtitle, SubtitleState)->lineHeight + lineY);
            if (F5_PTR_GET(g_subtitle, SubtitleState)->glyphsDone >= F5_PTR_GET(g_subtitle, SubtitleState)->glyphsTotal) {
                F5_PTR_GET(g_subtitle, SubtitleState)->timer += 0.5f;
            } else {
                F5_PTR_GET(g_subtitle, SubtitleState)->page++;
            }
            F5_PTR_GET(g_subtitle, SubtitleState)->timer = (F5_PTR_GET(g_subtitle, SubtitleState)->duration * (f32)lines) / (f32)F5_PTR_GET(g_subtitle, SubtitleState)->lineCount;
        }
    }
}

void Subtitles_SetPosition(s16 x, s16 y) {
    F5_PTR_GET(g_subtitle, SubtitleState)->x = (s16) (((x + 0x18) * (Subtitles_LayoutWidth() & 0xFFFF)) / 320);
    F5_PTR_GET(g_subtitle, SubtitleState)->y = (s16) ((y * (Subtitles_LayoutHeight() & 0xFFFF)) / 224);
    F5_PTR_GET(g_subtitle, SubtitleState)->width = (s16) ((((Subtitles_LayoutWidth() & 0xFFFF) * 0x128) / 320) - (u16)F5_PTR_GET(g_subtitle, SubtitleState)->x);
}

void Subtitles_Shutdown(void) {
    Font_Detach(g_subtitleWindow);
    heap_free(F5_PTR_GET(g_subtitle, SubtitleState));
}

void Subtitles_Show(s16 textIndex, s32 speechId) {
    SubtitleState *p;

    F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = textIndex;
    TextRes_DecodeSay(textIndex & 0xFFFF);
    p = F5_PTR_GET(g_subtitle, SubtitleState);
    p->page = 0;
    p->speechId = speechId;
    F5_PTR_GET(g_subtitle, SubtitleState)->laidOut = 0;
}

void Subtitles_Clear(void) {
    F5_PTR_GET(g_subtitle, SubtitleState)->textIndex = 0xFFFFU;
}
