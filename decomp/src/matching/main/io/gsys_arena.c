/* Merged Pure-C TU: main/io/gsys_arena (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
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

extern F5_PTR_CELL(HeapBlock) g_ArenaHead;
extern F5_PTR_CELL(HeapBlock) g_ArenaEnd;
extern s32 g_ArenaSize;
extern s32 g_ArenaFree;

s32 gsys_InitArena(HeapBlock *arg0, s32 arg1) {
    if (arg0 != NULL) {
        s32 sz = arg1 - 0x10;
        F5_PTR_SET(g_ArenaHead, HeapBlock, arg0);
        F5_PTR_SET(g_ArenaEnd, HeapBlock, (HeapBlock *)((u8 *)arg0 + sz));
        g_ArenaSize = sz;
        g_ArenaFree = arg1 - 0x36;
        arg0->next = F5_PTR_GET(g_ArenaEnd, HeapBlock);
        arg0->prev = NULL;
        arg0->size = sz;
        arg0->owner = NULL;
        F5_PTR_GET(g_ArenaEnd, HeapBlock)->next = NULL;
        F5_PTR_GET(g_ArenaEnd, HeapBlock)->prev = arg0;
        F5_PTR_GET(g_ArenaEnd, HeapBlock)->size = 0;
        F5_PTR_GET(g_ArenaEnd, HeapBlock)->owner = NULL;
        return 1;
    }
    F5_PTR_SET(g_ArenaHead, HeapBlock, NULL);
    return 0;
}

s32 gsys_ArenaGetFree(void) {
    if (F5_PTR_GET(g_ArenaHead, HeapBlock) != NULL) {
        return g_ArenaFree - 0x23;
    }
    return 0;
}

void *gsys_ArenaAlloc(s32 arg0, s32 arg1) {
    MemNode *cur;
    u32 need;
    void *ret;

    if (F5_PTR_GET(g_ArenaHead, HeapBlock) != NULL) {
        cur = (MemNode *)F5_PTR_GET(g_ArenaHead, HeapBlock);
        need = ((arg0 + 0xF) & ~0xF) + 0x10;
        while (cur->next != NULL) {
            if (cur->size >= need && cur->flags == 0) {
                MemNode *split = (MemNode *)((u8 *)cur + need);
                ret = cur + 1;
                split->size = cur->size - need;
                split->prev = cur;
                split->next = cur->next;
                split->flags = 0;
                g_ArenaFree -= need;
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
    HeapBlock *blk;
    HeapBlock *next;
    HeapBlock *prev;

    blk = (HeapBlock *)((u8 *)arg0 - 0x10);
    if (arg0 != NULL) {
        g_ArenaFree += blk->size;
        *blk->owner = 0;
        blk->owner = NULL;
        next = F5_PTR_IDX_LOAD(arg0, -4, HeapBlock);
        if (next->owner == NULL) {
            blk->size += next->size;
            next = F5_PTR_IDX_LOAD(arg0, -4, HeapBlock);
            if (next->next != NULL) {
                F5_PTR_IDX_STORE(arg0, -4, HeapBlock, next->next);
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
