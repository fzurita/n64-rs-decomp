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
typedef struct GroupRS_u3 {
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
} GroupRS_u3;
typedef struct MidiSetupRS {
    u16 songId;
    u8 pad[0x82];
} MidiSetupRS;
typedef struct GroupRS_u5 {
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
} GroupRS_u5;

extern u8 g_musyx_snd_active;
extern s16 cast_walk_depth_counter;

extern void dataInsertMacro(u16 id, void *macro);
extern void *hwTransAddr(void *);
extern void dataInsertSDir(u16 id, u32 *info, void *data);
extern void dataInsertCurve(u16 id, void *table);
extern void dataInsertKeymap(u16 id, void *keymap);
extern void dataInsertLayer(u16 id, void *layer, u16 count);
extern void dataInsertFX(u16 gid, void *fx, u16 count);
extern void dataRemoveMacro(u16 id);
extern void dataRemoveSDir(u16 id);
extern void dataRemoveCurve(u16 id);
extern void dataRemoveKeymap(u16 id);
extern void dataRemoveLayer(u16 id);
extern void dataRemoveFX(u16 gid);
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

u8 sndPushGroup(void *proj, u16 groupId, void *samp, SdirEntryRS *sdir, void *pool) {
    extern GroupRS *cast_owner_record_ptr_tbl[128];

    GroupRS *g;
    if (g_musyx_snd_active != 0 && cast_walk_depth_counter < 0x80) {
        g = (GroupRS *)proj;
        while (g->size != -1) {
            if (g->groupId == groupId) {
                cast_owner_record_ptr_tbl[cast_walk_depth_counter] = g;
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
    extern GroupRS *cast_owner_record_ptr_tbl[128];

    GroupRS *g;
    if (g_musyx_snd_active != 0 && cast_walk_depth_counter != 0) {
        g = cast_owner_record_ptr_tbl[--cast_walk_depth_counter];
        RemoveMacros((u16 *)((u32)g->macroList + (u32)g + 8));
        RemoveSDir((u16 *)((u32)g->sdirList + (u32)g + 8));
        RemoveTables((u16 *)((u32)g->tableList + (u32)g + 8));
        RemoveKeymaps((u16 *)((u32)g->keymapList + (u32)g + 8));
        RemoveLayers((u16 *)((u32)g->layerList + (u32)g + 8));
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
    extern GroupRS_u3 *cast_owner_record_ptr_tbl[16];

    s32 i;
    GroupRS_u3 *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (g_musyx_snd_active != 0) {
        for (i = 0; i < cast_walk_depth_counter; ++i) {
            if (cast_owner_record_ptr_tbl[i]->groupId != (u16)(sgid | ((sgid << 1) & 1U))) {
                continue;
            }
            if (cast_owner_record_ptr_tbl[i]->type == 0) {
                g = cast_owner_record_ptr_tbl[i];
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
    extern GroupRS_u5 *cast_owner_record_ptr_tbl[16];

    s32 i;
    GroupRS_u5 *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (g_musyx_snd_active != 0) {
        for (i = 0; i < cast_walk_depth_counter; ++i) {
            if (cast_owner_record_ptr_tbl[i]->groupId != sgid) {
                continue;
            }
            if (cast_owner_record_ptr_tbl[i]->type == 0) {
                g = cast_owner_record_ptr_tbl[i];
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
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[1]);
        if (o != NULL) {
            dataInsertCurve(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

void sndPushGroup_InsertKeymaps(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[2]);
        if (o != NULL) {
            dataInsertKeymap(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

void sndPushGroup_InsertLayers(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[3]);
        if (o != NULL) {
            dataInsertLayer(*ids, (u8 *)o + 0xC, *(u16 *)((u8 *)o + 0xA));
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

void sndPushGroup_InsertFx(u16 arg0, u16 *arg1) {
    dataInsertFX(arg0, arg1 + 2, *arg1);
}

void sndPopGroup_RemoveFx(u16 arg0) {
    dataRemoveFX(arg0);
}
