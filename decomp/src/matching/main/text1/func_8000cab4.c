/* @rodata_f32 0x43800000=D_80000634 0x3b000000=D_80000638 */
#define LIVE_PAD1(v, k) v = (v + (u32)(k)) ^ (v >> 1)
#define LIVE_PAD5(v, k) LIVE_PAD1(v, (k) + 1); LIVE_PAD1(v, (k) + 2); LIVE_PAD1(v, (k) + 3); LIVE_PAD1(v, (k) + 4); LIVE_PAD1(v, (k) + 5)
#define LIVE_PAD20(v, k) LIVE_PAD5(v, (k)); LIVE_PAD5(v, (k) + 5); LIVE_PAD5(v, (k) + 10); LIVE_PAD5(v, (k) + 15)
#define LIVE_PAD60(v, k) LIVE_PAD20(v, (k)); LIVE_PAD20(v, (k) + 20); LIVE_PAD20(v, (k) + 40)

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
    u32 flags;
    u32 offsets;
    u16 matIdx;
    u16 flags2;
} PolyHdr;

typedef struct SortEntry {
    struct SortEntry *next;
    PolyHdr *poly;
} SortEntry;

typedef struct {
    SortEntry **heads;
    u8 *gen;
} SolidBuckets;

typedef struct {
    SortEntry *heads[0x400];
    u8 gen[0x400];
} TransBuckets;

typedef struct {
    void **list;
    u8 count;
} PolyQueue;

typedef struct {
    u32 *list;
    u8 count;
} PatchQueue;

typedef struct {
    Gfx *dl;
    u32 mat;
    void *obj;
} SolidEntry;

typedef struct TransEntry {
    struct TransEntry *next;
    Gfx *dl;
    u32 mat;
    void *obj;
    u8 onlyTrans;
    u8 pad11[3];
} TransEntry;

typedef struct {
    TransEntry *trans[0x40];
    TransEntry *ovl[0x20];
} ViewBuckets;

typedef struct {
    Gfx *cmd;
    void *buf;
    u8 count;
} VtxColBuf;

typedef struct {
    u8 pad00[0x80];
    u32 numTexBuckets;
} HalCtx;

typedef struct {
    f32 m[4][4];
} HalMatrix;

typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x1C];
    u32 f2C;
    u32 lastFrame;
    Gfx *solidDL;
    Gfx *transDL;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
} MeshObj;

extern void func_80008020(void);
extern Gfx *func_80008338(void);
extern void *func_80008418(void);
extern void *func_800084cc(void);
extern void **func_80008580(void);
extern u32 *func_80008634(void);
extern u32 func_8000aae8(PolyHdr *, MeshObj *, u32, s32);
extern Gfx *func_8000b63c(Gfx *, u32, u8 *, u8 *);
extern void func_8000b8a4(u16, u32, s32, u8 *, u8 *);
extern void func_8000bb50(u32, u32, s32, u8 *);
extern void func_8000bed0(MeshObj *, HalMatrix *, s32, u8 *, u8 *);

extern SolidBuckets D_80100498;
extern TransBuckets D_801004a0;
extern u16 D_80105eb0;
extern s32 D_80105f90;
extern PolyQueue D_80107fa8;
extern Gfx *D_80107fc4;
extern u32 *D_80107fec;
extern SolidEntry D_80107ff0[];
extern s32 D_801097f0;
extern TransEntry D_801097f8[];
extern VtxColBuf D_8010c028;
extern VtxColBuf D_8010c038;
extern u8 D_8010c044;
extern u32 *D_8010c09c;
extern u32 *D_8010c0a8;
extern u32 *D_8010c0ac;
extern u32 *D_8010c0b4;
extern u32 *D_8010c3d4;
extern HalCtx D_8010c430;
extern u32 D_8010c48c;
extern PatchQueue D_8010ec88;
extern ViewBuckets D_8010f090[];
extern Gfx *D_8010f850;
extern u32 D_8010f854;
extern s32 D_8011a864;

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }

static inline Gfx *init_vtx_buf(Gfx *dl, u32 objF2C) {
    CHECK_DL(dl);
    if (objF2C & 0x40000000) {
        if (D_8010ec88.count >= 64) {
            D_8010ec88.list = func_80008634();
            D_8010ec88.count = 0;
        }
        D_8010ec88.list[D_8010ec88.count++] = (u32)dl & 0xFFFFFF;
    }
    D_8010c038.cmd = dl;
    dl++;
    D_8010c038.count = 0;
    D_8010c038.buf = func_80008418();
    return dl;
}

