#include "musyx_types.h"

typedef struct SdirEntryRS {
    u16 sampleId;
    u16 pad02;
    u32 offset;
    u32 rateKey;
    u32 lenFormat;
    u32 loopStart;
    u32 loopLength;
} SdirEntryRS;

extern void *func_80081950(void *);
extern void func_80088eb0(u16 id, u32 *info, void *data);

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
