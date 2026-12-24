/* @rodata_f32 0x4f000000=D_80000624 */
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
    u8 pad00[0x28];
    u8 f28;
    u8 f29;
} HalState;

extern u32 D_8002e6f0[];
extern u32 D_8002e700[];
extern HalState D_8010c430;
extern u32 D_8010c450;
extern u32 D_8010c454;
extern u8 D_8010c459;
extern u8 D_8010c490;
extern u8 D_8010c500;
extern f32 D_8010ec80;

#define EMIT(p, a, b) do { Gfx *_g = (p)++; _g->w0 = (a); _g->w1 = (b); } while (0)

Gfx *func_8000b63c(Gfx *dl, u32 flags, u8 *arg2, u8 *arg3) {
    u32 mode;
    u32 setGeo;
    u32 clrGeo;
    u32 v;

    { Gfx *_g = dl++; _g->w0 = 0xE7000000; _g->w1 = 0; }

    if (flags & 0x200000) {
        mode = 0;
        setGeo = 0x1000;
        clrGeo = 0;
    } else {
        mode = 0x80000;
        setGeo = 0;
        clrGeo = 0x1000;
    }

    if (!(flags & 0x8000)) {
        mode |= 0x2000;
    }

    if (flags & 0x80000) {
        { Gfx *g1 = dl++; u32 c = 0xB9000201; Gfx *g2 = dl++; g1->w0 = c; g1->w1 = 4; g2->w0 = 0xEE000000; g2->w1 = (u32)D_8010ec80 << 16; }
        clrGeo |= 1;
    } else {
        { Gfx *_g = dl; dl++; _g->w0 = 0xB9000201; _g->w1 = 0; setGeo |= 1; }
    }

    v = flags & 0x01C00000;
    if (v != 0) {
        mode |= D_8002e6f0[(v >> 22) - 1];
    } else {
        mode |= D_8010c450;
    }

    v = flags & 0x0E000000;
    if (v != 0) {
        mode |= D_8002e700[(v >> 25) - 1];
    } else {
        mode |= D_8010c454;
    }

    if (!(flags & 0x10000) && D_8010c490 != 0) {
        setGeo |= 0x10000;
        D_8010c500 = 0x82;
    } else {
        clrGeo |= 0x10000;
        D_8010c500 = 1;
    }

    if (setGeo != 0) {
        EMIT(dl, 0xB7000000, setGeo);
    }
    if (clrGeo != 0) {
        EMIT(dl, 0xB6000000, clrGeo);
    }

    dl[0].w0 = 0xBE000000;
    dl[0].w1 = mode;
    dl[1].w0 = 0xFFF7CF0F;
    dl[1].w1 = 0;
    dl += 2;

    if ((flags & 0x30000000) != 0) {
        switch (flags & 0x30000000) {
            case 0x30000000:
                D_8010c459 = 1;
                break;
            case 0x20000000:
                D_8010c459 = 2;
                break;
            case 0x10000000:
                D_8010c459 = 0;
                break;
        }
    } else {
        D_8010c430.f29 = D_8010c430.f28;
    }

    *arg3 = 0x7F;
    *arg2 = 0xFF;
    return dl;
}
