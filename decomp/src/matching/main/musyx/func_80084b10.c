#include "musyx_types.h"

typedef struct PoolObjRS {
    s32 size;
    u16 id;
    u16 pad;
} PoolObjRS;

extern void dataInsertKeymap(u16 id, void *keymap);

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
