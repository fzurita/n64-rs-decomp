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
    u16 solidStart;
    u16 solidEnd;
    u16 hook2Start;
    u16 hook2End;
    u16 hook1Start;
    u16 hook1End;
} ViewRange;

typedef struct {
    u32 dl;
    u32 mat;
    void *obj;
} SolidEntry;

typedef struct TransEntry {
    struct TransEntry *next;
    u32 dl;
    u32 mat;
} TransEntry;

typedef struct {
    TransEntry *trans[0x40];
    TransEntry *ovl[0x20];
} ViewBuckets;

extern Gfx *func_80008338(void);
extern u8 D_8002e5e8[];
extern Gfx *D_80107fc4;
extern SolidEntry D_80107ff0[];
extern s32 D_801097f0;
extern ViewRange D_8010c060[];
extern Gfx *D_8010c0b0;
extern u32 D_8010c0c8[];
extern ViewBuckets D_8010f090[];
extern Gfx *D_8010f848;
extern Gfx *D_8010f850;

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }

s32 func_8000993c(void) {
    s32 v;

    D_8010f850 = func_80008338();
    if (D_8010f848 != NULL) {
        D_8010f848->w0 = 0x07000000;
        D_8010f848->w1 = (u32)D_8010f850 - 8;
    } else {
        D_8010c0b0 = D_8010f850;
        EMIT_GFX(D_8010f850, 0x06000000, (u32)D_8002e5e8);
    }

    for (v = 0; v < D_801097f0; v++) {
        s32 i;
        s32 b;
        s32 s0 = D_8010c060[v].solidStart;

        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0x06000000, D_80107ff0[s0].dl - 8);
        s0++;

        for (i = D_8010c060[v].hook1Start; i < D_8010c060[v].hook1End; i++) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0x06000000, D_8010c0c8[i] - 8);
        }

        for (; s0 < D_8010c060[v].solidEnd; s0++) {
            if (D_80107ff0[s0].mat != 0) {
                CHECK_DL(D_8010f850);
                EMIT_GFX(D_8010f850, 0x01020040, D_80107ff0[s0].mat);
            }
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0x06000000, D_80107ff0[s0].dl - 8);
        }

        for (b = 0x3F; b >= 0; b--) {
            TransEntry *te = D_8010f090[v].trans[b];
            while (te != NULL) {
                if (te->mat != 0) {
                    CHECK_DL(D_8010f850);
                    EMIT_GFX(D_8010f850, 0x01020040, te->mat);
                }
                CHECK_DL(D_8010f850);
                EMIT_GFX(D_8010f850, 0x06000000, te->dl - 8);
                te = te->next;
            }
        }

        for (i = D_8010c060[v].hook2Start; i < D_8010c060[v].hook2End; i++) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0x06000000, D_8010c0c8[i] - 8);
        }

        for (b = 0x1F; b >= 0; b--) {
            TransEntry *te = D_8010f090[v].ovl[b];
            while (te != NULL) {
                CHECK_DL(D_8010f850);
                EMIT_GFX(D_8010f850, 0x06000000, te->dl - 8);
                te = te->next;
            }
        }
    }

    CHECK_DL(D_8010f850);
    D_8010f848 = D_8010f850;
    D_8010f850++;
    return 1;
}
