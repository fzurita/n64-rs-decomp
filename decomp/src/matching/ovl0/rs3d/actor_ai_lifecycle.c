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

extern Slab_800ddbd0 *func_800020c0(s32, s32);
extern s32 func_80076c70();
extern s32 ovl0_func_800d1598();
extern s32 ovl0_func_800dd438();
extern s16 func_800359c8(void *);
extern s32 ovl0_func_800e4510();
extern s32 func_80036144();

void *ovl0_func_800ddbd0(u32 size) {
    extern Slab_800ddbd0 *ovl0_D_800fdcc0;
    extern Slab_800ddbd0 *ovl0_D_800fdcc4;

    s32 i;
    s32 need;
    Slab_800ddbd0 *cur;
    Slab_800ddbd0 *prev;
    s32 start;
    Slot_800ddbd0 *res;

    if (ovl0_D_800fdcc0 == NULL) {
        ovl0_D_800fdcc0 = func_800020c0(sizeof(Slab_800ddbd0), 1);
        if (ovl0_D_800fdcc0 == NULL) {
            return NULL;
        }
        ovl0_D_800fdcc0->prev = NULL;
        ovl0_D_800fdcc0->next = NULL;
        ovl0_D_800fdcc0->freeCount = 4;
        for (need = 0; need < 4; need++) {
            ovl0_D_800fdcc0->freeSlot[need] = 1;
        }
    }

    cur = ovl0_D_800fdcc0;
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

    cur = func_800020c0(sizeof(Slab_800ddbd0), 1);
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
        if (cur == ovl0_D_800fdcc0) {
            ovl0_D_800fdcc0 = cur->next;
        }
        cur->prev = NULL;
        if (ovl0_D_800fdcc4 != NULL) {
            cur->next = ovl0_D_800fdcc4;
            ovl0_D_800fdcc4->prev = cur;
        } else {
            cur->next = NULL;
        }
        ovl0_D_800fdcc4 = cur;
    }

    res = &cur->slots[start];
    res->slab = cur;
    res->count = need;
    res->slot = start;
    return res;
}

void ovl0_func_800dde48(Arg_dde48 *arg0) {
    extern void func_8000227c(void *);
    extern Node10 *ovl0_D_800fdcc0;
    extern Node10 *ovl0_D_800fdcc4;

    Node10 *node = arg0->node;
    s32 count = arg0->count;
    s32 cur = node->f0;
    s32 i;
    u8 was_empty;
    if (cur + count == 4) {
        Node10 **head = (cur == 0) ? &ovl0_D_800fdcc4 : &ovl0_D_800fdcc0;
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == *head) {
            *head = node->next;
        }
        func_8000227c(node);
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
        if (node == ovl0_D_800fdcc4) {
            ovl0_D_800fdcc4 = node->next;
        }
        node->prev = NULL;
        if (ovl0_D_800fdcc0 != NULL) {
            node->next = ovl0_D_800fdcc0;
            ovl0_D_800fdcc0->prev = node;
            ovl0_D_800fdcc0 = node;
            return;
        }
        ovl0_D_800fdcc0 = node;
        node->next = NULL;
    }
}

void ovl0_func_800ddf98(void) {
    extern s32 ovl0_D_800fdcc0;
    extern s32 ovl0_D_800fdcc4;

    ovl0_D_800fdcc0 = 0;
    ovl0_D_800fdcc4 = 0;
    ovl0_D_800fdcc0 = 0;
    ovl0_func_800d1598();
    ovl0_func_800dd438();
    func_80076c70();
}

void ovl0_func_800ddfd4(void) {
    extern s32 func_8000227c();
    extern s32 ovl0_D_800fdcc0;
    extern s32 ovl0_D_800fdcc4;

    s32 temp_a0;
    s32 temp_a0_2;

    if (ovl0_D_800fdcc0 != 0) {
        do {
            temp_a0 = ovl0_D_800fdcc0;
            ovl0_D_800fdcc0 = (*(s32 *)((s8 *)(temp_a0) + (0xC)));
            func_8000227c(temp_a0);
        } while (ovl0_D_800fdcc0 != 0);
    }
    if (ovl0_D_800fdcc4 != 0) {
        do {
            temp_a0_2 = ovl0_D_800fdcc4;
            ovl0_D_800fdcc4 = (*(s32 *)((s8 *)(temp_a0_2) + (0xC)));
            func_8000227c(temp_a0_2);
        } while (ovl0_D_800fdcc4 != 0);
    }
}

s32 ovl0_func_800de048(Obj_800de048 **arg0, s32 arg1, Arg2_800de048 *arg2, void (*arg3)(void *, void *, void *), Arg4_800de048 *arg4) {
    Obj_800de048 *obj = ovl0_func_800ddbd0(arg1 + 0x1AC);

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
        obj->unk130 = func_800359c8(arg2);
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

s32 ovl0_func_800de144(s32 *arg0) {
    ovl0_func_800e4510(*arg0);
    ovl0_func_800dde48(*arg0);
    return 1;
}

void ovl0_func_800de180(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1A4))) != 0) {
        func_80036144((*(u16 *)((s8 *)(arg0) + (0x198))));
    }
}
