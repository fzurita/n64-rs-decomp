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

extern HeapBlock *g_ArenaEnd;
extern s32 g_ArenaSize;

s32 gsys_InitArena(HeapBlock *arg0, s32 arg1) {
    extern HeapBlock *g_ArenaHead;
    extern s32 g_ArenaFree;

    if (arg0 != NULL) {
        s32 sz = arg1 - 0x10;
        g_ArenaHead = arg0;
        g_ArenaEnd = (HeapBlock *)((u8 *)arg0 + sz);
        g_ArenaSize = sz;
        g_ArenaFree = arg1 - 0x36;
        arg0->next = g_ArenaEnd;
        arg0->prev = NULL;
        arg0->size = sz;
        arg0->owner = NULL;
        g_ArenaEnd->next = NULL;
        g_ArenaEnd->prev = arg0;
        g_ArenaEnd->size = 0;
        g_ArenaEnd->owner = NULL;
        return 1;
    }
    g_ArenaHead = NULL;
    return 0;
}

s32 gsys_ArenaGetFree(void) {
    extern s32 g_ArenaHead;
    extern s32 g_ArenaFree;

    if (g_ArenaHead != 0) {
        return g_ArenaFree - 0x23;
    }
    return 0;
}

void *gsys_ArenaAlloc(s32 arg0, s32 arg1) {
    extern MemNode *g_ArenaHead;
    extern u32 g_ArenaFree;

    MemNode *cur;
    u32 need;
    void *ret;

    if (g_ArenaHead != NULL) {
        cur = g_ArenaHead;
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
    extern s32 g_ArenaFree;

    HeapBlock *blk;
    HeapBlock *next;
    HeapBlock *prev;

    blk = (HeapBlock *)((u8 *)arg0 - 0x10);
    if (arg0 != NULL) {
        g_ArenaFree += blk->size;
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
