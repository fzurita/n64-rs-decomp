/* Merged Pure-C TU: ovl0/rs3d/actor_ai_lifecycle (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct AiVarsPage AiVarsPage;
typedef struct {
    AiVarsPage *page;
    s8 count;
    s8 slot;
    u8 data[422];
} AiVarsSlot;
struct AiVarsPage {
    u8 freeCount;
    u8 slotFree[4];
    u8 pad5[3];
    AiVarsPage *prev;
    AiVarsPage *next;
    AiVarsSlot slots[4];
};
typedef struct AiVarsPageNode {
    u8 freeCount;
    s8 slotFree[7];
    struct AiVarsPageNode *prev;
    struct AiVarsPageNode *next;
} AiVarsPageNode;
typedef struct AiVarsHdr {
    AiVarsPageNode *page;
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
    void *vars;
    u8 varsData[4];
} AiRec;
typedef struct {
    u8 pad0[0x10];
    void *ai;
    u8 pad14[2];
    u16 id;
} AiGameObj;
typedef struct {
    u8 pad0[0x10];
    s32 killed;
    s32 alive;
} AiSpawnParams;

extern AiVarsPage *heap_alloc(s32, s32);
extern s32 Devastator_ResetLevel();
extern s32 Convoy_ResetLevel();
extern s32 Atpt_ResetLevel();
extern s16 actor_list_alloc_node(void *);
extern s32 ai_clear_target();
extern s32 actor_destroy();

void *actor_ai_pool_alloc(u32 size) {
    extern AiVarsPage *g_AiFreePages;
    extern AiVarsPage *g_AiFullPages;

    s32 i;
    s32 need;
    AiVarsPage *cur;
    AiVarsPage *prev;
    s32 start;
    AiVarsSlot *res;

    if (g_AiFreePages == NULL) {
        g_AiFreePages = heap_alloc(sizeof(AiVarsPage), 1);
        if (g_AiFreePages == NULL) {
            return NULL;
        }
        g_AiFreePages->prev = NULL;
        g_AiFreePages->next = NULL;
        g_AiFreePages->freeCount = 4;
        for (need = 0; need < 4; need++) {
            g_AiFreePages->slotFree[need] = 1;
        }
    }

    cur = g_AiFreePages;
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
        cur = cur->next;
    }

    cur = heap_alloc(sizeof(AiVarsPage), 1);
    cur->freeCount = 4;
    for (i = 0; i < 4; i++) { cur->slotFree[i] = 1; }
    start = 0;
    cur->next = NULL;
    cur->prev = prev;
    prev->next = cur;

found:
    for (i = start; i < start + need; i++) {
        cur->slotFree[i] = 0;
    }
    cur->freeCount -= need;
    if (cur->freeCount == 0) {
        if (cur->prev != NULL) {
            cur->prev->next = cur->next;
        }
        if (cur->next != NULL) {
            cur->next->prev = cur->prev;
        }
        if (cur == g_AiFreePages) {
            g_AiFreePages = cur->next;
        }
        cur->prev = NULL;
        if (g_AiFullPages != NULL) {
            cur->next = g_AiFullPages;
            g_AiFullPages->prev = cur;
        } else {
            cur->next = NULL;
        }
        g_AiFullPages = cur;
    }

    res = &cur->slots[start];
    res->page = cur;
    res->count = need;
    res->slot = start;
    return res;
}

void actor_ai_pool_free(AiVarsHdr *arg0) {
    extern void heap_free(void *);
    extern AiVarsPageNode *g_AiFreePages;
    extern AiVarsPageNode *g_AiFullPages;

    AiVarsPageNode *node = arg0->page;
    s32 count = arg0->count;
    s32 cur = node->freeCount;
    s32 i;
    u8 was_empty;
    if (cur + count == 4) {
        AiVarsPageNode **head = (cur == 0) ? &g_AiFullPages : &g_AiFreePages;
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == *head) {
            *head = node->next;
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
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == g_AiFullPages) {
            g_AiFullPages = node->next;
        }
        node->prev = NULL;
        if (g_AiFreePages != NULL) {
            node->next = g_AiFreePages;
            g_AiFreePages->prev = node;
            g_AiFreePages = node;
            return;
        }
        g_AiFreePages = node;
        node->next = NULL;
    }
}

void actor_ai_pool_init(void) {
    extern s32 g_AiFreePages;
    extern s32 g_AiFullPages;

    g_AiFreePages = 0;
    g_AiFullPages = 0;
    g_AiFreePages = 0;
    Convoy_ResetLevel();
    Atpt_ResetLevel();
    Devastator_ResetLevel();
}

void actor_ai_pool_shutdown(void) {
    extern s32 heap_free();
    extern s32 g_AiFreePages;
    extern s32 g_AiFullPages;

    s32 temp_a0;
    s32 temp_a0_2;

    if (g_AiFreePages != 0) {
        do {
            temp_a0 = g_AiFreePages;
            g_AiFreePages = (*(s32 *)((s8 *)(temp_a0) + (0xC)));
            heap_free(temp_a0);
        } while (g_AiFreePages != 0);
    }
    if (g_AiFullPages != 0) {
        do {
            temp_a0_2 = g_AiFullPages;
            g_AiFullPages = (*(s32 *)((s8 *)(temp_a0_2) + (0xC)));
            heap_free(temp_a0_2);
        } while (g_AiFullPages != 0);
    }
}

s32 actor_ai_create(AiRec **arg0, s32 arg1, AiGameObj *arg2, void (*arg3)(void *, void *, void *), AiSpawnParams *arg4) {
    AiRec *obj = actor_ai_pool_alloc(arg1 + 0x1AC);

    if (obj != NULL) {
        u16 id;
        *arg0 = obj;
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
        arg2->ai = obj;
        obj->vars = obj->varsData;
        if (arg3 != NULL) {
            arg3(arg2, obj->varsData, arg4);
        }
        return 1;
    }
    return 0;
}

s32 actor_ai_destroy(s32 *arg0) {
    ai_clear_target(*arg0);
    actor_ai_pool_free(*arg0);
    return 1;
}

void actor_ai_despawn_if_flagged(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1A4))) != 0) {
        actor_destroy((*(u16 *)((s8 *)(arg0) + (0x198))));
    }
}
