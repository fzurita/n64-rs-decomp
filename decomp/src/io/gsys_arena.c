/* Merged Pure-C TU: main/io/gsys_arena (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct HeapBlock {
    F5_PTR_CELL(struct HeapBlock) next;
    F5_PTR_CELL(struct HeapBlock) prev;
    s32 size;
    F5_PTR_CELL(s32) owner;
} HeapBlock;
typedef struct MemNode {
    F5_PTR_CELL(struct MemNode) next;
    F5_PTR_CELL(struct MemNode) prev;
    u32 size;
    s32 flags;
} MemNode;

extern F5_PTR_CELL(HeapBlock) g_ArenaHead;
extern F5_PTR_CELL(HeapBlock) g_ArenaEnd;
extern s32 g_ArenaSize;
extern s32 g_ArenaFree;

s32 gsys_InitArena(HeapBlock *memBase, s32 memSize) {
    if (memBase != NULL) {
        s32 sz = memSize - 0x10;
        F5_PTR_SET(g_ArenaHead, HeapBlock, memBase);
        F5_PTR_SET(g_ArenaEnd, HeapBlock, (HeapBlock *)((u8 *)memBase + sz));
        g_ArenaSize = sz;
        g_ArenaFree = memSize - 0x36;
        F5_PTR_SET(memBase->next, HeapBlock, F5_PTR_GET(g_ArenaEnd, HeapBlock));
        F5_PTR_SET(memBase->prev, HeapBlock, NULL);
        memBase->size = sz;
        F5_PTR_SET(memBase->owner, s32, NULL);
        F5_PTR_SET(F5_PTR_GET(g_ArenaEnd, HeapBlock)->next, HeapBlock, NULL);
        F5_PTR_SET(F5_PTR_GET(g_ArenaEnd, HeapBlock)->prev, HeapBlock, memBase);
        F5_PTR_GET(g_ArenaEnd, HeapBlock)->size = 0;
        F5_PTR_SET(F5_PTR_GET(g_ArenaEnd, HeapBlock)->owner, s32, NULL);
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

void *gsys_ArenaAlloc(s32 size, s32 flags) {
    MemNode *cur;
    u32 need;
    void *ret;

    if (F5_PTR_GET(g_ArenaHead, HeapBlock) != NULL) {
        cur = (MemNode *)F5_PTR_GET(g_ArenaHead, HeapBlock);
        need = ((size + 0xF) & ~0xF) + 0x10;
        while (F5_PTR_GET(cur->next, MemNode) != NULL) {
            if (cur->size >= need && cur->flags == 0) {
                MemNode *split = (MemNode *)((u8 *)cur + need);
                ret = cur + 1;
                split->size = cur->size - need;
                F5_PTR_SET(split->prev, MemNode, cur);
                F5_PTR_SET(split->next, MemNode, F5_PTR_GET(cur->next, MemNode));
                split->flags = 0;
                g_ArenaFree -= need;
                F5_PTR_SET(F5_PTR_GET(cur->next, MemNode)->prev, MemNode, cur);
                cur->size = need;
                cur->flags = flags;
                F5_PTR_SET(cur->next, MemNode, split);
                goto done;
            }
            cur = F5_PTR_GET(cur->next, MemNode);
        }
        ret = NULL;
done:
        return ret;
    }
    return NULL;
}

void gsys_ArenaFree(void *ptr) {
    HeapBlock *blk;
    HeapBlock *next;
    HeapBlock *prev;

    blk = (HeapBlock *)((u8 *)ptr - 0x10);
    if (ptr != NULL) {
        g_ArenaFree += blk->size;
        *F5_PTR_GET(blk->owner, s32) = 0;
        F5_PTR_SET(blk->owner, s32, NULL);
        next = F5_PTR_IDX_LOAD(ptr, -4, HeapBlock);
        if (F5_PTR_GET(next->owner, s32) == NULL) {
            blk->size += next->size;
            next = F5_PTR_IDX_LOAD(ptr, -4, HeapBlock);
            if (F5_PTR_GET(next->next, HeapBlock) != NULL) {
                F5_PTR_IDX_STORE(ptr, -4, HeapBlock, F5_PTR_GET(next->next, HeapBlock));
            } else {
                F5_PTR_SET(next->prev, HeapBlock, blk);
            }
        }
        prev = F5_PTR_GET(blk->prev, HeapBlock);
        if (prev != NULL && F5_PTR_GET(prev->owner, s32) == NULL) {
            prev->size += blk->size;
            F5_PTR_SET(F5_PTR_GET(blk->prev, HeapBlock)->next, HeapBlock, F5_PTR_GET(blk->next, HeapBlock));
        }
    }
}

void gsys_ArenaShutdownStub(void) {

}
