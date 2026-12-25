/* Merged Pure-C TU: ovl0/rs3d/actor_ai_lifecycle (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct AiVarsPage AiVarsPage;
typedef struct {
    F5_PTR_CELL(AiVarsPage) page;
    s8 count;
    s8 slot;
    u8 data[422];
} AiVarsSlot;
struct AiVarsPage {
    u8 freeCount;
    u8 slotFree[4];
    u8 pad5[3];
    F5_PTR_CELL(AiVarsPage) prev;
    F5_PTR_CELL(AiVarsPage) next;
    AiVarsSlot slots[4];
};
typedef struct AiVarsPageNode {
    u8 freeCount;
    s8 slotFree[7];
    F5_PTR_CELL(struct AiVarsPageNode) prev;
    F5_PTR_CELL(struct AiVarsPageNode) next;
} AiVarsPageNode;
typedef struct AiVarsHdr {
    F5_PTR_CELL(AiVarsPage) page;
    u8 count;
    u8 slot;
} AiVarsHdr;
typedef struct {
    u8 pad0[0x110];
    s16 moveFlags;
    s8 moveMode;
    u8 pad113[0x15];
    s32 targetActorName;
    s8 targetMode1;
    s8 targetMode2;
    u8 pad12E[2];
    s16 targetGroup;
    u8 pad132[2];
    s8 targetActive;
    s8 targetEnabled;
    u8 pad136[0x1A];
    s32 gun0Callback;
    u8 pad154[0x28];
    s32 gun1Callback;
    u8 pad180[0x18];
    u16 myId;
    s16 mode;
    s32 groupCount;
    s32 groupCount2;
    s8 ownsObject;
    s8 applyFlags;
    s8 leftByPath;
    s8 healthIsValue;
    F5_PTR_CELL(void) vars;
    u8 varsData[4];
} AiRec;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(void) ai;
    u8 pad14[2];
    u16 id;
} AiGameObj;
typedef struct {
    u8 pad0[0x10];
    s32 killed;
    s32 alive;
} AiSpawnParams;

extern F5_PTR_CELL(AiVarsPage) g_AiFreePages;
extern F5_PTR_CELL(AiVarsPage) g_AiFullPages;

extern AiVarsPage *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void Devastator_ResetLevel(void);
extern void Convoy_ResetLevel(void);
extern void Atpt_ResetLevel(void);
extern s16 actor_list_alloc_node(void *);
extern void ai_clear_target(void *);
extern void actor_destroy(u16);

void *actor_ai_pool_alloc(u32 size) {
    s32 i;
    s32 need;
    AiVarsPage *cur;
    AiVarsPage *prev;
    s32 start;
    AiVarsSlot *res;

    if (F5_PTR_GET(g_AiFreePages, AiVarsPage) == NULL) {
        F5_PTR_SET(g_AiFreePages, AiVarsPage, heap_alloc(sizeof(AiVarsPage), 1));
        if (F5_PTR_GET(g_AiFreePages, AiVarsPage) == NULL) {
            return NULL;
        }
        F5_PTR_SET(F5_PTR_GET(g_AiFreePages, AiVarsPage)->prev, AiVarsPage, NULL);
        F5_PTR_SET(F5_PTR_GET(g_AiFreePages, AiVarsPage)->next, AiVarsPage, NULL);
        F5_PTR_GET(g_AiFreePages, AiVarsPage)->freeCount = 4;
        for (need = 0; need < 4; need++) {
            F5_PTR_GET(g_AiFreePages, AiVarsPage)->slotFree[need] = 1;
        }
    }

    cur = F5_PTR_GET(g_AiFreePages, AiVarsPage);
    prev = NULL;
    need = (size + 427) / 428;
    while (cur != NULL) {
        if (cur->freeCount >= need) {
            for (start = 0; start < 4 - need; start++) {
                if (cur->slotFree[start] != 0) {
                    s32 cnt;
                    i = start;
                    cnt = 0;
                    for (; i < start + need; i++) {
                        if (cur->slotFree[i] == 1) {
                            cnt++;
                        }
                    }
                    if (cnt == need) {
                        goto found;
                    }
                }
            }
        }
        prev = cur;
        cur = F5_PTR_GET(cur->next, AiVarsPage);
    }

    cur = heap_alloc(sizeof(AiVarsPage), 1);
    cur->freeCount = 4;
    for (i = 0; i < 4; i++) { cur->slotFree[i] = 1; }
    start = 0;
    F5_PTR_SET(cur->next, AiVarsPage, NULL);
    F5_PTR_SET(cur->prev, AiVarsPage, prev);
    F5_PTR_SET(prev->next, AiVarsPage, cur);

found:
    for (i = start; i < start + need; i++) {
        cur->slotFree[i] = 0;
    }
    cur->freeCount -= need;
    if (cur->freeCount == 0) {
        if (F5_PTR_GET(cur->prev, AiVarsPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(cur->prev, AiVarsPage)->next, AiVarsPage, F5_PTR_GET(cur->next, AiVarsPage));
        }
        if (F5_PTR_GET(cur->next, AiVarsPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(cur->next, AiVarsPage)->prev, AiVarsPage, F5_PTR_GET(cur->prev, AiVarsPage));
        }
        if (cur == F5_PTR_GET(g_AiFreePages, AiVarsPage)) {
            F5_PTR_SET(g_AiFreePages, AiVarsPage, F5_PTR_GET(cur->next, AiVarsPage));
        }
        F5_PTR_SET(cur->prev, AiVarsPage, NULL);
        if (F5_PTR_GET(g_AiFullPages, AiVarsPage) != NULL) {
            F5_PTR_SET(cur->next, AiVarsPage, F5_PTR_GET(g_AiFullPages, AiVarsPage));
            F5_PTR_SET(F5_PTR_GET(g_AiFullPages, AiVarsPage)->prev, AiVarsPage, cur);
        } else {
            F5_PTR_SET(cur->next, AiVarsPage, NULL);
        }
        F5_PTR_SET(g_AiFullPages, AiVarsPage, cur);
    }

    res = &cur->slots[start];
    F5_PTR_SET(res->page, AiVarsPage, cur);
    res->count = need;
    res->slot = start;
    return res;
}

void actor_ai_pool_free(AiVarsHdr *arg0) {
    AiVarsPage *node = F5_PTR_GET(arg0->page, AiVarsPage);
    s32 count = arg0->count;
    s32 cur = node->freeCount;
    s32 i;
    u8 was_empty;
    if (cur + count == 4) {
        F5_PTR_CELL(AiVarsPage) *head = (cur == 0) ? &g_AiFullPages : &g_AiFreePages;
        if (F5_PTR_GET(node->prev, AiVarsPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(node->prev, AiVarsPage)->next, AiVarsPage, F5_PTR_GET(node->next, AiVarsPage));
        }
        if (F5_PTR_GET(node->next, AiVarsPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(node->next, AiVarsPage)->prev, AiVarsPage, F5_PTR_GET(node->prev, AiVarsPage));
        }
        if (node == F5_PTR_GET(*head, AiVarsPage)) {
            F5_PTR_SET(*head, AiVarsPage, F5_PTR_GET(node->next, AiVarsPage));
        }
        heap_free(node);
        return;
    }
    was_empty = (cur == 0);
    for (i = 0; i < arg0->count; i++) {
        node->slotFree[arg0->slot + i] = 1;
    }
    node->freeCount += arg0->count;
    if (was_empty == 1) {
        if (F5_PTR_GET(node->prev, AiVarsPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(node->prev, AiVarsPage)->next, AiVarsPage, F5_PTR_GET(node->next, AiVarsPage));
        }
        if (F5_PTR_GET(node->next, AiVarsPage) != NULL) {
            F5_PTR_SET(F5_PTR_GET(node->next, AiVarsPage)->prev, AiVarsPage, F5_PTR_GET(node->prev, AiVarsPage));
        }
        if (node == F5_PTR_GET(g_AiFullPages, AiVarsPage)) {
            F5_PTR_SET(g_AiFullPages, AiVarsPage, F5_PTR_GET(node->next, AiVarsPage));
        }
        F5_PTR_SET(node->prev, AiVarsPage, NULL);
        if (F5_PTR_GET(g_AiFreePages, AiVarsPage) != NULL) {
            F5_PTR_SET(node->next, AiVarsPage, F5_PTR_GET(g_AiFreePages, AiVarsPage));
            F5_PTR_SET(F5_PTR_GET(g_AiFreePages, AiVarsPage)->prev, AiVarsPage, node);
            F5_PTR_SET(g_AiFreePages, AiVarsPage, node);
            return;
        }
        F5_PTR_SET(g_AiFreePages, AiVarsPage, node);
        F5_PTR_SET(node->next, AiVarsPage, NULL);
    }
}

void actor_ai_pool_init(void) {
    F5_PTR_SET(g_AiFreePages, AiVarsPage, NULL);
    F5_PTR_SET(g_AiFullPages, AiVarsPage, NULL);
    F5_PTR_SET(g_AiFreePages, AiVarsPage, NULL);
    Convoy_ResetLevel();
    Atpt_ResetLevel();
    Devastator_ResetLevel();
}

void actor_ai_pool_shutdown(void) {
    AiVarsPage *temp_a0;
    AiVarsPage *temp_a0_2;

    if (F5_PTR_GET(g_AiFreePages, AiVarsPage) != NULL) {
        do {
            temp_a0 = F5_PTR_GET(g_AiFreePages, AiVarsPage);
            F5_PTR_SET(g_AiFreePages, AiVarsPage, F5_PTR_GET(temp_a0->next, AiVarsPage));
            heap_free(temp_a0);
        } while (F5_PTR_GET(g_AiFreePages, AiVarsPage) != NULL);
    }
    if (F5_PTR_GET(g_AiFullPages, AiVarsPage) != NULL) {
        do {
            temp_a0_2 = F5_PTR_GET(g_AiFullPages, AiVarsPage);
            F5_PTR_SET(g_AiFullPages, AiVarsPage, F5_PTR_GET(temp_a0_2->next, AiVarsPage));
            heap_free(temp_a0_2);
        } while (F5_PTR_GET(g_AiFullPages, AiVarsPage) != NULL);
    }
}

s32 actor_ai_create(F5_PTR_CELL(AiRec) *arg0, s32 arg1, AiGameObj *arg2, void (*arg3)(void *, void *, void *), AiSpawnParams *arg4) {
    AiRec *obj = actor_ai_pool_alloc(arg1 + 0x1AC);

    if (obj != NULL) {
        u16 id;
        F5_PTR_SET(*arg0, AiRec, obj);
        id = arg2->id;
        obj->ownsObject = 0;
        obj->leftByPath = 0;
        obj->applyFlags = 0;
        obj->mode = 3;
        obj->myId = id;
        if (arg4 == NULL) {
            obj->healthIsValue = 0;
        } else {
            obj->healthIsValue = 1;
            obj->groupCount = arg4->alive;
            obj->groupCount2 = arg4->killed;
        }
        obj->moveMode = 0;
        obj->moveFlags = 0;
        obj->targetActive = 0;
        obj->targetEnabled = 0;
        obj->targetActorName = 0;
        obj->targetMode1 = 6;
        obj->targetMode2 = 6;
        obj->targetGroup = actor_list_alloc_node(arg2);
        obj->gun0Callback = 0;
        obj->gun1Callback = 0;
        F5_PTR_SET(arg2->ai, void, obj);
        F5_PTR_SET(obj->vars, void, obj->varsData);
        if (arg3 != NULL) {
            arg3(arg2, obj->varsData, arg4);
        }
        return 1;
    }
    return 0;
}

s32 actor_ai_destroy(F5_PTR_CELL(void) *arg0) {
    ai_clear_target(F5_PTR_GET(*arg0, void));
    actor_ai_pool_free(F5_PTR_GET(*arg0, AiVarsHdr));
    return 1;
}

void actor_ai_despawn_if_flagged(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1A4))) != 0) {
        actor_destroy((*(u16 *)((s8 *)(arg0) + (0x198))));
    }
}
