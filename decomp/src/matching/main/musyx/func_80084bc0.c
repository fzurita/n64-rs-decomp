#include "musyx_types.h"

typedef struct PoolObjRS {
    s32 size;
    u16 id;
    u16 pad;
} PoolObjRS;

extern void dataInsertLayer(u16 id, void *layer, u16 count);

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
