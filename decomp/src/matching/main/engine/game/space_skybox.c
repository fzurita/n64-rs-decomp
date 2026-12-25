/* Merged Pure-C TU: main/engine/game/space_skybox (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    u16 prev;
    u16 next;
    u16 prevCopy;
    u16 nextCopy;
    u16 owner;
    u16 norm[5];
    u16 flags;
    s16 index;
    u8 pad18[6];
    u16 mapNode;
    u8 pad20[0x15];
    s8 colorShift;
    u8 pad36[0xA];
    s16 samplesPerSide;
    s16 patchSize;
    s32 heights;
    ColorRGBA *colorsPtr;
    u16 pad4C;
    s16 sortFlags;
    u8 pad50[4];
    ColorRGBA colors[25];
} CachedTileInit;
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
    s32 matTexWord;
    s32 codeStateWord;
} TexSlotLink;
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
} MapNodeObj;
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
} CachedTileCopy;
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
} WorldMapTouch;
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
} TileTexSlot;
typedef struct {
    u8 pad0[20];
    TileTexSlot *slot;
    u32 texId;
    u32 pad1C;
} DmaReq;
typedef struct {
    u16 prev;
    u16 next;
    u8 pad4[0xB8 - 4];
} CachedTileLink;
typedef struct {
    u8 pad0[4];
    u16 matId;
    u16 palId;
    u16 pad8;
    s8 ready;
} TexInfo;
typedef struct {
    u8 pad0[0x14];
    TexInfo *info;
    s32 offset;
    u8 slot;
} ReqItem;

extern s32 g_TilePoolCount;
extern u16 g_CnormFreeCount;
extern s32 g_DynColorMax;
extern s32 g_CnormCount;
extern s32 g_TileTexCacheCount;
extern u16 g_TileTexCacheCountLo;
extern s32 g_TileTexFileHandle;
extern s32 g_data_drive;
extern u16 g_MapNodeFree;
extern s32 g_space_dust_expired_cnt;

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
CachedTileCopy *TileCache_GetOutside(s32 arg0, s32 arg1);
void TileCache_Touch(CachedTile *t, f32 use);
void TileTexCache_WorkerThread(s32 *arg0);

void TileCache_Init(s32 arg0) {
    extern s16 *cnorm_free;
    extern void *cnorm_pool;
    extern CachedTileInit *cached_tiles_pool;
    extern u8 *tile_dcol_bufs[2];

    s32 i;
    s32 j;
    s32 off;
    u8 *buf;
    CachedTileInit *t;

    cached_tiles_pool = (CachedTileInit *)heap_alloc(arg0 * sizeof(CachedTileInit), 0);
    g_TilePoolCount = arg0;
    for (i = 0; i < arg0; i++) {
        cached_tiles_pool[i].index = i;
    }
    off = 5 * sizeof(CachedTileInit);
    for (i = 5; i < arg0; i++) {
        t = (CachedTileInit *)((u8 *)cached_tiles_pool + off);
        t->prev = i - 1;
        t->next = i + 1;
        t->mapNode = 0xFFFF;
        t->prevCopy = 0xFFFF;
        t->nextCopy = 0xFFFF;
        t->owner = 0xFFFF;
        t->colorsPtr = t->colors;
        t->colorShift = 0;
        t->sortFlags = 0;
        t->samplesPerSide = 5;
        t->patchSize = 0x80;
        for (j = 24; j >= 0; j--) {
            t->colors[j].a = 0xFF;
        }
        t->norm[4] = 0;
        t->norm[3] = 0;
        t->norm[2] = 0;
        t->norm[1] = 0;
        t->norm[0] = 0;
        off += sizeof(CachedTileInit);
    }
    if (((u32)off << 1) & 1U) { do { do { g_TilePoolCount = off; g_CnormCount = off; } while (0); } while (0); }
    cached_tiles_pool[5].prev = 3;
    cached_tiles_pool[arg0 - 1].next = 4;
    for (i = 0; i < 3; i++) {
        cached_tiles_pool[i].next = 0xFFFF;
        cached_tiles_pool[i].prev = 0xFFFF;
        cached_tiles_pool[i].prevCopy = 0xFFFF;
        cached_tiles_pool[i].nextCopy = 0xFFFF;
        cached_tiles_pool[i].owner = 0xFFFF;
    }
    t = &cached_tiles_pool[3];
    t->next = 5;
    cached_tiles_pool[3].prev = 0xFFFF;
    t->prevCopy = 0xFFFF;
    t->nextCopy = 0xFFFF;
    t->owner = 0xFFFF;
    t = &cached_tiles_pool[4];
    cached_tiles_pool[4].prev = arg0 - 1;
    t->next = 0xFFFF;
    t->prevCopy = 0xFFFF;
    t->nextCopy = 0xFFFF;
    t->owner = 0xFFFF;
    g_CnormCount = arg0 * 2;
    cnorm_pool = heap_alloc((arg0 * 8 + g_CnormCount + 1) * 12, 0);
    cnorm_free = (s16 *)heap_alloc(g_CnormCount * 2, 0);
    for (i = 0; i < g_CnormCount; i++) {
        cnorm_free[i] = i * 5 + 1;
    }
    g_CnormFreeCount = g_CnormCount;
    g_DynColorMax = arg0 / 10;
    buf = (u8 *)heap_alloc(g_DynColorMax * 200, 0);
    tile_dcol_bufs[0] = buf;
    tile_dcol_bufs[1] = buf + g_DynColorMax * 100;
}

void TileTexCache_Init(u32 arg0) {
    extern void heap_free(void *);
    extern TexSlot *g_TileTexCacheSlots;
    extern CacheReq g_TileTexCacheReqs[32];
    extern u8 g_TileTexCacheReqBusy[32];
    extern s32 g_TileTexCacheTask;
    extern s32 g_GameThreadId;

    s32 i;
    TempTexBuf *buf;

    g_TileTexCacheCount = ((get_palette_texel_cursor_gap() - arg0) / 2112U) + 4;
    g_TileTexCacheSlots = (TexSlot *)heap_alloc(g_TileTexCacheCount * sizeof(TexSlot), 0);

    for (i = 5; i < g_TileTexCacheCount; i++) {
        g_TileTexCacheSlots[i].prev = i - 1;
        g_TileTexCacheSlots[i].next = i + 1;
    }

    g_TileTexCacheSlots[5].prev = 3;
    g_TileTexCacheSlots[g_TileTexCacheCount - 1].next = 4;

    for (i = 0; i < 3; i++) {
        g_TileTexCacheSlots[i].next = 0xFFFF;
        g_TileTexCacheSlots[i].prev = 0xFFFF;
    }

    g_TileTexCacheSlots[3].prev = 0xFFFF;
    g_TileTexCacheSlots[3].next = 5;
    g_TileTexCacheSlots[4].prev = g_TileTexCacheCountLo - 1;
    g_TileTexCacheSlots[4].next = 0xFFFF;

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

    for (i = 5; i < g_TileTexCacheCount; i++) {
        sprintf(buf->nameBuf, "ltex_cache_%d", i);
        g_TileTexCacheSlots[i].matId = hal_MaterialCreateAuto(&buf->matF0, buf, 0);
        g_TileTexCacheSlots[i].texId = hal_TexGetPalette(g_TileTexCacheSlots[i].matId);
        g_TileTexCacheSlots[i].f8 = 0xFFFF;
    }

    heap_free(buf);
    g_TileTexFileHandle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, "level/tex", 0);

    for (i = 0; i < 32; i++) {
        g_TileTexCacheReqBusy[i] = 0;
        g_TileTexCacheReqs[i].id = i;
    }

    g_TileTexCacheTask = engine_task_alloc(0x42, 0x800, 10, TileTexCache_WorkerThread);
    engine_task_start(g_TileTexCacheTask);
    get_palette_texel_cursor_gap();
}

void TileTexCache_Reset(void) {
    extern TexSlotLink *g_TileTexCacheSlots;

    s32 i;

    for (i = 5; i < g_TileTexCacheCount; i++) {
        g_TileTexCacheSlots[i].prev = i - 1;
        g_TileTexCacheSlots[i].next = i + 1;
    }
    g_TileTexCacheSlots[5].prev = 3;
    g_TileTexCacheSlots[g_TileTexCacheCount - 1].next = 4;
    for (i = 0; i < 3; i++) {
        g_TileTexCacheSlots[i].next = 0xFFFF;
        g_TileTexCacheSlots[i].prev = 0xFFFF;
    }
    g_TileTexCacheSlots[3].prev = 0xFFFF;
    g_TileTexCacheSlots[3].next = 5;
    g_TileTexCacheSlots[4].prev = g_TileTexCacheCount - 1;
    g_TileTexCacheSlots[4].next = 0xFFFF;
}

void *TileCache_Get(s32 arg0, s32 arg1, s32 arg2) {
    extern WorldMap world_hmap;
    extern LinkNode *map_nodes_pool;
    extern u16 *cnorm_free;
    extern CacheTile *cached_tiles_pool;

    s32 cellIdx;
    u16 head;

    if (arg0 < 0 || arg0 >= world_hmap.width || arg1 < 0 || arg1 >= world_hmap.height) {
        return TileCache_GetOutside(arg0, arg1);
    }

    cellIdx = arg0 + arg1 * world_hmap.width;
    head = world_hmap.cells[cellIdx];
    {
        u32 h = head;
        if (h != 0xFFFF) {
            if ((head & 0x8000) && arg2 != 0) {
                return map_nodes_pool[h & 0x7FFF].ptr;
            }
        }
    }

    if ((world_hmap.grid[cellIdx] & 0x1FFF) == 0xFFFF) {
        return NULL;
    }

    {
        CacheTile *tile = &cached_tiles_pool[cached_tiles_pool[3].lruNext];
        while (tile->f6 != 0xFFFF && tile->f8 == 0xFFFF) {
            tile = &cached_tiles_pool[tile->lruNext];
        }

        if (tile->f16 == 4 || g_MapNodeFree == 0xFFFF) {
            return NULL;
        }

        if (tile->linkIdx != 0xFFFF) {
            if (tile->flags & 0x20) {
                if (tile->f4 != 0xFFFF) {
                    u16 f4 = tile->f4;
                    cached_tiles_pool[f4].f6 = tile->f6;
                }
                if (tile->f6 != 0xFFFF) {
                    u16 f6 = tile->f6;
                    cached_tiles_pool[f6].f4 = tile->f4;
                }
                for (head = 0; head < 5; head++) {
                    tile->slots[head] = 0;
                }
            } else {
                head = tile->linkIdx;

                if (map_nodes_pool[head].prev != 0xFFFF) {
                    map_nodes_pool[map_nodes_pool[head].prev].next = map_nodes_pool[head].next;
                } else {
                    world_hmap.cells[tile->tx + tile->tz * world_hmap.width] = map_nodes_pool[head].next;
                }
                if (map_nodes_pool[head].next != 0xFFFF) {
                    map_nodes_pool[map_nodes_pool[head].next].prev = map_nodes_pool[head].prev;
                }
                map_nodes_pool[g_MapNodeFree].prev = head;
                map_nodes_pool[head].next = g_MapNodeFree;
                g_MapNodeFree = head;

                if (!(tile->flags & 0x40)) {
                    for (head = 0; tile->slots[head] != 0 && head < 5; head++) {
                        cnorm_free[g_CnormFreeCount++] = tile->slots[head];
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
            TileInfo *ti = &world_hmap.tiles[world_hmap.grid[cellIdx] & 0x1FFF];
            tile->midY = ((f32)ti->minY + (f32)(ti->maxY - ti->minY) * 0.5f) * world_hmap.scaleY * 0.00390625f * 0.5f;
            tile->flags = 3;
        }
        return tile;
    }
}

#define CLAMP_X(x) ((x) < 0 ? 0 : ((x) >= world_hmap.width ? world_hmap.width - 1 : (x)))
#define CLAMP_Y(y) ((y) < 0 ? 0 : ((y) >= world_hmap.height ? world_hmap.height - 1 : (y)))
CachedTileCopy *TileCache_GetOutside(s32 arg0, s32 arg1) {
    extern MapState world_hmap;
    extern MapNodeObj *map_nodes_pool;
    extern CachedTileCopy *cached_tiles_pool;

    s32 x;
    s32 y;
    CachedTileCopy *base;
    u16 tile;
    u32 t32;

    if (arg0 < 0) {
        x = 0;
        y = CLAMP_Y(arg1);
    } else if (arg0 >= world_hmap.width) {
        x = world_hmap.width - 1;
        y = CLAMP_Y(arg1);
    } else if (arg1 < 0) {
        x = CLAMP_X(arg0);
        y = 0;
    } else {
        x = CLAMP_X(arg0);
        y = world_hmap.height - 1;
    }

    tile = world_hmap.map[x + y * world_hmap.width];
    t32 = tile;
    if (t32 != 0xFFFF && (tile & 0x8000)) {
        u16 idx;
        CachedTileCopy *cur;

        base = (CachedTileCopy *)map_nodes_pool[t32 & 0x7FFF].obj;
        idx = base->f6;

        while (idx != 0xFFFF) {
            cur = &cached_tiles_pool[idx];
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
                cached_tiles_pool[base->f6].f4 = cur->f16;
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
    extern WorldMapTouch world_hmap;
    extern MapNode *map_nodes_pool;
    extern TileTexSlot *g_TileTexCacheSlots;
    extern DmaReq g_TileTexCacheReqs[32];
    extern u8 g_TileTexCacheReqBusy[32];
    extern void *g_TileTexCacheTask;
    extern CachedTile *cached_tiles_pool;
    extern void *g_GameThreadId;

    u32 cell;
    u16 n;
    if (use < 0.8f && (t->prev == 3 || use < 0.5f)) {
        return;
    }

    if (t->mapNode != 0xFFFF) {
        if (t->next != 0xFFFF) {
            cached_tiles_pool[t->next].prev = t->prev;
        }
        cached_tiles_pool[t->prev].next = t->next;
        t->next = cached_tiles_pool[0].next;
        if (t->next != 0xFFFF) {
            cached_tiles_pool[t->next].prev = t->index;
        }
        t->prev = 0;
        cached_tiles_pool[0].next = t->index;
        if (t->flags & 0x20) {
            TileCache_Touch(&cached_tiles_pool[t->owner], 1.0f);
        }
    } else {
        TileRec *rec;
        cell = t->x + t->z * world_hmap.width;
        n = g_MapNodeFree;

        cached_tiles_pool[t->next].prev = t->prev;
        cached_tiles_pool[t->prev].next = t->next;
        t->next = cached_tiles_pool[0].next;
        if (t->next != 0xFFFF) {
            cached_tiles_pool[t->next].prev = t->index;
        }
        t->prev = 0;
        cached_tiles_pool[0].next = t->index;

        if (t->flags & 0x20) {
            CachedTile *owner = &cached_tiles_pool[t->owner];
            cell = owner->x + owner->z * world_hmap.width;
            t->mapNode = owner->mapNode;
            TileCache_Touch(owner, 1.0f);
        } else {
            u16 next;
            t->owner = 0xFFFF;
            t->nextCopy = 0xFFFF;
            t->prevCopy = 0xFFFF;
            next = map_nodes_pool[n].next;
            if (next != 0xFFFF) {
                map_nodes_pool[next].prev = map_nodes_pool[n].prev;
            }
            next = map_nodes_pool[n].prev;
            if (next != 0xFFFF) {
                map_nodes_pool[next].next = map_nodes_pool[n].next;
            } else {
                g_MapNodeFree = map_nodes_pool[n].next;
            }
            map_nodes_pool[n].next = world_hmap.omap[cell];
            if (map_nodes_pool[n].next != 0xFFFF) {
                map_nodes_pool[world_hmap.omap[cell]].prev = n;
            }
            map_nodes_pool[n].prev = 0xFFFF;
            map_nodes_pool[n].kind = 0;
            do { do { map_nodes_pool[n].cell = (u16)cell; } while (0); } while (0);
            world_hmap.omap[cell] = n | 0x8000;
            map_nodes_pool[n].data = t;
            t->mapNode = n;
        }

        rec = &world_hmap.recs[world_hmap.tiles[cell] & 0x1FFF];
        if (world_hmap.tiles[cell] & 0x8000) {
            t->flags |= 4;
        }
        if (world_hmap.tiles[cell] & 0x4000) {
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
            TileTexSlot *s;
            n = anim2;
        if (world_hmap.tcache[n] & 0x8000) {
            if (anim2 & 1) {
                u32 q0 = t->flags;
                u32 q1 = t->index;
                do {
                    if (q0 != 0xFFFF && q1 != 0xFFFF) {
                        world_hmap.tcache[n] = (u16)(world_hmap.tcache[n] + q0 + q1 + (anim2 ^ (anim2 >> 1) ^ (anim2 >> 2) ^ (anim2 >> 3) ^ (anim2 >> 4)));
                    }
                } while (0);
                return;
            }
            world_hmap.tcache[n] |= 0x4000;
            n = (world_hmap.tcache[n] & 0x3FFF) * 2;
            if (world_hmap.tcache[n | 1] != 0xFFFF) {
                s = &g_TileTexCacheSlots[world_hmap.tcache[n | 1] & 0x3FFF];
                if (s->ready != 0) {
                    do { world_hmap.tcache[(t->anim * 2) | 1] = s->material; } while (0);
                }
            }
        }
        slotIdx = world_hmap.tcache[n | 1];
        if (slotIdx != 0xFFFF) {
            s = &g_TileTexCacheSlots[slotIdx & ~0xC000];
            if (s->ready != 0) {
                if (s->next != 0xFFFF) {
                    g_TileTexCacheSlots[s->next].prev = s->prev;
                }
                g_TileTexCacheSlots[s->prev].next = s->next;
                s->next = g_TileTexCacheSlots[0].next;
                if (s->next != 0xFFFF) {
                    g_TileTexCacheSlots[s->next].prev = slotIdx;
                }
                s->prev = 0;
                g_TileTexCacheSlots[0].next = slotIdx;
                t->material = s->material;
            }
        } else {
            u16 victimIdx;
            cell = 0;
            while (cell < 32 && g_TileTexCacheReqBusy[cell] != 0) {
                cell++;
            }
            victimIdx = g_TileTexCacheSlots[3].next;
            if (victimIdx != 4 && cell < 32) {
                s = &g_TileTexCacheSlots[victimIdx];
                world_hmap.tcache[n | 1] = victimIdx;
                if (s->codeIdx != 0xFFFF) {
                    world_hmap.tcache[s->codeIdx | 1] = 0xFFFF;
                }
                g_TileTexCacheSlots[s->next].prev = s->prev;
                g_TileTexCacheSlots[s->prev].next = s->next;
                s->next = g_TileTexCacheSlots[0].next;
                if (s->next != 0xFFFF) {
                    g_TileTexCacheSlots[s->next].prev = victimIdx;
                }
                s->prev = 0;
                g_TileTexCacheSlots[0].next = victimIdx;
                s->codeIdx = n;
                s->ready = 0;
                g_TileTexCacheReqBusy[cell] = 1;
                g_TileTexCacheReqs[cell].slot = s;
                g_TileTexCacheReqs[cell].texId = world_hmap.tcache[s->codeIdx];
                drive_completion_release(g_GameThreadId, g_TileTexCacheTask, &g_TileTexCacheReqs[cell], 0);
                g_space_dust_expired_cnt++;
            }
        }
    }
    }
}

void TileCache_Age(void) {
    extern TexSlotLink *g_TileTexCacheSlots;
    extern CachedTileLink *cached_tiles_pool;

    u16 id;
    s32 i;

    id = cached_tiles_pool[2].next;
    if (id != 0xFFFF) {
        cached_tiles_pool[id].prev = cached_tiles_pool[4].prev;
        cached_tiles_pool[cached_tiles_pool[4].prev].next = id;
        while (cached_tiles_pool[id].next != 0xFFFF) {
            id = cached_tiles_pool[id].next;
        }
        cached_tiles_pool[id].next = 4;
        cached_tiles_pool[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        cached_tiles_pool[i].next = cached_tiles_pool[i - 1].next;
        if (cached_tiles_pool[i].next != 0xFFFF) {
            cached_tiles_pool[cached_tiles_pool[i].next].prev = i;
        }
    }
    cached_tiles_pool[0].next = 0xFFFF;

    id = g_TileTexCacheSlots[2].next;
    if (id != 0xFFFF) {
        g_TileTexCacheSlots[id].prev = g_TileTexCacheSlots[4].prev;
        g_TileTexCacheSlots[g_TileTexCacheSlots[4].prev].next = id;
        while (g_TileTexCacheSlots[id].next != 0xFFFF) {
            id = g_TileTexCacheSlots[id].next;
        }
        g_TileTexCacheSlots[id].next = 4;
        g_TileTexCacheSlots[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        g_TileTexCacheSlots[i].next = g_TileTexCacheSlots[i - 1].next;
        if (g_TileTexCacheSlots[i].next != 0xFFFF) {
            g_TileTexCacheSlots[g_TileTexCacheSlots[i].next].prev = i;
        }
    }
    g_TileTexCacheSlots[0].next = 0xFFFF;
}

void TileCache_Free(void) {
    extern s32 heap_free();
    extern s32 cnorm_free;
    extern s32 cnorm_pool;
    extern s32 cached_tiles_pool;
    extern s32 tile_dcol_bufs;

    heap_free(cached_tiles_pool);
    heap_free(cnorm_pool);
    heap_free(cnorm_free);
    heap_free(tile_dcol_bufs);
}

void TileTexCache_Free(void) {
    extern s32 heap_free();
    extern s32 g_TileTexCacheSlots;
    extern s32 g_TileTexCacheTask;
    extern s32 g_GameThreadId;

    heap_free(g_TileTexCacheSlots);
    engine_task_destroy(g_TileTexCacheTask);
    gsys_UnloadResource(g_GameThreadId, g_TileTexFileHandle);
}

void TileTexCache_WorkerThread(s32 *arg0) {
    extern u8 g_TileTexCacheReqBusy[];

    while (1) {
        ReqItem *req = drive_sync_wait_result(*arg0);
        s32 *buf1 = (s32 *)hal_MaterialLockTexels(req->info->matId);
        s32 *buf2 = hal_PaletteLock(req->info->palId);
        s32 i;
        s32 sz = 0x820;

        drive_ring_post_read(*arg0, 0, g_TileTexFileHandle, req->offset * 0x820, sz, buf1);
        for (i = 0; i < 8; i++) {
            buf2[i] = buf1[0x200 + i];
        }
        hal_MaterialUnlockTexels(req->info->matId, buf1);
        hal_PaletteUnlock(req->info->palId, buf2);
        req->info->ready = 1;
        g_TileTexCacheReqBusy[req->slot] = 0;
    }
}
