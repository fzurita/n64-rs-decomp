/* Merged Pure-C TU: ovl0/rs3d/actor_ai_lifecycle (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct Slab_800ddbd0 Slab_800ddbd0;
typedef struct {
    Slab_800ddbd0 *slab;
    s8 count;
    s8 slot;
    u8 data[422];
} Slot_800ddbd0;
struct Slab_800ddbd0 {
    u8 freeCount;
    u8 freeSlot[4];
    u8 pad5[3];
    Slab_800ddbd0 *prev;
    Slab_800ddbd0 *next;
    Slot_800ddbd0 slots[4];
};
typedef struct Node10 {
    u8 f0;
    s8 f1[7];
    struct Node10 *prev;
    struct Node10 *next;
} Node10;
typedef struct Arg_dde48 {
    Node10 *node;
    u8 count;
    u8 off;
} Arg_dde48;
typedef struct {
    u8 pad0[0x110];
    s16 unk110;
    s8 unk112;
    u8 pad113[0x15];
    s32 unk128;
    s8 unk12C;
    s8 unk12D;
    u8 pad12E[2];
    s16 unk130;
    u8 pad132[2];
    s8 unk134;
    s8 unk135;
    u8 pad136[0x1A];
    s32 unk150;
    u8 pad154[0x28];
    s32 unk17C;
    u8 pad180[0x18];
    u16 unk198;
    s16 unk19A;
    s32 unk19C;
    s32 unk1A0;
    s8 unk1A4;
    s8 unk1A5;
    s8 unk1A6;
    s8 unk1A7;
    void *unk1A8;
    u8 unk1AC[4];
} Obj_800de048;
typedef struct {
    u8 pad0[0x10];
    void *unk10;
    u8 pad14[2];
    u16 unk16;
} Arg2_800de048;
typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
} Arg4_800de048;

extern Slab_800ddbd0 *heap_alloc(s32, s32);
extern s32 Devastator_ResetLevel();
extern s32 Convoy_ResetLevel();
extern s32 Atpt_ResetLevel();
extern s16 actor_list_alloc_node(void *);
extern s32 ai_clear_target();
extern s32 actor_destroy();

void *actor_ai_pool_alloc(u32 size) {
    extern Slab_800ddbd0 *g_AiFreePages;
    extern Slab_800ddbd0 *g_AiFullPages;

    s32 i;
    s32 need;
    Slab_800ddbd0 *cur;
    Slab_800ddbd0 *prev;
    s32 start;
    Slot_800ddbd0 *res;

    if (g_AiFreePages == NULL) {
        g_AiFreePages = heap_alloc(sizeof(Slab_800ddbd0), 1);
        if (g_AiFreePages == NULL) {
            return NULL;
        }
        g_AiFreePages->prev = NULL;
        g_AiFreePages->next = NULL;
        g_AiFreePages->freeCount = 4;
        for (need = 0; need < 4; need++) {
            g_AiFreePages->freeSlot[need] = 1;
        }
    }

    cur = g_AiFreePages;
    prev = NULL;
    need = (size + 427) / 428;
    while (cur != NULL) {
        if (cur->freeCount >= need) {
            for (start = 0; start < 4 - need; start++) {
                if (cur->freeSlot[start] != 0) {
                    s32 cnt;
                    i = start;
                    cnt = 0;
                    for (; i < start + need; i++) {
                        if (cur->freeSlot[i] == 1) {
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

    cur = heap_alloc(sizeof(Slab_800ddbd0), 1);
    cur->freeCount = 4;
    for (i = 0; i < 4; i++) { cur->freeSlot[i] = 1; }
    start = 0;
    cur->next = NULL;
    cur->prev = prev;
    prev->next = cur;

found:
    for (i = start; i < start + need; i++) {
        cur->freeSlot[i] = 0;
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
    res->slab = cur;
    res->count = need;
    res->slot = start;
    return res;
}

void actor_ai_pool_free(Arg_dde48 *arg0) {
    extern void heap_free(void *);
    extern Node10 *g_AiFreePages;
    extern Node10 *g_AiFullPages;

    Node10 *node = arg0->node;
    s32 count = arg0->count;
    s32 cur = node->f0;
    s32 i;
    u8 was_empty;
    if (cur + count == 4) {
        Node10 **head = (cur == 0) ? &g_AiFullPages : &g_AiFreePages;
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
        node->f1[arg0->off + i] = 1;
    }
    node->f0 += arg0->count;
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

s32 actor_ai_create(Obj_800de048 **arg0, s32 arg1, Arg2_800de048 *arg2, void (*arg3)(void *, void *, void *), Arg4_800de048 *arg4) {
    Obj_800de048 *obj = actor_ai_pool_alloc(arg1 + 0x1AC);

    if (obj != NULL) {
        u16 id;
        *arg0 = obj;
        id = arg2->unk16;
        obj->unk1A4 = 0;
        obj->unk1A6 = 0;
        obj->unk1A5 = 0;
        obj->unk19A = 3;
        obj->unk198 = id;
        if (arg4 == NULL) {
            obj->unk1A7 = 0;
        } else {
            obj->unk1A7 = 1;
            obj->unk19C = arg4->unk14;
            obj->unk1A0 = arg4->unk10;
        }
        obj->unk112 = 0;
        obj->unk110 = 0;
        obj->unk134 = 0;
        obj->unk135 = 0;
        obj->unk128 = 0;
        obj->unk12C = 6;
        obj->unk12D = 6;
        obj->unk130 = actor_list_alloc_node(arg2);
        obj->unk150 = 0;
        obj->unk17C = 0;
        arg2->unk10 = obj;
        obj->unk1A8 = obj->unk1AC;
        if (arg3 != NULL) {
            arg3(arg2, obj->unk1AC, arg4);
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
