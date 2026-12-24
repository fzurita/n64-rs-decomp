#include "musyx_types.h"

typedef struct GroupRS {
    s32 size;
    u16 groupId;
    u16 type;
    s32 macroList;
    s32 sdirList;
    s32 tableList;
    s32 keymapList;
    s32 layerList;
    s32 fxTable;
} GroupRS;

typedef struct PoolObjRS {
    s32 size;
    u16 id;
    u16 pad;
} PoolObjRS;

typedef struct SdirEntryRS {
    u16 sampleId;
    u16 pad02;
    u32 offset;
    u32 rateKey;
    u32 lenFormat;
    u32 loopStart;
    u32 loopLength;
} SdirEntryRS;

extern u8 D_80095660;
extern s16 D_80138f40;
extern GroupRS *D_80138f50[128];

extern void dataInsertMacro(u16 id, void *macro);
extern void *func_80081950(void *);
extern void func_80088eb0(u16 id, u32 *info, void *data);
extern void dataInsertCurve(u16 id, void *table);
extern void dataInsertKeymap(u16 id, void *keymap);
extern void dataInsertLayer(u16 id, void *layer, u16 count);
extern void dataInsertFX(u16 gid, void *fx, u16 count);

static __inline__ void *PoolFindObject(u16 id, void *chain) {
    PoolObjRS *p = (PoolObjRS *)chain;
    while (p->size != -1) {
        if (p->id == id) {
            return p;
        }
        p = (PoolObjRS *)((u8 *)p + p->size);
    }
    return NULL;
}

static __inline__ u32 *sdir_Find(u16 id, void *sampBase, SdirEntryRS *sdir, void **outAddr) {
    SdirEntryRS *e = sdir;
    while (e->sampleId != 0xFFFF) {
        if (e->sampleId == id) {
            *outAddr = (u8 *)sampBase + e->offset;
            return &e->rateKey;
        }
        ++e;
    }
    return NULL;
}

static __inline__ void InsertMacros(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[0]);
        if (o != NULL) {
            dataInsertMacro(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

static __inline__ void InsertSDir(u16 *ids, void *samp, SdirEntryRS *sdir) {
    void *data;
    u32 *info;
    samp = func_80081950(samp);
    while (*ids != 0xFFFF) {
        info = sdir_Find(*ids, samp, sdir, &data);
        if (info != NULL) {
            func_80088eb0(*ids, info, data);
        }
        ++ids;
    }
}

static __inline__ void InsertTables(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[1]);
        if (o != NULL) {
            dataInsertCurve(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

static __inline__ void InsertKeymaps(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[2]);
        if (o != NULL) {
            dataInsertKeymap(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

static __inline__ void InsertLayers(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[3]);
        if (o != NULL) {
            dataInsertLayer(*ids, (u8 *)o + 0xC, *(u16 *)((u8 *)o + 0xA));
        }
        ++ids;
    }
}

u8 func_80084290(void *proj, u16 groupId, void *samp, SdirEntryRS *sdir, void *pool) {
    GroupRS *g;
    if (D_80095660 != 0 && D_80138f40 < 0x80) {
        g = (GroupRS *)proj;
        while (g->size != -1) {
            if (g->groupId == groupId) {
                D_80138f50[D_80138f40] = g;
                InsertMacros((u16 *)((u32)g->macroList + (u32)g + 8), pool);
                InsertSDir((u16 *)((u32)g->sdirList + (u32)g + 8), samp, sdir);
                InsertTables((u16 *)((u32)g->tableList + (u32)g + 8), pool);
                InsertKeymaps((u16 *)((u32)g->keymapList + (u32)g + 8), pool);
                InsertLayers((u16 *)((u32)g->layerList + (u32)g + 8), pool);
                if (g->type == 1) {
                    u32 base = (u32)g->fxTable + (u32)g + 8;
                    u16 *fx = (u16 *)(base | ((base << 1) & 1U));
                    dataInsertFX(groupId, fx + 2, fx[0]);
                }
                ++D_80138f40;
                return 1;
            }
            g = (GroupRS *)((u8 *)g + g->size);
        }
    }
    return 0;
}
