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
    u16 flags;
    u8 mipCount;
    u8 alphaShift;
    u32 f04;
    u16 w;
    u16 h;
    u16 size;
    u16 pal;
    void *ptr;
    char name[16];
} Elem24;

extern Gfx *func_80008338(void);
extern Gfx *func_8001a534(Gfx *, Elem24 *, s32, s32, s32, s16 *, void **);
extern Gfx D_8002e7f0[];
extern u8 D_8002f7f0[];
extern u8 D_80105f98;
extern Gfx *D_80107fc4;
extern u8 D_8010c500;
extern Elem24 *D_8011ab08;

#define DL_CHECK(dl) \
    if ((dl) >= D_80107fc4) { \
        (dl)->w0 = 0xB5000000; \
        (dl)->w1 = 0; \
        (dl) = func_80008338(); \
    }

Gfx *func_8001c104(Gfx *dl, u16 texIdx, u32 modeFlags, u8 *outMode) {
    s16 tmem = 0;
    void *ptr;
    Elem24 *tex = &D_8011ab08[texIdx];
    u16 combIdx;
    u8 m;

    ptr = tex->ptr;
    dl = func_8001a534(dl, tex, 0, 0, 1, &tmem, &ptr);
    if (tex->flags & 0x1C00) {
        dl = func_8001a534(dl, tex, tex->alphaShift, 1, 0, &tmem, &ptr);
    }

    DL_CHECK(dl);
    if (tex->mipCount >= 2) {
        Gfx *_g = dl++;
        _g->w0 = 0xBA001001;
        combIdx = 4;
        _g->w1 = 0x10000;
    } else {
        Gfx *_g = dl++;
        _g->w0 = 0xBA001001;
        combIdx = 0;
        _g->w1 = 0;
    }

    if (modeFlags & 1) {
        combIdx |= 1;
    }
    if (tex->flags & 0xA000) {
        combIdx |= 2;
    }
    if (tex->flags & 0xC00) {
        combIdx |= 0x12;
    }
    if (modeFlags & 2) {
        combIdx |= 8;
    }
    if (modeFlags & 4) {
        combIdx |= 0x100;
    }

    DL_CHECK(dl);
    if (tex->flags & 0x4000) {
        Gfx *_g = dl++;
        _g->w0 = 0xB9000002;
        combIdx |= 0x40;
        _g->w1 = 1;
        D_80105f98 = 1;
    } else {
        Gfx *_g = dl++;
        _g->w0 = 0xB9000002;
        _g->w1 = 0;
        D_80105f98 = 0;
    }

    m = D_8002f7f0[combIdx & 0x7F];
    *outMode = m;
    if (D_8010c500 & 0x80) {
        combIdx |= 0x80;
    } else {
        D_8010c500 = m;
        if ((m & 0x7F) != 2) {
            if (tex->flags & 0x1C00) {
                combIdx |= 0x80;
                D_8010c500 = 2;
                *outMode = 2;
            }
        } else {
            combIdx |= 0x80;
        }
    }

    DL_CHECK(dl);
    *dl = D_8002e7f0[combIdx];
    dl++;

    DL_CHECK(dl);
    {
        Gfx *_g = dl++;
        _g->w0 = 0xBB000001 | (((tex->mipCount - 1) & 7) << 11);
        _g->w1 = 0;
    }

    if (dl + 2 >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = func_80008338();
    }
    {
        Gfx *_g = dl;
        _g[0].w0 = 0x03820000;
        _g[0].w1 = 0;
        _g[1].w0 = ((((u32)((tex->w - 1) << 9) >> 16) << 16) | ((u32)((tex->h - 1) << 9) >> 16));
        _g[1].w1 = ((((u32)((tex->w - 1) << 9) >> 16) << 16) | ((u32)((tex->h - 1) << 9) >> 16));
        _g[2].w0 = (((u32)((tex->w - 1) << 9) << 16) | (((tex->h - 1) << 9) & 0xFFFF));
        _g[2].w1 = (((u32)((tex->w - 1) << 9) << 16) | (((tex->h - 1) << 9) & 0xFFFF));
        dl += 3;
    }
    return dl;
}
