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

extern U4_8004d230 D_80031ec0;
extern s32 D_80031ec4;
extern s32 D_80031ec8;
extern s32 D_80121720;
extern u16 D_80129be4;
extern GlobalFlags D_80121710;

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
    extern s32 D_80129be0;

    U4_8004d230 sp18 = D_80031ec0;
    u16 h;
    void *layer;
    D_80129be0 = (s32)heap_alloc(0x20, 0);
    h = Subtitles_LayoutHeight();
    if (((f32)h / (f32)Subtitles_LayoutWidth()) < 0.5f) {
        D_80129be4 = 0xA;
    } else {
        D_80129be4 = (D_80121720 & 1) ? 0xB : 4;
    }
    Font_Load(0, D_80129be4, 1, 0x12C);
    Font_SetLayoutMode(1, 0, 0);
    Font_SetLayerColour(D_80129be4, 0, &sp18);
    Font_SetText(D_80129be4, &D_80031ec4, 0, -0x64, 0xA);
    layer = Font_GetLayer(D_80129be4, 0);
    (*(s32 *)((s8 *)layer + 0x14)) |= 0x20;
    (*(u8 *)((s8 *)D_80129be0 + 5)) = (*(u8 *)((*(s8 **)((s8 *)layer + 0x10)) + 7));
    if ((Subtitles_LayoutHeight() == 0x154) && (Subtitles_LayoutWidth() == 0x140)) {
        (*(f32 *)((s8 *)layer + 0x28)) = 2.0f;
    }
    TextRes_LoadSay(&D_80031ec8);
    (*(u16 *)D_80129be0) = 0xFFFFU;
    Subtitles_SetPosition(0, 0);
}

void Subtitles_Draw(Arg_8004d3c8 *arg0) {
    extern u16 Subtitles_LayoutWidth(void);
    extern u16 Subtitles_LayoutHeight(void);
    extern Layer_8004d3c8 *Font_GetLayer(u16, s32);
    extern Sub_8004d3c8 *D_80129be0;

    Layer_8004d3c8 *temp_v0;
    void *temp_v1;

    if ((D_80129be0->f_0x0 != 0xFFFF) && (D_80129be0->f_0x3 != 0)) {
        temp_v0 = Font_GetLayer(D_80129be4, 0);
        temp_v1 = arg0->f_0x8;
        temp_v0->f_0x0 = temp_v1;
        if (temp_v1 != NULL) {
            (*(void **)((s8 *)(temp_v1) + 4)) = temp_v0;
        }
        temp_v0->f_0x4 = 0;
        arg0->f_0x8 = temp_v0;
        temp_v0->f_0x18 = (f32)((-arg0->f_0x10 / 2) + D_80129be0->f_0x12);
        temp_v0->f_0x1C = (f32)((arg0->f_0x14 / 2) + D_80129be0->f_0x14 + D_80129be0->f_0xC);
        if ((Subtitles_LayoutHeight() == 0x154) && (Subtitles_LayoutWidth() == 0x140)) {
            temp_v0->f_0x1C += (f32)D_80129be0->f_0xC;
        }
        if ((D_80129be0->f_0x0 == 0x222) || (D_80129be0->f_0x0 == 0x223)) {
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
    extern SubtitleState *D_80129be0;

    s32 maxWidth = D_80129be0->width;
    u8 *text;
    FontLayer *layer;
    s32 lineY;

    if (D_80121710.flag16 != 0) {
        if (D_80129be0->textIndex != 0x222) {
            D_80129be0->textIndex = 0x222;
            TextRes_DecodeSay(0x222);
            D_80129be0->speechId = -1;
            D_80129be0->page = 0;
            D_80129be0->laidOut = 0;
        }
    } else if (D_80121710.flags10 & 0x20) {
        if (D_80129be0->textIndex != 0x223) {
            D_80129be0->textIndex = 0x223;
            TextRes_DecodeSay(0x223);
            D_80129be0->speechId = -1;
            D_80129be0->page = 0;
            D_80129be0->laidOut = 0;
        }
    }

    if (D_80129be0->textIndex == 0xFFFF) {
        return;
    }
    text = TextRes_GetSayString(D_80129be0->textIndex);
    if (text == NULL) {
        return;
    }

    if (D_80129be0->laidOut == 0) {
        s16 *off;
        s32 shift;
        s32 lastSpace;
        s32 glyph;
        s32 i;

        Font_SetText(D_80129be4, text, 0, (s16)(-(Subtitles_LayoutWidth() * 100) / 320), 10);
        layer = Font_GetLayer(D_80129be4, 0);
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
            if (Font_GetCharMap((u8)D_80129be4)[text[i]] != 0xFF) {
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
            if (speech_player_get_progress(D_80129be0->speechId, &length) > 0.0f) {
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

            layer = Font_GetLayer(D_80129be4, 0);

            if (D_80129be0->glyphsDone >= D_80129be0->glyphsTotal) {
                D_80129be0->textIndex = 0xFFFF;
                Font_GetLayer(D_80129be4, 0);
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

void Subtitles_SetPosition(s16 arg0, s16 arg1) {
    extern s32 Subtitles_LayoutWidth();
    extern s32 Subtitles_LayoutHeight();
    extern s32 D_80129be0;

    (*(u16 *)((s8 *)(D_80129be0) + (0x12))) = (u16) (((arg0 + 0x18) * (Subtitles_LayoutWidth() & 0xFFFF)) / 320);
    (*(s16 *)((s8 *)(D_80129be0) + (0x14))) = (s16) ((arg1 * (Subtitles_LayoutHeight() & 0xFFFF)) / 224);
    (*(s16 *)((s8 *)(D_80129be0) + (0x16))) = (s16) ((((Subtitles_LayoutWidth() & 0xFFFF) * 0x128) / 320) - (*(u16 *)((s8 *)(D_80129be0) + (0x12))));
}

void Subtitles_Shutdown(void) {
    extern s32 D_80129be0;

    Font_Detach(D_80129be4);
    heap_free(D_80129be0);
}

void Subtitles_Show(s16 arg0, s32 arg1) {
    extern s32 TextRes_DecodeSay(u32);
    extern Sub_8004db74 *D_80129be0;

    Sub_8004db74 *p;

    D_80129be0->unk0 = arg0;
    TextRes_DecodeSay(arg0 & 0xFFFF);
    p = D_80129be0;
    p->unk3 = 0;
    p->unk8 = arg1;
    D_80129be0->unk2 = 0;
}

void Subtitles_Clear(void) {
    extern u16 *D_80129be0;

    *D_80129be0 = 0xFFFFU;
}
