/* Merged Pure-C TU: ovl0/rs3d/actor_ai_lifecycle (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"

typedef struct AiVarsPage AiVarsPage;
struct AiVarsPage {
    u8 freeCount;
    u8 slotFree[4];
    F5_PTR_CELL(AiVarsPage) prev;
    F5_PTR_CELL(AiVarsPage) next;
    AiRec slots[4];
};
typedef struct {
    f32 cosLimit;
    f32 range;
    f32 playerCosLimit;
    f32 playerRange;
    f32 timer;
    F5_PTR_CELL(char) actorName;
    s8 mode1;
    s8 mode2;
    u16 id;
    u16 group;
    u16 node;
    u8 active;
    u8 enabled;
    u8 idleOnly;
    u8 playerLock;
} AiTarget;
typedef s32 (*AiGunCallback)(void *, s8);
typedef struct {
    f32 period;
    f32 pause;
    f32 variance;
    f32 timer;
    f32 delay;
    f32 damageScale;
    F5_FPTR_CELL(AiGunCallback) callback;
    s16 shots;
    s16 shot;
    f32 fireRange;
    s16 rangeX100;
    s16 projSpeedX100;
    u8 burst;
    s8 blocked;
    s8 cone;
    u8 armed;
} AiGun;
typedef struct {
    Vec3f pos;
    F5_PTR_CELL(void) cloneParam;
    F5_PTR_CELL(s32) killed;
    F5_PTR_CELL(s32) alive;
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
    AiRec *res;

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
    F5_PTR_SET(res->allocPage, void, cur);
    res->allocCount = need;
    res->allocSlot = start;
    return res;
}

void actor_ai_pool_free(AiRec *hdr) {
    AiVarsPage *node = F5_PTR_GET(hdr->allocPage, AiVarsPage);
    s32 count = hdr->allocCount;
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
    for (i = 0; i < hdr->allocCount; i++) {
        node->slotFree[hdr->allocSlot + i] = 1;
    }
    node->freeCount += hdr->allocCount;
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
    AiVarsPage *freePage;
    AiVarsPage *fullPage;

    if (F5_PTR_GET(g_AiFreePages, AiVarsPage) != NULL) {
        do {
            freePage = F5_PTR_GET(g_AiFreePages, AiVarsPage);
            F5_PTR_SET(g_AiFreePages, AiVarsPage, F5_PTR_GET(freePage->next, AiVarsPage));
            heap_free(freePage);
        } while (F5_PTR_GET(g_AiFreePages, AiVarsPage) != NULL);
    }
    if (F5_PTR_GET(g_AiFullPages, AiVarsPage) != NULL) {
        do {
            fullPage = F5_PTR_GET(g_AiFullPages, AiVarsPage);
            F5_PTR_SET(g_AiFullPages, AiVarsPage, F5_PTR_GET(fullPage->next, AiVarsPage));
            heap_free(fullPage);
        } while (F5_PTR_GET(g_AiFullPages, AiVarsPage) != NULL);
    }
}

s32 actor_ai_create(F5_PTR_CELL(AiRec) *outAi, s32 varsSize, GameObj *actor, void (*initFn)(void *, void *, void *), AiSpawnParams *spawnParams) {
    AiRec *obj = actor_ai_pool_alloc(varsSize + 0x1AC);

    if (obj != NULL) {
        u16 id;
        F5_PTR_SET(*outAi, AiRec, obj);
        id = actor->id;
        obj->ownsObject = 0;
        obj->leftByPath = 0;
        obj->applyFlags = 0;
        obj->mode = 3;
        obj->myId = id;
        if (spawnParams == NULL) {
            obj->healthIsValue = 0;
        } else {
            obj->healthIsValue = 1;
            F5_PTR_SET(obj->groupCount, s32, F5_PTR_GET(spawnParams->alive, s32));
            F5_PTR_SET(obj->groupCount2, s32, F5_PTR_GET(spawnParams->killed, s32));
        }
        obj->moveMode = 0;
        obj->moveFlags = 0;
        ((AiTarget *)obj->targetRaw)->active = 0;
        ((AiTarget *)obj->targetRaw)->enabled = 0;
        F5_PTR_SET(((AiTarget *)obj->targetRaw)->actorName, char, NULL);
        ((AiTarget *)obj->targetRaw)->mode1 = 6;
        ((AiTarget *)obj->targetRaw)->mode2 = 6;
        ((AiTarget *)obj->targetRaw)->group = actor_list_alloc_node(actor);
        F5_FPTR_SET(((AiGun *)obj->gunsRaw)[0].callback, AiGunCallback, NULL);
        F5_FPTR_SET(((AiGun *)obj->gunsRaw)[1].callback, AiGunCallback, NULL);
        F5_PTR_SET(actor->ai, void, obj);
        F5_PTR_SET(obj->vars, void, obj + 1);
        if (initFn != NULL) {
            initFn(actor, obj + 1, spawnParams);
        }
        return 1;
    }
    return 0;
}

s32 actor_ai_destroy(F5_PTR_CELL(void) *aiPtr) {
    ai_clear_target(F5_PTR_GET(*aiPtr, void));
    actor_ai_pool_free(F5_PTR_GET(*aiPtr, AiRec));
    return 1;
}

void actor_ai_despawn_if_flagged(AiRec *ai) {
    if (ai->ownsObject != 0) {
        actor_destroy(ai->myId);
    }
}
