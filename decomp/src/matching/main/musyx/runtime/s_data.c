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

extern u8 D_80095660;
extern s16 D_80138f40;

extern void dataInsertMacro(u16 id, void *macro);
extern void *func_80081950(void *);
extern void func_80088eb0(u16 id, u32 *info, void *data);
extern void dataInsertCurve(u16 id, void *table);
extern void dataInsertKeymap(u16 id, void *keymap);
extern void dataInsertLayer(u16 id, void *layer, u16 count);
extern void dataInsertFX(u16 gid, void *fx, u16 count);
extern void dataRemoveMacro(u16 id);
extern void func_80089048(u16 id);
extern void dataRemoveCurve(u16 id);
extern void dataRemoveKeymap(u16 id);
extern void dataRemoveLayer(u16 id);
extern void dataRemoveFX(u16 gid);
extern void func_80081380(void);
extern void func_800813c8(void);
extern u32 func_8007b670(void *, void *, void *, void *, void *);
extern s32 func_80089594();
extern s32 func_80089690();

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
    extern GroupRS *D_80138f50[128];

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
        func_80089048(*p--);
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

u8 func_80084624(void) {
    extern GroupRS *D_80138f50[128];

    GroupRS *g;
    if (D_80095660 != 0 && D_80138f40 != 0) {
        g = D_80138f50[--D_80138f40];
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

s32 func_800847e0(void) {
    return 0;
}

u32 sndSeqPlay(u16 sgid, u16 sid, void *arrfile, void *para) {
    extern GroupRS_u3 *D_80138f50[16];

    s32 i;
    GroupRS_u3 *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (D_80095660 != 0) {
        for (i = 0; i < D_80138f40; ++i) {
            if (D_80138f50[i]->groupId != (u16)(sgid | ((sgid << 1) & 1U))) {
                continue;
            }
            if (D_80138f50[i]->type == 0) {
                g = D_80138f50[i];
                norm = (u8 *)g + (g->normpageOff + 8);
                drum = (u8 *)g + (g->drumpageOff + 8);
                midiSetup = (MidiSetupRS *)((u8 *)g + (g->midiSetupOff + 8));
                while (midiSetup->songId != 0xFFFF) {
                    if (midiSetup->songId == sid) {
                        func_80081380();
                        seqId = func_8007b670(norm, drum, midiSetup, arrfile, para);
                        func_800813c8();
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

void func_80084908(void) {
    D_80138f40 = 0;
}

u32 seqPlaySong(u16 sgid, u16 sid, void *arrfile, void *para, u8 irq_call) {
    extern GroupRS_u5 *D_80138f50[16];

    s32 i;
    GroupRS_u5 *g;
    void *norm;
    void *drum;
    MidiSetupRS *midiSetup;
    u32 seqId;

    if (D_80095660 != 0) {
        for (i = 0; i < D_80138f40; ++i) {
            if (D_80138f50[i]->groupId != sgid) {
                continue;
            }
            if (D_80138f50[i]->type == 0) {
                g = D_80138f50[i];
                norm = (u8 *)g + (g->normpageOff + 8);
                drum = (u8 *)g + (g->drumpageOff + 8);
                midiSetup = (MidiSetupRS *)((u8 *)g + (g->midiSetupOff + 8));
                while (midiSetup->songId != 0xFFFF) {
                    if (midiSetup->songId == sid) {
                        if (irq_call != 0) {
                            seqId = func_8007b670(norm, drum, midiSetup, arrfile, para);
                        } else {
                            func_80081380();
                            seqId = func_8007b670(norm, drum, midiSetup, arrfile, para);
                            func_800813c8();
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

void func_80084a60(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[1]);
        if (o != NULL) {
            dataInsertCurve(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

void func_80084b10(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[2]);
        if (o != NULL) {
            dataInsertKeymap(*ids, (u8 *)o + 8);
        }
        ++ids;
    }
}

void func_80084bc0(u16 *ids, void *pool) {
    void *o;
    while (*ids != 0xFFFF) {
        o = PoolFindObject(*ids, (u8 *)pool + ((s32 *)pool)[3]);
        if (o != NULL) {
            dataInsertLayer(*ids, (u8 *)o + 0xC, *(u16 *)((u8 *)o + 0xA));
        }
        ++ids;
    }
}

void func_80084c74(u16 *ids, void *samp, SdirEntryRS *sdir) {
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

void func_80084d3c(u16 arg0, u16 *arg1) {
    func_80089594(arg0, arg1 + 2, *arg1);
}

void func_80084d60(u16 arg0) {
    func_80089690(arg0);
}
