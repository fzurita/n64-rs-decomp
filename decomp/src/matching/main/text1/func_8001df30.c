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

extern Gfx *func_80008338(void);
extern u8 D_8002fc70;
extern u64 D_800300a0;
extern Gfx *D_80107fc4;

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 1))

Gfx *func_8001df30(Gfx *dl, u32 cycles, s16 y, u8 r, u8 g, u8 b) {
    u32 w;

    if (D_8002fc70 != 0) {
        u64 ns = ((u64)cycles * 1000000000ULL) / D_800300a0;
        w = (u32)((ns * 32) / 3333333);
        if (w > 320) {
            w = 320;
        }

        CHECK_DL(dl);
        EMIT_GFX(dl, 0xE7000000, 0);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xB900031D, 0x0F0A4000);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xBA001402, 0x00300000);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xF7000000, 0x42114211);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xF6000000 | (160 << 14) | (((y + 3) & 0x3FF) << 2), (y & 0x3FF) << 2);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xE7000000, 0);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xF7000000, 0x21092109);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xF6000000 | (320 << 14) | (((y + 3) & 0x3FF) << 2), (161 << 14) | ((y & 0x3FF) << 2));
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xE7000000, 0);
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xF7000000, (GPACK_RGBA5551(r, g, b, 1) << 16) | GPACK_RGBA5551(r, g, b, 1));
        CHECK_DL(dl);
        EMIT_GFX(dl, 0xF6000000 | ((w & 0x3FF) << 14) | (((y + 3) & 0x3FF) << 2), ((u16)y & 0x3FF) << 2);
    }
    return dl;
}
