/* Merged Pure-C TU: main/text1/tu_80005ab0 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct HeapBlock {
    struct HeapBlock *next;
    struct HeapBlock *prev;
    s32 size;
    s32 *owner;
} HeapBlock;
typedef struct MemNode {
    struct MemNode *next;
    struct MemNode *prev;
    u32 size;
    s32 flags;
} MemNode;

extern HeapBlock *D_80102e54;
extern s32 D_80102e58;

s32 gsys_InitArena(HeapBlock *arg0, s32 arg1) {
    extern HeapBlock *D_80102e50;
    extern s32 D_80102e5c;

    if (arg0 != NULL) {
        s32 sz = arg1 - 0x10;
        D_80102e50 = arg0;
        D_80102e54 = (HeapBlock *)((u8 *)arg0 + sz);
        D_80102e58 = sz;
        D_80102e5c = arg1 - 0x36;
        arg0->next = D_80102e54;
        arg0->prev = NULL;
        arg0->size = sz;
        arg0->owner = NULL;
        D_80102e54->next = NULL;
        D_80102e54->prev = arg0;
        D_80102e54->size = 0;
        D_80102e54->owner = NULL;
        return 1;
    }
    D_80102e50 = NULL;
    return 0;
}

s32 gsys_ArenaGetFree(void) {
    extern s32 D_80102e50;
    extern s32 D_80102e5c;

    if (D_80102e50 != 0) {
        return D_80102e5c - 0x23;
    }
    return 0;
}

void *gsys_ArenaAlloc(s32 arg0, s32 arg1) {
    extern MemNode *D_80102e50;
    extern u32 D_80102e5c;

    MemNode *cur;
    u32 need;
    void *ret;

    if (D_80102e50 != NULL) {
        cur = D_80102e50;
        need = ((arg0 + 0xF) & ~0xF) + 0x10;
        while (cur->next != NULL) {
            if (cur->size >= need && cur->flags == 0) {
                MemNode *split = (MemNode *)((u8 *)cur + need);
                ret = cur + 1;
                split->size = cur->size - need;
                split->prev = cur;
                split->next = cur->next;
                split->flags = 0;
                D_80102e5c -= need;
                cur->next->prev = cur;
                cur->size = need;
                cur->flags = arg1;
                cur->next = split;
                goto done;
            }
            cur = cur->next;
        }
        ret = NULL;
done:
        return ret;
    }
    return NULL;
}

void gsys_ArenaFree(void *arg0) {
    extern s32 D_80102e5c;

    HeapBlock *blk;
    HeapBlock *next;
    HeapBlock *prev;

    blk = (HeapBlock *)((u8 *)arg0 - 0x10);
    if (arg0 != NULL) {
        D_80102e5c += blk->size;
        *blk->owner = 0;
        blk->owner = NULL;
        next = ((HeapBlock **)arg0)[-4];
        if (next->owner == NULL) {
            blk->size += next->size;
            next = ((HeapBlock **)arg0)[-4];
            if (next->next != NULL) {
                ((HeapBlock **)arg0)[-4] = next->next;
            } else {
                next->prev = blk;
            }
        }
        prev = blk->prev;
        if (prev != NULL && prev->owner == NULL) {
            prev->size += blk->size;
            blk->prev->next = blk->next;
        }
    }
}

void gsys_ArenaShutdownStub(void) {

}
