/* Merged Pure-C TU: main/musyx/runtime/s_data (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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
typedef struct PoolHeaderRS {
    s32 macroOff;
    s32 tableOff;
    s32 keymapOff;
    s32 layerOff;
} PoolHeaderRS;
typedef struct PoolObjRS {
    s32 size;
    u16 id;
    u16 pad;
    u8 data[1];
} PoolObjRS;
typedef struct PoolLayerObjRS {
    s32 size;
    u16 id;
    u16 pad06;
    u16 pad08;
    u16 count;
    u8 data[1];
} PoolLayerObjRS;
typedef struct SdirEntryRS {
    u16 sampleId;
    u16 pad02;
    u32 offset;
    u32 rateKey;
    u32 lenFormat;
    u32 loopStart;
    u32 loopLength;
} SdirEntryRS;
typedef struct SongGroupRS {
    s32 size;
    u16 groupId;
    u16 type;
    s32 macroList;
    s32 sdirList;
    s32 tableList;
    s32 keymapList;
    s32 layerList;
    s32 normpageOff;
    s32 drumpageOff;
    s32 midiSetupOff;
} SongGroupRS;
typedef struct MidiSetupRS {
    u16 songId;
    u8 pad[0x82];
} MidiSetupRS;

extern u8 g_musyx_snd_active;
extern s16 cast_walk_depth_counter;
extern F5_PTR_CELL(GroupRS) cast_owner_record_ptr_tbl[128];

extern s32 dataInsertMacro(u16, void *);
extern void *hwTransAddr(void *);
extern s32 dataInsertSDir(u16, void *, void *);
extern void dataInsertCurve(u16 id, void *table);
extern s32 dataInsertKeymap(u16, void *);
extern s32 dataInsertLayer(u16, void *, u16);
extern s32 dataInsertFX(u16, void *, u16);
extern s32 dataRemoveMacro(u16);
extern s32 dataRemoveSDir(u16);
extern s32 dataRemoveCurve(u16);
extern s32 dataRemoveKeymap(u16);
extern s32 dataRemoveLayer(u16);
extern s32 dataRemoveFX(u16);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern u32 seqStartPlay(void *, void *, void *, void *, void *);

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
    PoolObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->macroOff);
        if (o != NULL) {
            dataInsertMacro(*ids, o->data);
        }
        ++ids;
    }
}

static __inline__ void InsertSDir(u16 *ids, void *samp, SdirEntryRS *sdir) {
    void *data;
    u32 *info;
    samp = hwTransAddr(samp);
    while (*ids != 0xFFFF) {
        info = sdir_Find(*ids, samp, sdir, &data);
        if (info != NULL) {
            dataInsertSDir(*ids, info, data);
        }
        ++ids;
    }
}

static __inline__ void InsertTables(u16 *ids, void *pool) {
    PoolObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->tableOff);
        if (o != NULL) {
            dataInsertCurve(*ids, o->data);
        }
        ++ids;
    }
}

static __inline__ void InsertKeymaps(u16 *ids, void *pool) {
    PoolObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->keymapOff);
        if (o != NULL) {
            dataInsertKeymap(*ids, o->data);
        }
        ++ids;
    }
}

static __inline__ void InsertLayers(u16 *ids, void *pool) {
    PoolLayerObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolLayerObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->layerOff);
        if (o != NULL) {
            dataInsertLayer(*ids, o->data, o->count);
        }
        ++ids;
    }
}

u8 sndPushGroup(void *proj, u16 groupId, void *samp, SdirEntryRS *sdir, void *pool) {
    GroupRS *g;
    if (g_musyx_snd_active != 0 && cast_walk_depth_counter < 0x80) {
        g = (GroupRS *)proj;
        while (g->size != -1) {
            if (g->groupId == groupId) {
                F5_PTR_SET(cast_owner_record_ptr_tbl[cast_walk_depth_counter], GroupRS, g);
                InsertMacros(F5_PTR(u16, (u32)g->macroList + F5_PTR_ADDR(g) + 8), pool);
                InsertSDir(F5_PTR(u16, (u32)g->sdirList + F5_PTR_ADDR(g) + 8), samp, sdir);
                InsertTables(F5_PTR(u16, (u32)g->tableList + F5_PTR_ADDR(g) + 8), pool);
                InsertKeymaps(F5_PTR(u16, (u32)g->keymapList + F5_PTR_ADDR(g) + 8), pool);
                InsertLayers(F5_PTR(u16, (u32)g->layerList + F5_PTR_ADDR(g) + 8), pool);
                if (g->type == 1) {
                    u32 base = (u32)g->fxTable + F5_PTR_ADDR(g) + 8;
                    u16 *fx = F5_PTR(u16, base | ((base << 1) & 1U));
                    dataInsertFX(groupId, fx + 2, fx[0]);
                }
                ++cast_walk_depth_counter;
                return 1;
            }
            g = (GroupRS *)((u8 *)g + g->size);
        }
    }
    return 0;
}

static __inline__ void RemoveMacros(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveMacro(*ids++);
    }
}

static __inline__ void RemoveSDir(u16 *ids) {
    u16 *p = ids;
    while (*p != 0xFFFF) {
        p++;
    }
    p--;
    while (p >= ids) {
        dataRemoveSDir(*p--);
    }
}

static __inline__ void RemoveTables(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveCurve(*ids++);
    }
}

static __inline__ void RemoveKeymaps(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveKeymap(*ids++);
    }
}

static __inline__ void RemoveLayers(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveLayer(*ids++);
    }
}

u8 sndPopGroup(void) {
    GroupRS *g;
    if (g_musyx_snd_active != 0 && cast_walk_depth_counter != 0) {
        g = F5_PTR_GET(cast_owner_record_ptr_tbl[--cast_walk_depth_counter], GroupRS);
        RemoveMacros(F5_PTR(u16, (u32)g->macroList + F5_PTR_ADDR(g) + 8));
        RemoveSDir(F5_PTR(u16, (u32)g->sdirList + F5_PTR_ADDR(g) + 8));
        RemoveTables(F5_PTR(u16, (u32)g->tableList + F5_PTR_ADDR(g) + 8));
        RemoveKeymaps(F5_PTR(u16, (u32)g->keymapList + F5_PTR_ADDR(g) + 8));
        RemoveLayers(F5_PTR(u16, (u32)g->layerList + F5_PTR_ADDR(g) + 8));
        if (g->type == 1) {
            dataRemoveFX(g->groupId);
        }
        return 1;
    }
    return 0;
}

s32 sndCheckGroup(void) {
    return 0;
}

u32 sndSeqPlay(u16 sgid, u16 sid, void *arrfile, void *para) {
    s32 i;
    SongGroupRS *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (g_musyx_snd_active != 0) {
        for (i = 0; i < cast_walk_depth_counter; ++i) {
            if (F5_PTR_GET(cast_owner_record_ptr_tbl[i], GroupRS)->groupId != (u16)(sgid | ((sgid << 1) & 1U))) {
                continue;
            }
            if (F5_PTR_GET(cast_owner_record_ptr_tbl[i], GroupRS)->type == 0) {
                g = (SongGroupRS *)F5_PTR_GET(cast_owner_record_ptr_tbl[i], GroupRS);
                norm = (u8 *)g + (g->normpageOff + 8);
                drum = (u8 *)g + (g->drumpageOff + 8);
                midiSetup = (MidiSetupRS *)((u8 *)g + (g->midiSetupOff + 8));
                while (midiSetup->songId != 0xFFFF) {
                    if (midiSetup->songId == sid) {
                        hwDisableIrq();
                        seqId = seqStartPlay(norm, drum, midiSetup, arrfile, para);
                        hwEnableIrq();
                        return seqId;
                    }
                    ++midiSetup;
                }
                return 0xFFFFFFFF;
            } else {
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

void dataInitStack(void) {
    cast_walk_depth_counter = 0;
}

u32 seqPlaySong(u16 sgid, u16 sid, void *arrfile, void *para, u8 irq_call) {
    s32 i;
    SongGroupRS *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (g_musyx_snd_active != 0) {
        for (i = 0; i < cast_walk_depth_counter; ++i) {
            if (F5_PTR_GET(cast_owner_record_ptr_tbl[i], GroupRS)->groupId != sgid) {
                continue;
            }
            if (F5_PTR_GET(cast_owner_record_ptr_tbl[i], GroupRS)->type == 0) {
                g = (SongGroupRS *)F5_PTR_GET(cast_owner_record_ptr_tbl[i], GroupRS);
                norm = (u8 *)g + (g->normpageOff + 8);
                drum = (u8 *)g + (g->drumpageOff + 8);
                midiSetup = (MidiSetupRS *)((u8 *)g + (g->midiSetupOff + 8));
                while (midiSetup->songId != 0xFFFF) {
                    if (midiSetup->songId == sid) {
                        if (irq_call != 0) {
                            seqId = seqStartPlay(norm, drum, midiSetup, arrfile, para);
                        } else {
                            hwDisableIrq();
                            seqId = seqStartPlay(norm, drum, midiSetup, arrfile, para);
                            hwEnableIrq();
                        }
                        return seqId;
                    }
                    ++midiSetup;
                }
                return 0xFFFFFFFF;
            } else {
                return 0xFFFFFFFF;
            }
        }
    }
    return 0xFFFFFFFF;
}

void sndPushGroup_InsertTables(u16 *ids, void *pool) {
    PoolObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->tableOff);
        if (o != NULL) {
            dataInsertCurve(*ids, o->data);
        }
        ++ids;
    }
}

void sndPushGroup_InsertKeymaps(u16 *ids, void *pool) {
    PoolObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->keymapOff);
        if (o != NULL) {
            dataInsertKeymap(*ids, o->data);
        }
        ++ids;
    }
}

void sndPushGroup_InsertLayers(u16 *ids, void *pool) {
    PoolLayerObjRS *o;
    while (*ids != 0xFFFF) {
        o = (PoolLayerObjRS *)PoolFindObject(*ids, (u8 *)pool + ((PoolHeaderRS *)pool)->layerOff);
        if (o != NULL) {
            dataInsertLayer(*ids, o->data, o->count);
        }
        ++ids;
    }
}

void sndPushGroup_InsertSDir(u16 *ids, void *samp, SdirEntryRS *sdir) {
    void *data;
    u32 *info;

    samp = hwTransAddr(samp);
    while (*ids != 0xFFFF) {
        info = sdir_Find(*ids, samp, sdir, &data);
        if (info != NULL) {
            dataInsertSDir(*ids, info, data);
        }
        ++ids;
    }
}

void sndPushGroup_InsertFx(u16 groupId, u16 *fxHeader) {
    dataInsertFX(groupId, fxHeader + 2, *fxHeader);
}

void sndPopGroup_RemoveFx(u16 groupId) {
    dataRemoveFX(groupId);
}
