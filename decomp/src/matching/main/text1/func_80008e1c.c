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
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
} ClearRect;

typedef struct {
    u32 count;
    ClearRect *rects;
} ClearRectList;

typedef struct {
    s32 width;
    u8 pad04[0x0C];
    s16 bpp;
    u8 pad12[0x02];
    u32 depthBuf;
    u8 pad18[0x1C];
    u8 clearR;
    u8 clearG;
    u8 clearB;
} HalCtx;

extern Gfx *func_80008338(void);
extern u16 D_800ffbc6;
extern Gfx *D_800ffc00[];
extern ClearRectList *D_80105eb4;
extern Gfx *D_80107fc4;
extern HalCtx D_8010c430;
extern s16 D_8010c502;
extern s16 D_8010c504;
extern u16 D_8010c506;
extern u16 D_8010c508;
extern Gfx *D_8010f850;

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 1))

void func_80008e1c(u8 clearColor, u8 clearDepth) {
    ClearRect defaultRect;
    ClearRectList defaultList;
    ClearRectList *list;
    ClearRect *r;
    u32 i;
    u8 cr = D_8010c430.clearR;
    u8 cg = D_8010c430.clearG;
    u8 cb = D_8010c430.clearB;

    EMIT_GFX(D_8010f850, 0xB900031D, 0x0F0A4000);
    EMIT_GFX(D_8010f850, 0xBA001402, 0x00300000);
    if (D_8010c430.depthBuf != 0) {
        EMIT_GFX(D_8010f850, 0xFE000000, D_8010c430.depthBuf + 0x80000000U);
    }

    if (D_80105eb4 == NULL) {
        defaultList.count = 1;
        defaultList.rects = &defaultRect;
        defaultRect.x0 = D_8010c502;
        defaultRect.y0 = D_8010c504;
        defaultRect.x1 = D_8010c506;
        defaultRect.y1 = D_8010c508;
        list = &defaultList;
    } else {
        list = D_80105eb4;
    }

    r = list->rects;
    for (i = 0; i < list->count; i++) {
        u16 x0;
        u16 y0;
        u16 x1;
        u16 y1;

        x0 = D_8010c502;
        if (x0 < r[i].x0) {
            x0 = r[i].x0;
        }
        y0 = D_8010c504;
        if (y0 < r[i].y0) {
            y0 = r[i].y0;
        }
        x1 = D_8010c506;
        if (r[i].x1 < x1) {
            x1 = r[i].x1;
        }
        y1 = D_8010c508;
        if (r[i].y1 < y1) {
            y1 = r[i].y1;
        }

        if (clearDepth != 0) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xE7000000, 0);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xFF100000 | ((D_8010c430.width - 1) & 0xFFF), D_8010c430.depthBuf);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xF7000000, 0xFFFCFFFC);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850,
                     0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2),
                     ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2));
        }

        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        D_800ffc00[D_800ffbc6++] = D_8010f850;

        if (D_8010c430.bpp >= 24) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xFF180000 | ((D_8010c430.width - 1) & 0xFFF), 0);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xF7000000,
                     (cr << 24) | (cg << 16) | (cb << 8) | 0xFF);
        } else {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xFF100000 | ((D_8010c430.width - 1) & 0xFFF), 0);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xF7000000,
                     (GPACK_RGBA5551(cr, cg, cb, 1) << 16) | GPACK_RGBA5551(cr, cg, cb, 1));
        }

        if (clearColor != 0) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850,
                     0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2),
                     ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2));
        }
    }
}
