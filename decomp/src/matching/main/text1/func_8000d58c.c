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
    u16 texId;
} TexEntry;

typedef struct {
    void **list;
    u8 count;
} PolyQueue;

typedef struct {
    Gfx *dl;
    u32 mat;
    void *obj;
} SolidEntry;

typedef struct HmTile {
    struct HmTile *next;
    u32 f04;
    u16 x;
    u16 y;
    u16 z;
    u16 f0E;
    u8 lod;
    u8 lod1;
    u8 lod2;
    u8 lod3;
    u8 lod4;
    u8 stepShift;
    u16 f16;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    s16 gridSize;
    s16 f22;
    s8 *heights;
    u8 *colors;
    u16 texIdx;
    u16 flags;
} HmTile;

typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x10];
    HmTile *tiles;
    u8 pad24[0x08];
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
} HmObj;

extern void func_80008020(void);
extern Gfx *func_80008338(void);
extern void **func_80008580(void);
extern Gfx *func_8000b63c(Gfx *, u32, u8 *, u8 *);
extern void func_8000b8a4(u16, u32, s32, u8 *, u8 *);
extern u16 func_8001db88(u16);

typedef struct {
    u8 count;
} U8Box;

extern PolyQueue D_80107fa8;
extern Gfx *D_80107fc4;
extern u32 *D_80107fec;
extern SolidEntry D_80107ff0[];
extern u32 D_8010c034;
extern u32 *D_8010c09c;
extern u32 *D_8010c0a8;
extern u32 *D_8010c0ac;
extern u32 *D_8010c0b4;
extern u32 *D_8010c3d4;
extern u32 D_8010c48c;
extern U8Box D_8010ec8c;
extern Gfx *D_8010f850;
extern u32 D_8010f854;
extern s32 D_8011a864;

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }

s32 func_8000d58c(u32 arg0, s32 arg1, HmObj *obj) {
    u8 sp18;
    u8 sp19;
    u32 objFlags;
    u16 prevTex;
    u16 texSize;
    HmTile *tile;
    Gfx *dl;

    obj->lastFrame = D_8010c48c;
    if (obj->flags & 8) {
        D_80107fec = &obj->f3C;
        D_8010c3d4 = &obj->f40;
        D_8010c0b4 = &obj->f44;
        D_8010c09c = &obj->f4C;
        D_8010c0ac = &obj->f58;
        D_8010c0a8 = &obj->f54;
        obj->f3C = 0;
        obj->f44 = 0;
        obj->f48 = 0;
        obj->f4C = 0;
        obj->f50 = 0;
        obj->f54 = 0;
        obj->f58 = 0;
        D_8010ec8c.count = 0x40;
        D_80107fa8.count = 0x40;
        obj->f2C |= 0xC0000000;
        obj->flags |= 0x10;
    } else {
        obj->f2C &= ~0x40000000;
    }

    objFlags = obj->flags;
    dl = func_80008338();
    D_8010f850 = dl;
    obj->solidDL = dl;
    obj->transDL = NULL;

    D_80107ff0[D_8011a864].dl = dl;
    D_80107ff0[D_8011a864].mat = D_8010f854;
    D_80107ff0[D_8011a864].obj = obj;
    D_8011a864++;

    D_8010f850 = func_8000b63c(dl, objFlags, &sp18, &sp19);
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xB7000000, 0x2200);

    prevTex = 0xFFFF;
    for (tile = obj->tiles; tile != NULL; tile = tile->next) {
        if (prevTex != tile->texIdx) {
            TexEntry *te = (TexEntry *)(tile->texIdx * 4 + D_8010c034);
            if (te->flags & 1) {
                texSize = func_8001db88(te->texId);
            } else {
                texSize = 0;
            }
            func_8000b8a4(tile->texIdx, objFlags, 0, &sp19, &sp18);
            prevTex = tile->texIdx;
        }
        if (D_8010f850 + 5 > D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = func_80008338();
        }
        if (tile->lod == 2 && tile->f16 == 0 && tile->lod1 == 2 && tile->lod2 == 2 && tile->lod3 == 2 && tile->lod4 == 2 && ((tile->f18 | tile->f1A) | tile->f1C | tile->f1E) == 0) {
            s8 *h = tile->heights;
            u8 *c = tile->colors;
            u32 *cmd = (u32 *)D_8010f850;
            cmd[0] = 0x05000000 | ((tile->gridSize & 0xFF) << 16) | ((tile->flags & 1) ? 0x300 : 0x200);
            cmd[1] = (h[0] << 20) | ((h[4] << 4) & 0xFFFF);
            cmd[2] = (h[20] << 20) | ((h[24] << 4) & 0xFFFF);
            cmd[3] = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
            cmd[4] = (c[16] << 24) | (c[17] << 16) | (c[18] << 8) | c[19];
            cmd[5] = (c[80] << 24) | (c[81] << 16) | (c[82] << 8) | c[83];
            cmd[6] = (c[96] << 24) | (c[97] << 16) | (c[98] << 8) | c[99];
            cmd[7] = ((texSize - 1) << 5) & 0xFFFF;
            cmd[8] = (tile->x << 16) | tile->y;
            cmd[9] = (tile->z << 16) | ((tile->f22 << 2) & 0xFFFF);
        } else {
            s32 gs = (u16)tile->gridSize;
            u8 ss = tile->stepShift;
            u32 *cmd;
            s32 step;
            u32 w0 = 0x05000000 | ((gs & 0xFF) << 16) | ((ss & 0xF) << 12) | ((tile->flags & 1) << 8) | tile->lod;
            cmd = (u32 *)D_8010f850;
            cmd[0] = w0;
            cmd[1] = (tile->lod1 << 24) | (tile->lod2 << 16) | (tile->lod3 << 8) | tile->lod4;
            cmd[2] = (u32)tile->heights;
            cmd[3] = (u32)tile->colors;
            step = ((gs - 1) >> ss) + 1;
            cmd[4] = (((u16)tile->gridSize * (u16)tile->gridSize) << 16) | ((step * step * 4) & 0xFFFF);
            cmd[5] = (tile->f16 << 16) | tile->f18;
            cmd[6] = (tile->f1A << 16) | tile->f1C;
            cmd[7] = (tile->f1E << 16) | ((((texSize - 1) << (tile->lod + 5)) / ((u16)tile->gridSize - 1)) & 0xFFFF);
            cmd[8] = (tile->x << 16) | tile->y;
            cmd[9] = (tile->z << 16) | ((tile->f22 << tile->lod) & 0xFFFF);
        }
        {
            Gfx *cur = D_8010f850;
            if (obj->f2C & 0x40000000) {
                if (D_80107fa8.count >= 64) {
                    D_80107fa8.list = func_80008580();
                    D_80107fa8.count = 0;
                }
                D_80107fa8.list[D_80107fa8.count++] = cur;
            }
        }
        D_8010f850 += 5;
    }

    CHECK_DL(D_8010f850);
    {
        Gfx *g = D_8010f850++;
        g->w0 = 0xB8000000;
        g->w1 = 0;
    }
    if (obj->f2C & 0x40000000) {
        if (D_80107fa8.count >= 64) {
            D_80107fa8.list = func_80008580();
            D_80107fa8.count = 0;
        }
        D_80107fa8.list[D_80107fa8.count++] = NULL;
    }
    func_80008020();
    return 1;
}
