/* @rodata_f32 0x3f800000=ovl1_D_800970b0 0x40f66666=ovl1_D_800970b4 0x3c800000=ovl1_D_800970b8,ovl1_D_800970f4 0x410b3333=ovl1_D_800970bc,ovl1_D_800970c4 0x3f000000=ovl1_D_800970c0 0xbdcccccd=ovl1_D_800970c8 0x408b3333=ovl1_D_800970cc 0x3f99999a=ovl1_D_800970d0,ovl1_D_800970d8 0x3e8f5c29=ovl1_D_800970d4 0x3fe66666=ovl1_D_800970dc 0x3dccccd0=ovl1_D_800970e0 0x3f5e9bd4=ovl1_D_800970e4 0x3f44ec4f=ovl1_D_800970e8 0xbd8590b0=ovl1_D_800970ec 0xbf000000=ovl1_D_800970f0 */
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

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct ScrollerPoly {
    u32 flags;
    u32 f04;
    u32 material;
    u16 v0, v1, v2, v3;
    u16 uv[4][2];
    u8 rgba[4];
} ScrollerPoly;

typedef struct ScrollerLetter {
    u32 f00;
    u32 f04;
    ScrollerPoly *polys;
    u32 numPolys;
    ScrollerPoly poly;
} ScrollerLetter;

typedef struct ScrollerLine {
    u8 pad00[0xC];
    u32 flags;
    u8 pad10[4];
    u32 numVerts;
    u8 pad18[0xC];
    Vec3 *objVerts;
    u8 pad28[0x34];
    Vec3 *verts;
} ScrollerLine;

typedef struct HalNode {
    u8 pad00[0x14];
    u32 f14;
    u32 f18;
    u8 local[0x30];
} HalNode;

extern void *memcpy(void *, const void *, u32);
extern void c_memcpy(void *, void *, u32);
extern void *func_800020c0(u32, s32);
extern void func_8000227c(void *);
extern void func_80007ff0(void *, s32, s32);
extern void func_80012900(void *);
extern void func_80017e0c(void *);
extern u32 func_8002bca0(u8 *);
extern u8 *func_8004d09c(u8);
extern u16 func_80079d28(s32, u8);
extern u16 func_80079d9c(s32, u8);
extern s16 func_80079e58(s32, u8);
extern void ovl1_func_800aacf4(ScrollerLine *, ScrollerLetter *);
extern void ovl1_func_800aad30(HalNode *, ScrollerLine *);

extern u8 ovl1_D_800bdbb0[];
extern u8 ovl1_D_800bdc38[4];
extern ScrollerLetter *ovl1_D_800bfbc0;

static __inline__ void Scroller_InitRow(ScrollerLetter *l, u16 mat, f32 x, f32 y, f32 sx, f32 sy, Vec3 *verts, u16 vIdx, const u8 *rgba) {
    s32 jj, ii;
    s32 k;
    ScrollerPoly *p = &l->poly;

    l->f04 = 0;
    l->f00 = 0;
    l->polys = p;
    l->numPolys = 1;
    l->poly.flags = 0xC;
    p->f04 = 0x0A0C9005;
    p->material = 0;
    l->poly.flags |= 0x82;
    p->material = (u32)mat << 16;
    p->v1 = vIdx + 1;
    p->v2 = vIdx + 3;
    p->v3 = vIdx + 2;
    p->v0 = vIdx;
    p->uv[3][0] = 0;
    p->uv[1][1] = 0;
    p->uv[0][1] = 0;
    p->uv[0][0] = 0;
    p->uv[3][1] = 0xFC0;
    p->uv[2][1] = 0xFC0;
    p->uv[2][0] = 0xFC0;
    p->uv[1][0] = 0xFC0;
    memcpy(l->poly.rgba, rgba, 4);

    k = 0;
    for (jj = 0; jj < 2; jj++) {
        for (ii = 0; ii < 2; ii++) {
            verts[k].y = sy * ((f32)jj + -0.5f) + y;
            verts[k].z = 0.0f;
            verts[k].x = sx * ((f32)ii + -0.5f) + x;
            k++;
        }
    }
}

