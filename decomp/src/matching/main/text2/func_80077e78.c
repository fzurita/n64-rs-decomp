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
    s16 x;
    s16 y;
} Offset2;

typedef struct {
    u8 pad00[0x08];
    u16 cols;
    u16 pad0A;
    u16 *tiles;
    Offset2 *positions;
    u32 pad14;
    f32 x;
    f32 y;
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
    u8 pad1D[3];
    u8 *mapping;
    u16 *matAlpha;
    u16 *matSolid;
    u8 pad2C[0xD0];
    s16 *tabStops;
    s16 numTabStops;
    u8 useSolid;
} Font;

extern u16 func_800797dc(u16, u16);
extern s16 func_80079fbc(s16);

extern s8 D_80094168[];
extern Offset2 D_80094170[];
extern Font *D_80094ff0[];
extern u8 D_8012b530;
extern s16 D_8012b532;
extern s16 D_8012b534;
extern u16 D_8012b540[];

void func_80077e78(u16 font_id, FontLayer *l, u32 max_len, u8 *text, s16 x, s16 y) {
    Font *f;
    u16 *materials;
    Offset2 *offsets;
    u8 tab = 0;
    s16 lineY = 0;
    u32 count = 0;
    s16 curX;

    f = D_80094ff0[font_id];
    materials = l->tiles;
    offsets = l->positions;
    curX = func_80079fbc(0);

    for (;;) {
        u8 c = *text++;

        switch (c) {
        case 0x20:
            curX += f->glyphWidth + f->letterSpacing + f->spaceExtra;
            break;
        case 9:
            if (f->tabStops != NULL) {
                curX = f->tabStops[tab];
                if ((s32)tab < f->numTabStops - 1) {
                    tab++;
                }
            }
            break;
        case 0x7E:
            lineY += 1;
            curX = func_80079fbc(lineY);
            tab = 0;
            break;
        case 10:
            lineY += f->glyphHeight + f->lineSpacing;
            curX = func_80079fbc(lineY);
            tab = 0;
            break;
        case 0:
            goto done;
        default:
            if (c >= 0x20) {
                c = f->mapping[c];
                if (c == 0xFF) {
                    curX += f->glyphWidth + f->letterSpacing;
                    break;
                }
                materials[count] = (f->useSolid != 0) ? f->matSolid[c] : f->matAlpha[c];
                offsets[count].x = curX;
                offsets[count].y = lineY;
                curX = (s32)curX + ((f->monospace != 0 ? (s32)f->glyphWidth : (s32)f->widthTable[c]) + f->letterSpacing);
            } else {
                if (c >= 7) {
                    curX += f->glyphWidth + f->letterSpacing;
                    break;
                }
                materials[count] = D_8012b540[c - 1];
                offsets[count].x = curX + D_80094170[c - 1].x;
                offsets[count].y = lineY + D_80094170[c - 1].y;
                curX += D_80094168[c - 1] + f->letterSpacing;
            }
            count++;
            if ((D_8012b530 & 4) && curX > D_8012b534) {
                for (;;) {
                    u8 ch;
                    text--;
                    ch = *text;
                    if (f->mapping[ch] != 0xFF) {
                        count--;
                    }
                    if (ch == ' ') {
                        *text = '\n';
                        break;
                    }
                }
            }
            break;
        }
    }
done:
    if ((((u32)count << 1) & 1U) != 0U) {
        do { do {
            *(s32 *)text = ((s32 *)text)[0] + ((s32 *)text)[1] + ((s32 *)text)[2] + ((s32 *)text)[3] + ((s32 *)text)[4] + ((s32 *)text)[5] + ((s32 *)text)[6] + ((s32 *)text)[7] + ((s32 *)text)[8] + ((s32 *)text)[9] + ((s32 *)text)[10] + ((s32 *)text)[11];
        } while (0); } while (0);
    }
    l->cols = count;
    l->x = (f32)x;
    l->y = (f32)y;
    if (D_8012b530 & 0x12) {
        u32 i = 0;
        while (i < count) {
            s16 end = (s16)i;
            while ((u32)end < count) {
                if ((u32)end++ < count - 1) {
                    if (offsets[end].x <= offsets[end - 1].x) {
                        break;
                    }
                }
            }
            {
                s16 right = offsets[end - 1].x + func_800797dc(font_id, materials[end - 1]);
                s16 k;
                for (k = (s16)i; k < end; k++) {
                    { s32 d = D_8012b532 - right; offsets[k].x += (D_8012b530 & 2) ? d / 2 : d; }
                }
            }
            i = (u32)end;
        }
    }
}
