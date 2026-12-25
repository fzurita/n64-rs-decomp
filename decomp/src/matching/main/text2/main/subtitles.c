/* Merged Pure-C TU: main/text2/main/subtitles (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u8 b[4]; } U4_8004d230;
typedef struct { u8 pad_0[0x8]; void *f_0x8; u8 pad_1[0x4]; s32 f_0x10; s32 f_0x14; } Arg_8004d3c8;
typedef struct { void *f_0x0; s32 f_0x4; u16 f_0x8; u8 pad_0[0x6]; void *f_0x10; u8 pad_1[0x4]; f32 f_0x18; f32 f_0x1C; } Layer_8004d3c8;
typedef struct { u16 f_0x0; u8 f_0x2; u8 f_0x3; u8 pad[8]; s16 f_0xC; u8 pad2[4]; s16 f_0x12; s16 f_0x14; } Sub_8004d3c8;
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
typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u32 unk4;
    s32 unk8;
} Sub_8004db74;

extern U4_8004d230 k_subtitle_text_color;
extern s32 k_str_subtitle_measure_sample;
extern s32 k_str_voice_txt;
extern s32 g_GameInfoFlags;
extern u16 g_subtitleWindow;
extern GlobalFlags g_GameInfo;

extern void *heap_alloc(u32, s32);
extern void TextRes_LoadSay(void *);
extern void Font_Load(s32, u16, s32, s32);
extern void Font_SetLayoutMode(s32, s32, s32);
extern void Font_SetLayerColour(u16, s32, U4_8004d230 *);
extern u8 *TextRes_GetSayString(u16);
extern u8 *Font_GetCharMap(u8);
extern f32 speech_player_get_progress(s32, f32 *);
extern s32 heap_free();
extern s32 Font_Detach();
void Subtitles_SetPosition(s16 arg0, s16 arg1);

void Subtitles_Init(void) {
    extern u16 Subtitles_LayoutWidth(void);
    extern u16 Subtitles_LayoutHeight(void);
    extern void *Font_GetLayer(u16, s32);
    extern void *Font_SetText(u16, void *, s32, s32, s32);
    extern s32 g_subtitle;

    U4_8004d230 sp18 = k_subtitle_text_color;
    u16 h;
    void *layer;
    g_subtitle = (s32)heap_alloc(0x20, 0);
    h = Subtitles_LayoutHeight();
    if (((f32)h / (f32)Subtitles_LayoutWidth()) < 0.5f) {
        g_subtitleWindow = 0xA;
    } else {
        g_subtitleWindow = (g_GameInfoFlags & 1) ? 0xB : 4;
    }
    Font_Load(0, g_subtitleWindow, 1, 0x12C);
    Font_SetLayoutMode(1, 0, 0);
    Font_SetLayerColour(g_subtitleWindow, 0, &sp18);
    Font_SetText(g_subtitleWindow, &k_str_subtitle_measure_sample, 0, -0x64, 0xA);
    layer = Font_GetLayer(g_subtitleWindow, 0);
    (*(s32 *)((s8 *)layer + 0x14)) |= 0x20;
    (*(u8 *)((s8 *)g_subtitle + 5)) = (*(u8 *)((*(s8 **)((s8 *)layer + 0x10)) + 7));
    if ((Subtitles_LayoutHeight() == 0x154) && (Subtitles_LayoutWidth() == 0x140)) {
        (*(f32 *)((s8 *)layer + 0x28)) = 2.0f;
    }
    TextRes_LoadSay(&k_str_voice_txt);
    (*(u16 *)g_subtitle) = 0xFFFFU;
    Subtitles_SetPosition(0, 0);
}

void Subtitles_Draw(Arg_8004d3c8 *arg0) {
    extern u16 Subtitles_LayoutWidth(void);
    extern u16 Subtitles_LayoutHeight(void);
    extern Layer_8004d3c8 *Font_GetLayer(u16, s32);
    extern Sub_8004d3c8 *g_subtitle;

    Layer_8004d3c8 *temp_v0;
    void *temp_v1;

    if ((g_subtitle->f_0x0 != 0xFFFF) && (g_subtitle->f_0x3 != 0)) {
        temp_v0 = Font_GetLayer(g_subtitleWindow, 0);
        temp_v1 = arg0->f_0x8;
        temp_v0->f_0x0 = temp_v1;
        if (temp_v1 != NULL) {
            (*(void **)((s8 *)(temp_v1) + 4)) = temp_v0;
        }
        temp_v0->f_0x4 = 0;
        arg0->f_0x8 = temp_v0;
        temp_v0->f_0x18 = (f32)((-arg0->f_0x10 / 2) + g_subtitle->f_0x12);
        temp_v0->f_0x1C = (f32)((arg0->f_0x14 / 2) + g_subtitle->f_0x14 + g_subtitle->f_0xC);
        if ((Subtitles_LayoutHeight() == 0x154) && (Subtitles_LayoutWidth() == 0x140)) {
            temp_v0->f_0x1C += (f32)g_subtitle->f_0xC;
        }
        if ((g_subtitle->f_0x0 == 0x222) || (g_subtitle->f_0x0 == 0x223)) {
            void *a = temp_v0->f_0x10;
            temp_v0->f_0x18 = (f32)(((arg0->f_0x10 / 2) - *(s16 *)((s8 *)a + temp_v0->f_0x8 * 4 - 4)) - (*(s16 *)((s8 *)a + 4) * 5));
        }
    }
}

void Subtitles_Update(f32 arg0) {
    extern void TextRes_DecodeSay(u16);
    extern u16 Subtitles_LayoutWidth(void);
    extern FontLayer *Font_GetLayer(u16, s32);
    extern void Font_SetText(u16, u8 *, s32, s16, s32);
    extern SubtitleState *g_subtitle;

    s32 maxWidth = g_subtitle->width;
    u8 *text;
    FontLayer *layer;
    s32 lineY;

    if (g_GameInfo.flag16 != 0) {
        if (g_subtitle->textIndex != 0x222) {
            g_subtitle->textIndex = 0x222;
            TextRes_DecodeSay(0x222);
            g_subtitle->speechId = -1;
            g_subtitle->page = 0;
            g_subtitle->laidOut = 0;
        }
    } else if (g_GameInfo.flags10 & 0x20) {
        if (g_subtitle->textIndex != 0x223) {
            g_subtitle->textIndex = 0x223;
            TextRes_DecodeSay(0x223);
            g_subtitle->speechId = -1;
            g_subtitle->page = 0;
            g_subtitle->laidOut = 0;
        }
    }

    if (g_subtitle->textIndex == 0xFFFF) {
        return;
    }
    text = TextRes_GetSayString(g_subtitle->textIndex);
    if (text == NULL) {
        return;
    }

    if (g_subtitle->laidOut == 0) {
        s16 *off;
        s32 shift;
        s32 lastSpace;
        s32 glyph;
        s32 i;

        Font_SetText(g_subtitleWindow, text, 0, (s16)(-(Subtitles_LayoutWidth() * 100) / 320), 10);
        layer = Font_GetLayer(g_subtitleWindow, 0);
        if (layer->cols == 0) {
            g_subtitle->textIndex = 0xFFFF;
            return;
        }
        shift = 0;
        lineY = 0;
        lastSpace = 0;
        g_subtitle->laidOut = 1;
        g_subtitle->glyphsDone = 0;
        off = layer->positions;
        glyph = 0;
        for (i = 0; text[i] != 0; i++) {
            if (text[i] == ' ') {
                lastSpace = glyph;
            }
            if (Font_GetCharMap((u8)g_subtitleWindow)[text[i]] != 0xFF) {
                off[glyph * 2] -= shift;
                if (off[glyph * 2] > maxWidth) {
                    s32 j;
                    lineY += g_subtitle->lineHeight;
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
        g_subtitle->lineCount = (u8)((lineY / g_subtitle->lineHeight) + 1);
        g_subtitle->glyphsTotal = layer->cols;
        g_subtitle->page = 0;
    }

    if (g_subtitle->page == 0) {
        if (g_subtitle->textIndex == 0x222 || g_subtitle->textIndex == 0x223) {
            g_subtitle->timer = 0.0f;
            g_subtitle->duration = 2000000.0f;
            g_subtitle->page = 1;
        } else {
            f32 length;
            if (speech_player_get_progress(g_subtitle->speechId, &length) > 0.0f) {
                g_subtitle->timer = 0.0f;
                g_subtitle->duration = length;
                g_subtitle->page = 1;
            }
        }
    }

    if (g_subtitle->page != 0) {
        g_subtitle->timer -= arg0;
        if (g_subtitle->timer <= 0.0f) {
            s32 n;
            s32 lines;

            layer = Font_GetLayer(g_subtitleWindow, 0);

            if (g_subtitle->glyphsDone >= g_subtitle->glyphsTotal) {
                g_subtitle->textIndex = 0xFFFF;
                Font_GetLayer(g_subtitleWindow, 0);
                return;
            }
            if (g_subtitle->page >= 2) {
                layer->tiles += layer->cols;
                layer->positions += layer->cols * 2;
            }
            lineY = layer->positions[1];
            n = 1;
            lines = 1;
            for (; n + g_subtitle->glyphsDone < g_subtitle->glyphsTotal; n++) {
                if (layer->positions[n * 2 + 1] > lineY) {
                    if (lines >= 3) {
                        break;
                    }
                    lineY = layer->positions[n * 2 + 1];
                    lines++;
                }
            }
            g_subtitle->glyphsDone += n;
            layer->cols = n;
            g_subtitle->yOffset = -(g_subtitle->lineHeight + lineY);
            if (g_subtitle->glyphsDone >= g_subtitle->glyphsTotal) {
                g_subtitle->timer += 0.5f;
            } else {
                g_subtitle->page++;
            }
            g_subtitle->timer = (g_subtitle->duration * (f32)lines) / (f32)g_subtitle->lineCount;
        }
    }
}

void Subtitles_SetPosition(s16 arg0, s16 arg1) {
    extern s32 Subtitles_LayoutWidth();
    extern s32 Subtitles_LayoutHeight();
    extern s32 g_subtitle;

    (*(u16 *)((s8 *)(g_subtitle) + (0x12))) = (u16) (((arg0 + 0x18) * (Subtitles_LayoutWidth() & 0xFFFF)) / 320);
    (*(s16 *)((s8 *)(g_subtitle) + (0x14))) = (s16) ((arg1 * (Subtitles_LayoutHeight() & 0xFFFF)) / 224);
    (*(s16 *)((s8 *)(g_subtitle) + (0x16))) = (s16) ((((Subtitles_LayoutWidth() & 0xFFFF) * 0x128) / 320) - (*(u16 *)((s8 *)(g_subtitle) + (0x12))));
}

void Subtitles_Shutdown(void) {
    extern s32 g_subtitle;

    Font_Detach(g_subtitleWindow);
    heap_free(g_subtitle);
}

void Subtitles_Show(s16 arg0, s32 arg1) {
    extern s32 TextRes_DecodeSay(u32);
    extern Sub_8004db74 *g_subtitle;

    Sub_8004db74 *p;

    g_subtitle->unk0 = arg0;
    TextRes_DecodeSay(arg0 & 0xFFFF);
    p = g_subtitle;
    p->unk3 = 0;
    p->unk8 = arg1;
    g_subtitle->unk2 = 0;
}

void Subtitles_Clear(void) {
    extern u16 *g_subtitle;

    *g_subtitle = 0xFFFFU;
}