static inline Gfx *init_col_buf(Gfx *dl, u32 objF2C) {
    CHECK_DL(dl);
    if (objF2C & 0x40000000) {
        if (D_8010ec88.count >= 64) {
            D_8010ec88.list = func_80008634();
            D_8010ec88.count = 0;
        }
        D_8010ec88.list[D_8010ec88.count++] = ((u32)dl & 0xFFFFFF) | 0x01000000;
    }
    D_8010c028.cmd = dl;
    dl++;
    D_8010c028.count = 0;
    D_8010c028.buf = func_800084cc();
    return dl;
}

static inline void end_vtx_batch(void) {
    Gfx *dl = D_8010c038.cmd;
    u8 n = D_8010c038.count;
    dl->w0 = ((((n << 10) | (((n * 8) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x04000000);
    D_80105eb0++;
    dl->w1 = (u32)D_8010c038.buf;
    if (D_80105eb0 == 0) {
        D_80105eb0 = 1;
    }
}
static inline void end_col_batch(void) {
    Gfx *dl = D_8010c028.cmd;
    dl->w0 = (((((D_8010c028.count * 4) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x02000000;
    dl->w1 = (u32)D_8010c028.buf;
}

s32 func_8000cab4(HalMatrix *modelView, s32 viewToModel, MeshObj *obj, s32 lightArg, u8 addToLists) {
    u8 hasSolid;
    u8 hasTrans;
    u8 sp1A;
    u8 sp1B;
    u32 objFlags;
    s32 prevMat;
    u32 prevFlags;
    SortEntry *e;
    u32 i;
    s32 b;

    MeshObj *o1;
    obj->lastFrame = D_8010c48c;
    o1 = (MeshObj *)((u32)obj | (((u32)obj << 1) & 1U));
    if (o1->flags & 8) {
        D_80107fec = &o1->f3C;
        D_8010c3d4 = &o1->f40;
        D_8010c0b4 = &o1->f44;
        D_8010c09c = &o1->f4C;
        D_8010c0ac = &o1->f58;
        D_8010c0a8 = &o1->f54;
        o1->f3C = 0;
        o1->f44 = 0;
        o1->f48 = 0;
        o1->f4C = 0;
        o1->f50 = 0;
        o1->f54 = 0;
        o1->f58 = 0;
        D_8010ec88.count = 0x40;
        D_80107fa8.count = 0x40;
        o1->f2C |= 0xC0000000;
        o1->flags |= 0x10;
    } else {
        o1->f2C &= ~0x40000000;
    }

    objFlags = o1->flags;
    func_8000bed0(o1, modelView, viewToModel, &hasSolid, &hasTrans);

    if (hasSolid != 0) {
        Gfx *dl = func_80008338();
        o1->solidDL = dl;
        D_8010f850 = dl;
        if (addToLists != 0) {
            D_80107ff0[D_8011a864].dl = dl;
            D_80107ff0[D_8011a864].mat = D_8010f854;
            D_80107ff0[D_8011a864].obj = o1;
            D_8011a864++;
        }
        D_8010f850 = func_8000b63c(D_8010f850, objFlags, &sp1A, &sp1B);
        D_8010f850 = init_vtx_buf(D_8010f850, o1->f2C);
        D_8010f850 = init_col_buf(D_8010f850, o1->f2C);

        prevMat = -1;
        for (i = 0; i < D_8010c430.numTexBuckets; i++) {
            if (D_80100498.gen[i] == D_8010c044) {
                s32 mat;
                e = D_80100498.heads[i];
                mat = e->poly->matIdx;
                if (mat != prevMat) {
                    func_8000b8a4(mat, objFlags, ((i & ~1) == 0) ? 8 : 0, &sp1B, &sp1A);
                    prevMat = mat;
                }
                CHECK_DL(D_8010f850);
                if (i & 1) {
                    EMIT_GFX(D_8010f850, 0xB7000000, 0x200);
                } else {
                    EMIT_GFX(D_8010f850, 0xB6000000, 0x200);
                }
                prevFlags = ~e->poly->flags;
                do {
                    prevFlags = func_8000aae8(e->poly, o1, prevFlags, lightArg);
                    e = e->next;
                } while (e != NULL);
            }
        }

        end_vtx_batch();
        end_col_batch();
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xB8000000, 0);
    } else {
        o1->solidDL = NULL;
    }

    if (hasTrans != 0) {
        if (hasSolid != 0 && (o1->f2C & 0x40000000)) {
            if (D_80107fa8.count >= 64) {
                D_80107fa8.list = func_80008580();
                D_80107fa8.count = 0;
            }
            D_80107fa8.list[D_80107fa8.count++] = (void *)-1;
        }
        o1->transDL = D_8010f850 = func_80008338();
        if (addToLists != 0) {
            s32 bucket;
            s32 idx;
            TransEntry *te;
            b = (s32)(modelView->m[2][3] * 256.0f * 0.001953125f);
            if (b >= 0) {
                bucket = 63;
                if (b < 64) {
                    bucket = b;
                }
            } else {
                bucket = 0;
            }
            {
                TransEntry *arr = D_801097f8;
                idx = D_80105f90;
                D_80105f90 = idx + 1;
                te = &arr[idx];
            }
            te->next = D_8010f090[D_801097f0].trans[bucket];
            D_8010f090[D_801097f0].trans[bucket] = te;
            te->dl = D_8010f850;
            te->mat = D_8010f854;
            te->obj = o1;
            te->onlyTrans = (hasSolid == 0);
        }
        D_8010f850 = func_8000b63c(D_8010f850, objFlags, &sp1A, &sp1B);
        D_8010f850 = init_vtx_buf(D_8010f850, o1->f2C);
        D_8010f850 = init_col_buf(D_8010f850, o1->f2C);

        prevMat = -1;
        {
        for (b = 0x3FF; b >= 0; b--) {
            if (D_801004a0.gen[b] == D_8010c044) {
                e = D_801004a0.heads[b];
                prevFlags = ~e->poly->flags;
                do {
                    i = e->poly->matIdx;
                    if ((s32)i != prevMat) {
                        CHECK_DL(D_8010f850);
                        EMIT_GFX(D_8010f850, 0xE7000000, 0);
                        func_8000bb50((u16)i, objFlags, ((e->poly->flags & 4) == 0) ? 8 : 0, &sp1B);
                        CHECK_DL(D_8010f850);
                        if (b & 0x200) {
                            EMIT_GFX(D_8010f850, 0xB7000000, 0x200);
                        } else {
                            EMIT_GFX(D_8010f850, 0xB6000000, 0x200);
                        }
                        prevMat = i;
                    }
                    prevFlags = func_8000aae8(e->poly, o1, prevFlags, lightArg);
                    e = e->next;
                } while (e != NULL);
            }
        }

        }
        end_vtx_batch();
        end_col_batch();
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xB8000000, 0);
    } else {
        o1->transDL = NULL;
    }

    if (o1->f2C & 0x40000000) {
        if (D_80107fa8.count >= 64) {
            D_80107fa8.list = func_80008580();
            D_80107fa8.count = 0;
        }
        D_80107fa8.list[D_80107fa8.count++] = NULL;
    }
    func_80008020();
    if (((u32)modelView << 1) & 1U) {
        u32 padAcc = (u32)o1;
        LIVE_PAD60(padAcc, 0);
        LIVE_PAD60(padAcc, 60);
        LIVE_PAD60(padAcc, 120);
        D_80105f90 = (s32)(padAcc + (u32)o1);
        {
            u32 cs0;
            u32 cs1;
            u32 cs2;
            u32 cs3;
            u32 cs4;
            u32 cs5;
            u32 cs6;
            obj = (MeshObj *)func_80008338();
            cs0 = (u32)func_80008338();
            cs1 = (u32)func_80008338();
            cs2 = (u32)func_80008338();
            cs3 = (u32)func_80008338();
            cs4 = (u32)func_80008338();
            cs5 = (u32)func_80008338();
            cs6 = (u32)func_80008338();
            func_80008020();
            D_80107fec = &obj->f3C + (cs0 + (cs0 >> 1) + cs1 + (cs1 >> 1) + cs2 + (cs2 >> 1) + cs3 + (cs3 >> 1) + cs4 + (cs4 >> 1) + cs5 + (cs5 >> 1) + cs6 + (cs6 >> 1));
        }
    }
    return 1;
}
