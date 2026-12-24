typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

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

extern Slab_800ddbd0 *func_800020c0(s32, s32);
extern Slab_800ddbd0 *ovl0_D_800fdcc0;
extern Slab_800ddbd0 *ovl0_D_800fdcc4;

void *ovl0_func_800ddbd0(u32 size) {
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