f32 ovl1_func_800a96a4(u8 row, HalNode *node) {
    u8 spaceIdx[16];
    Vec3 verts[512];
    u8 *text;
    u8 *p;
    u8 *lineBreak;
    u16 count;
    u16 i;
    s32 rowIdx;
    f32 y;
    u8 ch;

    text = func_8004d09c(ovl1_D_800bdbb0[row]);
    count = 0;
    for (i = 0; i < func_8002bca0(text); i++) {
        if (text[i] != '\n' && text[i] != '*') {
            count++;
        }
    }

    ovl1_D_800bfbc0 = func_800020c0(count * sizeof(ScrollerLetter), 0);
    p = text;
    lineBreak = NULL;
    rowIdx = 0;
    func_80007ff0(node, 0, sizeof(HalNode));
    y = 0.0f;

    do {
        ScrollerLine *trow = func_800020c0(sizeof(ScrollerLine), 0);
        u32 vertIdx;
        u8 spaces;
        f32 x;
        f32 sx;
        f32 sy;
        u8 centre;
        u8 *lineStart;
        s32 savedRow;
        u8 lastCh;

    retry:
        trow->verts = NULL;
        func_80007ff0(trow, 0, 0x5C);
        trow->flags = 0x60009;
        spaces = 0;
        vertIdx = 0;
        x = 0.0f;
        sx = 1.0f;
        sy = 1.0f;
        centre = 0;
        lineStart = p;
        savedRow = rowIdx;

        for (;;) {
            lastCh = 0;
            ch = *p++;
            if (ch == '\n' || ch == 0 || lineBreak == p || (x > 7.7f && ch == ' ')) {
                lineBreak = NULL;
                if (vertIdx != 0) {
                    trow->objVerts = func_800020c0(vertIdx * 12, 0);
                    trow->verts = trow->objVerts;
                    c_memcpy(trow->verts, verts, vertIdx * 12);
                }
                trow->numVerts = vertIdx;
                func_80012900(trow);

                if (vertIdx != 0) {
                    f32 lastX = trow->verts[vertIdx - 4].x + (f32)func_80079e58(3, lastCh) * 0.015625f * sx;
                    if (centre) {
                        f32 off = (8.7f - lastX) * 0.5f;
                        for (i = 0; i < vertIdx; i++) {
                            trow->verts[i].x += off;
                        }
                    } else {
                        f32 off = (8.7f - lastX) / (f32)spaces;
                        if (off < -0.1f) {
                            func_8000227c(trow->verts);
                            lineBreak = p - 2;
                            while (*lineBreak != ' ') {
                                lineBreak--;
                            }
                            lineBreak++;
                            p = lineStart;
                            rowIdx = savedRow;
                            goto retry;
                        }
                        if (ch != '\n' && ch != 0) {
                            for (i = 0; i < spaces; i++) {
                                u16 j;
                                for (j = spaceIdx[i]; j < vertIdx; j++) {
                                    trow->verts[j].x += off;
                                }
                            }
                        }
                    }
                    for (i = 0; i < vertIdx; i++) {
                        trow->verts[i].x -= 4.35f;
                    }
                }
                ovl1_func_800aad30(node, trow);
                y += 1.2f;
                break;
            }
            switch (ch) {
            case ' ':
                spaceIdx[spaces++] = (u8)vertIdx;
                x += 0.28f;
                break;
            case '*':
                centre = 1;
                break;
            case '{':
                sx = 1.2f;
                sy = 1.8f;
                x = 0.100000024f;
                break;
            case '}':
                sx = 0.86956525f;
                sy = 0.7692308f;
                x = -0.065217376f;
                break;
            default: {
                u16 alpha = func_80079d9c(3, ch);
                u16 solid = func_80079d28(3, ch);
                u16 mat = (alpha != 0xFFFF) ? alpha : solid;
                lastCh = ch;
                Scroller_InitRow(&ovl1_D_800bfbc0[rowIdx], mat, x, y, sx, sy, &verts[vertIdx], vertIdx, ovl1_D_800bdc38);
                ovl1_func_800aacf4(trow, &ovl1_D_800bfbc0[rowIdx]);
                vertIdx += 4;
                rowIdx++;
                x += (f32)func_80079e58(3, ch) * 0.015625f * sx;
                break;
            }
            }
        }
    } while (ch != 0);

    node->f14 = 0;
    func_80017e0c(node->local);
    return y;
}
