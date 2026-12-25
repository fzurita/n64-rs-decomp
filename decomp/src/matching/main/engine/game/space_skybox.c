/* Merged Pure-C TU: main/engine/game/space_skybox (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    u16 prev;
    u16 next;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 items[5];
    u16 flags;
    s16 state;
    u8 pad18[6];
    u16 unk1E;
    u8 pad20[0x15];
    s8 unk35;
    u8 pad36[0xA];
    s16 unk40;
    s16 unk42;
    s32 unk44;
    ColorRGBA *unk48;
    u16 pad4C;
    s16 unk4E;
    u8 pad50[4];
    ColorRGBA colors[25];
} ThingB8;
typedef struct {
    u16 prev;
    u16 next;
    u16 matId;
    u16 texId;
    u16 f8;
    u16 fA;
} TexSlot;
typedef struct {
    u8 *mips[8];
    u8 *pal;
    char *name;
    s16 w;
    s16 h;
    u8 f2C;
    u8 f2D;
    u16 flags;
    u8 pad30[4];
    s16 matF0;
    f32 matF4;
    f32 matF8;
    s32 matFC;
    s8 matF10;
    u8 pad45[3];
    char nameBuf[16];
    u8 pixels[0x1000];
    u8 palData[0x300];
    u8 pad1358[0x14];
} TempTexBuf;
typedef struct {
    u8 pad0[0x1C];
    u8 id;
    u8 pad1D[3];
} CacheReq;
typedef struct {
    u16 prev;
    u16 next;
    s32 unk4;
    s32 unk8;
} NodeC;
typedef struct {
    u8 pad0[3];
    s8 minY;
    s8 maxY;
    u8 pad5[0x19];
} TileInfo;
typedef struct {
    u16 *grid;
    TileInfo *tiles;
    u16 *cells;
    u8 padC[4];
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} WorldMap;
typedef struct {
    u16 prev;
    u16 next;
    u16 pad4;
    u16 pad6;
    void *ptr;
} LinkNode;
typedef struct {
    u16 pad0;
    u16 lruNext;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 slots[5];
    u16 flags;
    u16 f16;
    s16 tx;
    s16 tz;
    u16 pad1C;
    u16 linkIdx;
    u8 pad20[0x30];
    f32 midY;
    u8 pad54[0x64];
} CacheTile;
typedef struct {
    u8 pad0[8];
    u16 *map;
    u8 padC[0x2C];
    u16 width;
    u16 height;
} MapState;
typedef struct {
    u8 pad0[8];
    void *obj;
} NodeC_u4;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 padA[0xA];
    u16 f14;
    u16 f16;
    s16 f18;
    s16 f1A;
    u8 pad1C[0x9C];
} ThingB8_u4;
typedef struct {
    u16 anim;
    u8 flags;
    u8 minH;
    u8 maxH;
    s8 h[25];
} TileRec;
typedef struct {
    u16 *tiles;
    TileRec *recs;
    u16 *omap;
    u16 *tcache;
    u8 pad10[0x28];
    u16 width;
} WorldMap_u5;
typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 cell;
    void *data;
} MapNode;
typedef struct {
    u16 prev;
    u16 next;
    u16 prevCopy;
    u16 nextCopy;
    u16 owner;
    u8 pad0A[10];
    u16 flags;
    u16 index;
    s16 x;
    s16 z;
    u16 anim;
    u16 mapNode;
    u8 pad20[16];
    u8 edgeLod[4];
    u8 lod;
    u8 pad35;
    s16 morph[5];
    u32 pad40;
    s8 *heights;
    u32 pad48;
    u16 material;
    u8 pad4E[9];
    u8 baked03;
    u8 pad58[96];
} CachedTile;
typedef struct {
    u16 prev;
    u16 next;
    u16 material;
    u16 pad06;
    u16 codeIdx;
    u8 ready;
    u8 pad0B;
} TexSlot_u5;
typedef struct {
    u8 pad0[20];
    TexSlot_u5 *slot;
    u32 texId;
    u32 pad1C;
} DmaReq;
typedef struct {
    u16 prev;
    u16 next;
    u8 pad4[0xB8 - 4];
} ThingB8_u6;
typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    u16 pad8;
    s8 unkA;
} TexInfo;
typedef struct {
    u8 pad0[0x14];
    TexInfo *info;
    s32 offset;
    u8 slot;
} ReqItem;

extern s32 D_801281e0;
extern u16 D_80128628;
extern s32 D_80128630;
extern s32 D_80128640;
extern s32 D_80128614;
extern u16 D_80128616;
extern s32 D_80128618;
extern s32 D_801288cc;
extern u16 D_80127b90;
extern s32 D_80091fa0;

extern void *heap_alloc(s32, s32);
extern s32 drive_ring_post_open(s32, s32, s32, const char *, s32);
extern s32 engine_task_alloc(s32, s32, s32, void *);
extern void engine_task_start(s32);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern u16 hal_TexGetPalette(u16);
extern u32 get_palette_texel_cursor_gap(void);
extern s32 sprintf(char *, const char *, ...);
extern void drive_completion_release(void *, void *, DmaReq *, s32);
extern s32 gsys_UnloadResource();
extern s32 engine_task_destroy();
extern u8 drive_ring_post_read(s32, s32, s32, s32, s32, void *);
extern ReqItem *drive_sync_wait_result(s32);
extern void *hal_MaterialLockTexels(u16);
extern void hal_MaterialUnlockTexels(u16, void *);
extern s32 *hal_PaletteLock(u16);
extern void hal_PaletteUnlock(u16, s32 *);
ThingB8_u4 *TileCache_GetOutside(s32 arg0, s32 arg1);
void TileCache_Touch(CachedTile *t, f32 use);
void TileTexCache_WorkerThread(s32 *arg0);

void TileCache_Init(s32 arg0) {
    extern s16 *D_8012861c;
    extern void *D_80128624;
    extern ThingB8 *D_8012862c;
    extern u8 *D_80128638[2];

    s32 i;
    s32 j;
    s32 off;
    u8 *buf;
    ThingB8 *t;

    D_8012862c = (ThingB8 *)heap_alloc(arg0 * sizeof(ThingB8), 0);
    D_801281e0 = arg0;
    for (i = 0; i < arg0; i++) {
        D_8012862c[i].state = i;
    }
    off = 5 * sizeof(ThingB8);
    for (i = 5; i < arg0; i++) {
        t = (ThingB8 *)((u8 *)D_8012862c + off);
        t->prev = i - 1;
        t->next = i + 1;
        t->unk1E = 0xFFFF;
        t->unk4 = 0xFFFF;
        t->unk6 = 0xFFFF;
        t->unk8 = 0xFFFF;
        t->unk48 = t->colors;
        t->unk35 = 0;
        t->unk4E = 0;
        t->unk40 = 5;
        t->unk42 = 0x80;
        for (j = 24; j >= 0; j--) {
            t->colors[j].a = 0xFF;
        }
        t->items[4] = 0;
        t->items[3] = 0;
        t->items[2] = 0;
        t->items[1] = 0;
        t->items[0] = 0;
        off += sizeof(ThingB8);
    }
    if (((u32)off << 1) & 1U) { do { do { D_801281e0 = off; D_80128640 = off; } while (0); } while (0); }
    D_8012862c[5].prev = 3;
    D_8012862c[arg0 - 1].next = 4;
    for (i = 0; i < 3; i++) {
        D_8012862c[i].next = 0xFFFF;
        D_8012862c[i].prev = 0xFFFF;
        D_8012862c[i].unk4 = 0xFFFF;
        D_8012862c[i].unk6 = 0xFFFF;
        D_8012862c[i].unk8 = 0xFFFF;
    }
    t = &D_8012862c[3];
    t->next = 5;
    D_8012862c[3].prev = 0xFFFF;
    t->unk4 = 0xFFFF;
    t->unk6 = 0xFFFF;
    t->unk8 = 0xFFFF;
    t = &D_8012862c[4];
    D_8012862c[4].prev = arg0 - 1;
    t->next = 0xFFFF;
    t->unk4 = 0xFFFF;
    t->unk6 = 0xFFFF;
    t->unk8 = 0xFFFF;
    D_80128640 = arg0 * 2;
    D_80128624 = heap_alloc((arg0 * 8 + D_80128640 + 1) * 12, 0);
    D_8012861c = (s16 *)heap_alloc(D_80128640 * 2, 0);
    for (i = 0; i < D_80128640; i++) {
        D_8012861c[i] = i * 5 + 1;
    }
    D_80128628 = D_80128640;
    D_80128630 = arg0 / 10;
    buf = (u8 *)heap_alloc(D_80128630 * 200, 0);
    D_80128638[0] = buf;
    D_80128638[1] = buf + D_80128630 * 100;
}

void TileTexCache_Init(u32 arg0) {
    extern void heap_free(void *);
    extern TexSlot *D_801281e4;
    extern CacheReq D_801281f0[32];
    extern u8 D_801285f0[32];
    extern s32 D_80128610;
    extern s32 D_801294f0;

    s32 i;
    TempTexBuf *buf;

    D_80128614 = ((get_palette_texel_cursor_gap() - arg0) / 2112U) + 4;
    D_801281e4 = (TexSlot *)heap_alloc(D_80128614 * sizeof(TexSlot), 0);

    for (i = 5; i < D_80128614; i++) {
        D_801281e4[i].prev = i - 1;
        D_801281e4[i].next = i + 1;
    }

    D_801281e4[5].prev = 3;
    D_801281e4[D_80128614 - 1].next = 4;

    for (i = 0; i < 3; i++) {
        D_801281e4[i].next = 0xFFFF;
        D_801281e4[i].prev = 0xFFFF;
    }

    D_801281e4[3].prev = 0xFFFF;
    D_801281e4[3].next = 5;
    D_801281e4[4].prev = D_80128616 - 1;
    D_801281e4[4].next = 0xFFFF;

    buf = (TempTexBuf *)heap_alloc(sizeof(TempTexBuf), 0);
    {
        u8 *p = (u8 *)buf + 0xFFF;
        for (i = 0xFFF; i >= 0; i--, p--) {
            p[0x58] = i;
        }
    }
    for (i = 0; i < 0x100; i++) {
        buf->palData[i * 3 + 0] = buf->palData[i * 3 + 1] = buf->palData[i * 3 + 2] = i * 16;
    }

    buf->matF0 = 1;
    buf->matF10 = 1;
    buf->f2C = 1;
    buf->mips[0] = buf->pixels;
    buf->h = 64;
    buf->w = 64;
    buf->flags = 16;
    buf->pal = buf->palData;
    buf->matFC = 0;
    buf->name = buf->nameBuf;
    buf->matF4 = 0.2f;
    buf->matF8 = 1.0f;

    for (i = 5; i < D_80128614; i++) {
        sprintf(buf->nameBuf, "ltex_cache_%d", i);
        D_801281e4[i].matId = hal_MaterialCreateAuto(&buf->matF0, buf, 0);
        D_801281e4[i].texId = hal_TexGetPalette(D_801281e4[i].matId);
        D_801281e4[i].f8 = 0xFFFF;
    }

    heap_free(buf);
    D_80128618 = drive_ring_post_open(D_801294f0, 0, D_801288cc, "level/tex", 0);

    for (i = 0; i < 32; i++) {
        D_801285f0[i] = 0;
        D_801281f0[i].id = i;
    }

    D_80128610 = engine_task_alloc(0x42, 0x800, 10, TileTexCache_WorkerThread);
    engine_task_start(D_80128610);
    get_palette_texel_cursor_gap();
}

void TileTexCache_Reset(void) {
    extern NodeC *D_801281e4;

    s32 i;

    for (i = 5; i < D_80128614; i++) {
        D_801281e4[i].prev = i - 1;
        D_801281e4[i].next = i + 1;
    }
    D_801281e4[5].prev = 3;
    D_801281e4[D_80128614 - 1].next = 4;
    for (i = 0; i < 3; i++) {
        D_801281e4[i].next = 0xFFFF;
        D_801281e4[i].prev = 0xFFFF;
    }
    D_801281e4[3].prev = 0xFFFF;
    D_801281e4[3].next = 5;
    D_801281e4[4].prev = D_80128614 - 1;
    D_801281e4[4].next = 0xFFFF;
}

void *TileCache_Get(s32 arg0, s32 arg1, s32 arg2) {
    extern WorldMap D_80127990;
    extern LinkNode *D_80127b9c;
    extern u16 *D_8012861c;
    extern CacheTile *D_8012862c;

    s32 cellIdx;
    u16 head;

    if (arg0 < 0 || arg0 >= D_80127990.width || arg1 < 0 || arg1 >= D_80127990.height) {
        return TileCache_GetOutside(arg0, arg1);
    }

    cellIdx = arg0 + arg1 * D_80127990.width;
    head = D_80127990.cells[cellIdx];
    {
        u32 h = head;
        if (h != 0xFFFF) {
            if ((head & 0x8000) && arg2 != 0) {
                return D_80127b9c[h & 0x7FFF].ptr;
            }
        }
    }

    if ((D_80127990.grid[cellIdx] & 0x1FFF) == 0xFFFF) {
        return NULL;
    }

    {
        CacheTile *tile = &D_8012862c[D_8012862c[3].lruNext];
        while (tile->f6 != 0xFFFF && tile->f8 == 0xFFFF) {
            tile = &D_8012862c[tile->lruNext];
        }

        if (tile->f16 == 4 || D_80127b90 == 0xFFFF) {
            return NULL;
        }

        if (tile->linkIdx != 0xFFFF) {
            if (tile->flags & 0x20) {
                if (tile->f4 != 0xFFFF) {
                    u16 f4 = tile->f4;
                    D_8012862c[f4].f6 = tile->f6;
                }
                if (tile->f6 != 0xFFFF) {
                    u16 f6 = tile->f6;
                    D_8012862c[f6].f4 = tile->f4;
                }
                for (head = 0; head < 5; head++) {
                    tile->slots[head] = 0;
                }
            } else {
                head = tile->linkIdx;

                if (D_80127b9c[head].prev != 0xFFFF) {
                    D_80127b9c[D_80127b9c[head].prev].next = D_80127b9c[head].next;
                } else {
                    D_80127990.cells[tile->tx + tile->tz * D_80127990.width] = D_80127b9c[head].next;
                }
                if (D_80127b9c[head].next != 0xFFFF) {
                    D_80127b9c[D_80127b9c[head].next].prev = D_80127b9c[head].prev;
                }
                D_80127b9c[D_80127b90].prev = head;
                D_80127b9c[head].next = D_80127b90;
                D_80127b90 = head;

                if (!(tile->flags & 0x40)) {
                    for (head = 0; tile->slots[head] != 0 && head < 5; head++) {
                        D_8012861c[D_80128628++] = tile->slots[head];
                        tile->slots[head] = 0;
                    }
                } else {
                    for (head = 0; head < 5; head++) {
                        tile->slots[head] = 0;
                    }
                }
            }
            tile->linkIdx = 0xFFFF;
        }

        tile->tx = arg0;
        tile->tz = arg1;
        {
            TileInfo *ti = &D_80127990.tiles[D_80127990.grid[cellIdx] & 0x1FFF];
            tile->midY = ((f32)ti->minY + (f32)(ti->maxY - ti->minY) * 0.5f) * D_80127990.scaleY * 0.00390625f * 0.5f;
            tile->flags = 3;
        }
        return tile;
    }
}

#define CLAMP_X(x) ((x) < 0 ? 0 : ((x) >= D_80127990.width ? D_80127990.width - 1 : (x)))
#define CLAMP_Y(y) ((y) < 0 ? 0 : ((y) >= D_80127990.height ? D_80127990.height - 1 : (y)))
ThingB8_u4 *TileCache_GetOutside(s32 arg0, s32 arg1) {
    extern MapState D_80127990;
    extern NodeC_u4 *D_80127b9c;
    extern ThingB8_u4 *D_8012862c;

    s32 x;
    s32 y;
    ThingB8_u4 *base;
    u16 tile;
    u32 t32;

    if (arg0 < 0) {
        x = 0;
        y = CLAMP_Y(arg1);
    } else if (arg0 >= D_80127990.width) {
        x = D_80127990.width - 1;
        y = CLAMP_Y(arg1);
    } else if (arg1 < 0) {
        x = CLAMP_X(arg0);
        y = 0;
    } else {
        x = CLAMP_X(arg0);
        y = D_80127990.height - 1;
    }

    tile = D_80127990.map[x + y * D_80127990.width];
    t32 = tile;
    if (t32 != 0xFFFF && (tile & 0x8000)) {
        u16 idx;
        ThingB8_u4 *cur;

        base = (ThingB8_u4 *)D_80127b9c[t32 & 0x7FFF].obj;
        idx = base->f6;

        while (idx != 0xFFFF) {
            cur = &D_8012862c[idx];
            if (cur->f18 == arg0 && cur->f1A == arg1) {
                break;
            }
            idx = cur->f6;
        }
        if (idx != 0xFFFF) {
            return cur;
        }

        if (((u32)base << 1) & 1U) { do { do { base->f0 = 0; base->f2 = 0; } while (0); } while (0); }
        TileCache_Touch(base, 1.0f);
        cur = TileCache_Get(x, y, 0);
        if (cur != NULL) {
            cur->f18 = arg0;
            cur->f1A = arg1;
            cur->f14 |= 0x20;
            if ((cur->f6 = base->f6) != 0xFFFF) {
                D_8012862c[base->f6].f4 = cur->f16;
            }
            cur->f8 = base->f16;
            cur->f4 = cur->f8;
            base->f6 = cur->f16;
            if (((u32)cur << 1) & 1U) { cur->f0 = 0; }
            return cur;
        }
        return NULL;
    } else {
        base = TileCache_Get(x, y, 1);
        if (base != NULL) {
            if (((u32)base << 1) & 1U) { do { do { base->f0 = 0; base->f2 = 0; } while (0); } while (0); }
        TileCache_Touch(base, 1.0f);
            return TileCache_GetOutside(arg0, arg1);
        }
        return NULL;
    }
}

void TileCache_Touch(CachedTile *t, f32 use) {
    extern WorldMap_u5 D_80127990;
    extern MapNode *D_80127b9c;
    extern TexSlot_u5 *D_801281e4;
    extern DmaReq D_801281f0[32];
    extern u8 D_801285f0[32];
    extern void *D_80128610;
    extern CachedTile *D_8012862c;
    extern void *D_801294f0;

    u32 cell;
    u16 n;
    if (use < 0.8f && (t->prev == 3 || use < 0.5f)) {
        return;
    }

    if (t->mapNode != 0xFFFF) {
        if (t->next != 0xFFFF) {
            D_8012862c[t->next].prev = t->prev;
        }
        D_8012862c[t->prev].next = t->next;
        t->next = D_8012862c[0].next;
        if (t->next != 0xFFFF) {
            D_8012862c[t->next].prev = t->index;
        }
        t->prev = 0;
        D_8012862c[0].next = t->index;
        if (t->flags & 0x20) {
            TileCache_Touch(&D_8012862c[t->owner], 1.0f);
        }
    } else {
        TileRec *rec;
        cell = t->x + t->z * D_80127990.width;
        n = D_80127b90;

        D_8012862c[t->next].prev = t->prev;
        D_8012862c[t->prev].next = t->next;
        t->next = D_8012862c[0].next;
        if (t->next != 0xFFFF) {
            D_8012862c[t->next].prev = t->index;
        }
        t->prev = 0;
        D_8012862c[0].next = t->index;

        if (t->flags & 0x20) {
            CachedTile *owner = &D_8012862c[t->owner];
            cell = owner->x + owner->z * D_80127990.width;
            t->mapNode = owner->mapNode;
            TileCache_Touch(owner, 1.0f);
        } else {
            u16 next;
            t->owner = 0xFFFF;
            t->nextCopy = 0xFFFF;
            t->prevCopy = 0xFFFF;
            next = D_80127b9c[n].next;
            if (next != 0xFFFF) {
                D_80127b9c[next].prev = D_80127b9c[n].prev;
            }
            next = D_80127b9c[n].prev;
            if (next != 0xFFFF) {
                D_80127b9c[next].next = D_80127b9c[n].next;
            } else {
                D_80127b90 = D_80127b9c[n].next;
            }
            D_80127b9c[n].next = D_80127990.omap[cell];
            if (D_80127b9c[n].next != 0xFFFF) {
                D_80127b9c[D_80127990.omap[cell]].prev = n;
            }
            D_80127b9c[n].prev = 0xFFFF;
            D_80127b9c[n].kind = 0;
            do { do { D_80127b9c[n].cell = (u16)cell; } while (0); } while (0);
            D_80127990.omap[cell] = n | 0x8000;
            D_80127b9c[n].data = t;
            t->mapNode = n;
        }

        rec = &D_80127990.recs[D_80127990.tiles[cell] & 0x1FFF];
        if (D_80127990.tiles[cell] & 0x8000) {
            t->flags |= 4;
        }
        if (D_80127990.tiles[cell] & 0x4000) {
            t->flags |= 8;
        }
        if (rec->flags & 8) {
            t->flags |= 0x40;
        }
        if (rec->flags & 0x10) {
            t->flags |= 0x80;
        }
        t->lod = 0;
        t->edgeLod[3] = 0;
        t->edgeLod[2] = 0;
        t->edgeLod[1] = 0;
        t->edgeLod[0] = 0;
        t->morph[4] = 0;
        t->morph[3] = 0;
        t->morph[2] = 0;
        t->morph[1] = 0;
        t->morph[0] = 0;
        t->heights = rec->h;
        t->baked03 = 1;
        t->material = 0;
        t->anim = rec->anim;
    }

    {
        u16 anim = t->anim;
        u32 anim2 = anim * 2;
        if (anim != 0xFFFF) {
            u16 slotIdx;
            TexSlot_u5 *s;
            n = anim2;
        if (D_80127990.tcache[n] & 0x8000) {
            if (anim2 & 1) {
                u32 q0 = t->flags;
                u32 q1 = t->index;
                do {
                    if (q0 != 0xFFFF && q1 != 0xFFFF) {
                        D_80127990.tcache[n] = (u16)(D_80127990.tcache[n] + q0 + q1 + (anim2 ^ (anim2 >> 1) ^ (anim2 >> 2) ^ (anim2 >> 3) ^ (anim2 >> 4)));
                    }
                } while (0);
                return;
            }
            D_80127990.tcache[n] |= 0x4000;
            n = (D_80127990.tcache[n] & 0x3FFF) * 2;
            if (D_80127990.tcache[n | 1] != 0xFFFF) {
                s = &D_801281e4[D_80127990.tcache[n | 1] & 0x3FFF];
                if (s->ready != 0) {
                    do { D_80127990.tcache[(t->anim * 2) | 1] = s->material; } while (0);
                }
            }
        }
        slotIdx = D_80127990.tcache[n | 1];
        if (slotIdx != 0xFFFF) {
            s = &D_801281e4[slotIdx & ~0xC000];
            if (s->ready != 0) {
                if (s->next != 0xFFFF) {
                    D_801281e4[s->next].prev = s->prev;
                }
                D_801281e4[s->prev].next = s->next;
                s->next = D_801281e4[0].next;
                if (s->next != 0xFFFF) {
                    D_801281e4[s->next].prev = slotIdx;
                }
                s->prev = 0;
                D_801281e4[0].next = slotIdx;
                t->material = s->material;
            }
        } else {
            u16 victimIdx;
            cell = 0;
            while (cell < 32 && D_801285f0[cell] != 0) {
                cell++;
            }
            victimIdx = D_801281e4[3].next;
            if (victimIdx != 4 && cell < 32) {
                s = &D_801281e4[victimIdx];
                D_80127990.tcache[n | 1] = victimIdx;
                if (s->codeIdx != 0xFFFF) {
                    D_80127990.tcache[s->codeIdx | 1] = 0xFFFF;
                }
                D_801281e4[s->next].prev = s->prev;
                D_801281e4[s->prev].next = s->next;
                s->next = D_801281e4[0].next;
                if (s->next != 0xFFFF) {
                    D_801281e4[s->next].prev = victimIdx;
                }
                s->prev = 0;
                D_801281e4[0].next = victimIdx;
                s->codeIdx = n;
                s->ready = 0;
                D_801285f0[cell] = 1;
                D_801281f0[cell].slot = s;
                D_801281f0[cell].texId = D_80127990.tcache[s->codeIdx];
                drive_completion_release(D_801294f0, D_80128610, &D_801281f0[cell], 0);
                D_80091fa0++;
            }
        }
    }
    }
}

void TileCache_Age(void) {
    extern NodeC *D_801281e4;
    extern ThingB8_u6 *D_8012862c;

    u16 id;
    s32 i;

    id = D_8012862c[2].next;
    if (id != 0xFFFF) {
        D_8012862c[id].prev = D_8012862c[4].prev;
        D_8012862c[D_8012862c[4].prev].next = id;
        while (D_8012862c[id].next != 0xFFFF) {
            id = D_8012862c[id].next;
        }
        D_8012862c[id].next = 4;
        D_8012862c[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        D_8012862c[i].next = D_8012862c[i - 1].next;
        if (D_8012862c[i].next != 0xFFFF) {
            D_8012862c[D_8012862c[i].next].prev = i;
        }
    }
    D_8012862c[0].next = 0xFFFF;

    id = D_801281e4[2].next;
    if (id != 0xFFFF) {
        D_801281e4[id].prev = D_801281e4[4].prev;
        D_801281e4[D_801281e4[4].prev].next = id;
        while (D_801281e4[id].next != 0xFFFF) {
            id = D_801281e4[id].next;
        }
        D_801281e4[id].next = 4;
        D_801281e4[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        D_801281e4[i].next = D_801281e4[i - 1].next;
        if (D_801281e4[i].next != 0xFFFF) {
            D_801281e4[D_801281e4[i].next].prev = i;
        }
    }
    D_801281e4[0].next = 0xFFFF;
}

void TileCache_Free(void) {
    extern s32 heap_free();
    extern s32 D_8012861c;
    extern s32 D_80128624;
    extern s32 D_8012862c;
    extern s32 D_80128638;

    heap_free(D_8012862c);
    heap_free(D_80128624);
    heap_free(D_8012861c);
    heap_free(D_80128638);
}

void TileTexCache_Free(void) {
    extern s32 heap_free();
    extern s32 D_801281e4;
    extern s32 D_80128610;
    extern s32 D_801294f0;

    heap_free(D_801281e4);
    engine_task_destroy(D_80128610);
    gsys_UnloadResource(D_801294f0, D_80128618);
}

void TileTexCache_WorkerThread(s32 *arg0) {
    extern u8 D_801285f0[];

    while (1) {
        ReqItem *req = drive_sync_wait_result(*arg0);
        s32 *buf1 = (s32 *)hal_MaterialLockTexels(req->info->unk4);
        s32 *buf2 = hal_PaletteLock(req->info->unk6);
        s32 i;
        s32 sz = 0x820;

        drive_ring_post_read(*arg0, 0, D_80128618, req->offset * 0x820, sz, buf1);
        for (i = 0; i < 8; i++) {
            buf2[i] = buf1[0x200 + i];
        }
        hal_MaterialUnlockTexels(req->info->unk4, buf1);
        hal_PaletteUnlock(req->info->unk6, buf2);
        req->info->unkA = 1;
        D_801285f0[req->slot] = 0;
    }
}
