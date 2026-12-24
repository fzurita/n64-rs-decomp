/* @rodata_f32 0x43800000=D_80000610 0x45800000=D_80000614 */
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
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} VtxPos;

typedef struct {
    u8 b[8];
} Vtx8;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 u;
    f32 v;
} Vec2f;

typedef struct {
    s16 u;
    s16 v;
} Vec2s;

typedef struct {
    u32 flags;
    u32 offsets;
    u32 matAndFlags;
} PolyHdr;

typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x14];
    void *verts;
    u32 f28;
    u32 f2C;
} MeshObj;

typedef struct {
    void **list;
    u8 count;
} PolyQueue;

typedef struct {
    u32 f00;
    u32 *buf;
    u8 count;
} ColorBuf;

extern Gfx *func_80008338(void);
extern void **func_80008580(void);
extern Gfx *func_80008af4(Gfx *, VtxPos **, u8 *, s32, u16 *, u32);
extern Gfx *func_8000a9d0(Gfx *, u32);
extern void func_80013268(u32 *, u16 *, u32 *, void *, u32, void *, s32, MeshObj *);

extern u8 D_8002e5d0[];
extern u8 *D_80107fa4;
extern PolyQueue D_80107fa8;
extern Gfx *D_80107fc4;
extern ColorBuf D_8010c028;
extern u8 D_8010c490;
extern Gfx *D_8010f850;

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }

static inline Gfx *alloc_colors(Gfx *dl, u8 *colIdx, u32 **pColPtr, u8 count, u32 objFlags) {
    u8 base;

    if (D_8010c028.count + count > 64) {
        dl = func_8000a9d0(dl, objFlags);
    }
    base = D_8010c028.count * 4;
    colIdx[1] = base;
    if (count == 1) {
        colIdx[0] = base;
        colIdx[3] = base;
        colIdx[2] = base;
    } else {
        colIdx[2] = base + 4;
        colIdx[3] = base + 8;
        if (count == 3) {
            colIdx[0] = base;
        } else {
            colIdx[0] = base + 12;
        }
    }
    *pColPtr = &D_8010c028.buf[D_8010c028.count];
    D_8010c028.count += count;
    return dl;
}

u32 func_8000aae8(PolyHdr *poly, MeshObj *obj, u32 prevFlags, s32 lightArg) {
    VtxPos *vtxPtrs[4];
    u8 vtxIdx[4];
    u32 colIdx;
    u32 *colPtr;
    Gfx *dl;
    u32 flags;
    u32 offsets;
    u16 *vtxIds;
    u32 *colors;
    s32 nGfx;
    s32 i;
    s32 n;

    if (obj->f2C & 0x40000000) {
        if (D_80107fa8.count >= 64) {
            D_80107fa8.list = func_80008580();
            D_80107fa8.count = 0;
        }
        D_80107fa8.list[D_80107fa8.count++] = poly;
    }

    dl = D_8010f850;
    offsets = poly->offsets;
    flags = poly->flags;
    vtxIds = (u16 *)((u8 *)poly + ((offsets >> 16) & 0xFC));
    colors = (u32 *)((u8 *)poly + ((offsets >> 10) & 0xFC));

    if ((prevFlags ^ flags) & 0x80) {
        CHECK_DL(dl);
        if (flags & 0x80) {
            Gfx *g = dl++;
            g->w0 = 0xB6000000;
            g->w1 = 0x2000;
        } else {
            Gfx *g = dl++;
            g->w0 = 0xB7000000;
            g->w1 = 0x2000;
        }
    }

    if ((flags & 2) && !(obj->flags & 0x10000) && D_8010c490 != 0) {
        Gfx *g;
        CHECK_DL(dl);
        g = dl++;
        g->w0 = 0xFA008000;
        g->w1 = ((u8 *)colors)[3];
    }

    dl = alloc_colors(func_80008af4(dl, vtxPtrs, vtxIdx, (flags & 8) ? 4 : 3, vtxIds, obj->f2C),
                      (u8 *)&colIdx, &colPtr,
                      (flags & 0x30) ? ((flags & 8) ? 4 : 3) : 1,
                      obj->f2C);

    if (obj->flags & 1) {
        Vec3f *src = (Vec3f *)obj->verts;
        n = (flags & 8) ? 4 : 3;
        for (i = 0; i < n; i++) {
            Vec3f *v = &src[vtxIds[i]];
            vtxPtrs[i]->x = (s16)(s32)(v->x * 256.0f);
            vtxPtrs[i]->y = (s16)(s32)(v->y * 256.0f);
            vtxPtrs[i]->z = (s16)(s32)(v->z * 256.0f);
        }
    } else {
        Vtx8 *src = (Vtx8 *)obj->verts;
        *(Vtx8 *)vtxPtrs[0] = src[vtxIds[0]];
        *(Vtx8 *)vtxPtrs[1] = src[vtxIds[1]];
        *(Vtx8 *)vtxPtrs[2] = src[vtxIds[2]];
        if (flags & 8) {
            *(Vtx8 *)vtxPtrs[3] = src[vtxIds[3]];
        }
    }

    nGfx = 2;
    if (flags & 4) {
        nGfx = 4;
    }
    if (dl + nGfx > D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = func_80008338();
    }

    dl[1].w0 = colIdx;
    dl[0].w1 = (vtxIdx[0] * 0x50000) | (vtxIdx[1] * 0x500) | (vtxIdx[2] * 5);
    if (flags & 8) {
        dl[0].w0 = 0xB4000004;
        dl[0].w1 |= (vtxIdx[3] * 5) << 24;
    } else {
        dl[0].w0 = 0xBF000000;
        dl[0].w1 |= (vtxIdx[0] * 5) << 24;
    }

    if (flags & 4) {
        Vec2s *dst = (Vec2s *)&dl[2];
        u8 *uvSrc;
        dl[0].w0 |= 2;
        uvSrc = (u8 *)poly + ((poly->offsets & 0x3F) * 4);
        if (poly->matAndFlags & 1) {
            Vec2f *src = (Vec2f *)uvSrc;
            n = (flags & 8) ? 4 : 3;
            for (i = 0; i < n; i++) {
                dst[i].u = (s16)(s32)(src[i].u * 4096.0f);
                dst[i].v = (s16)(s32)(src[i].v * 4096.0f);
            }
        } else {
            u32 *src = (u32 *)uvSrc;
            dl[2].w0 = src[0];
            dl[2].w1 = src[1];
            dl[3].w0 = src[2];
            if (flags & 8) {
                dl[3].w1 = src[3];
            }
        }
    }

    dl += nGfx;

    if ((flags & 0x40) && !(obj->flags & 0x100000)) {
        func_80013268(colPtr, vtxIds, colors, (u8 *)poly + ((poly->offsets & 0xFC0) >> 4),
                      flags,
                      (D_80107fa4 != NULL) ? (void *)(D_80107fa4 + (poly->matAndFlags >> 16) * 0x10) : (void *)D_8002e5d0,
                      lightArg, obj);
    } else {
        u32 *cp = colPtr;
        cp[0] = colors[0];
        if (flags & 0x10) {
            cp[1] = colors[1];
            cp[2] = colors[2];
            if (flags & 8) {
                cp[3] = colors[3];
            }
        } else if (flags & 0x20) {
            cp[1] = colors[0];
            cp[2] = colors[0];
            if (flags & 8) {
                cp[3] = colors[0];
            }
        }
    }

    D_8010f850 = dl;
    return flags;
}
