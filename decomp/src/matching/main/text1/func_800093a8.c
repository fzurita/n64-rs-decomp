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

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct HalCtx {
    u32 w;
    u32 h;
    u8 pad8[8];
    s16 depth;
    u8 pad12[0x36];
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u8 r;
    u8 g;
    u8 b;
} HalCtx;
extern Gfx *func_80008338(void);
extern Gfx *D_80107fc4;
extern HalCtx D_8010c430;
extern Gfx *D_8010f850;
#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
#define FILLRECT_HI(x, y) (0xF6000000U | (((x) & 0x3FF) << 14) | (((y) & 0x3FF) << 2))
#define FILLRECT_LO(x, y) ((((x) & 0x3FF) << 14) | (((y) & 0x3FF) << 2))
void func_800093a8(void) {
    u8 r = D_8010c430.r;
    u8 g = D_8010c430.g;
    u8 b = D_8010c430.b;
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xE7000000, 0);
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xB900031D, 0x0F0A4000);
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xBA001402, 0x00300000);
    CHECK_DL(D_8010f850);
    if (D_8010c430.depth >= 0x18) {
        EMIT_GFX(D_8010f850, 0xF7000000, (r << 24) | (g << 16) | (b << 8) | 0xFF);
    } else {
        u32 c = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E);
        { u32 lo = ((c | 1) << 16) | 1; EMIT_GFX(D_8010f850, 0xF7000000, lo | c); }
    }
    if (D_8010c430.y0 != 0) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.w, D_8010c430.y0), FILLRECT_LO(0, 0));
    }
    if (D_8010c430.y1 < D_8010c430.h) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.w, D_8010c430.h), FILLRECT_LO(0, D_8010c430.y1));
    }
    if (D_8010c430.x0 != 0) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.x0, D_8010c430.y1), FILLRECT_LO(0, D_8010c430.y0));
    }
    if (D_8010c430.x1 < D_8010c430.w) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.w, D_8010c430.y1), FILLRECT_LO(D_8010c430.x1, D_8010c430.y0));
    }
}
