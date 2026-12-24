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

typedef struct Slab {
    s8 top;
    s8 freeIds[64];
    u8 pad41[3];
    struct Slab *prev;
    struct Slab *next;
    u8 data[0x2000];
} Slab;

typedef struct {
    u8 pad0[4];
    void *mem;
    u8 pad8[0xC];
    u16 flags;
    u16 pad16;
    u8 slotId;
} ObjNode;

extern void *func_800020c0(s32, s32);
extern Slab *D_80121790;
extern Slab *D_80121794;

void func_80035e1c(ObjNode *arg0) {
    Slab **head;
    Slab *slab;

    if (arg0->flags & 4) {
        return;
    }
    if (arg0->flags & 1) {
        head = &D_80121790;
    } else {
        head = &D_80121794;
    }
    slab = *head;
    if (slab == NULL) {
        s32 i;
        u8 *q;
        slab = (Slab *)func_800020c0(0x204C, 0);
        slab->prev = NULL;
        slab->next = NULL;
        i = 63;
        q = (u8 *)slab + i;
        do {
            q[1] = i--;
            q--;
        } while (i >= 0);
        slab->top = (arg0->flags & 1) ? 63 : 31;
        *head = slab;
    }
    arg0->slotId = slab->freeIds[slab->top];
    if (arg0->flags & 1) {
        arg0->mem = &slab->data[slab->freeIds[slab->top--] << 7];
    } else {
        arg0->mem = &slab->data[slab->freeIds[slab->top--] << 8];
    }
    if (slab->top < 0) {
        if (slab->prev != NULL) {
            slab->prev->next = slab->next;
        } else {
            *head = slab->next;
        }
        if (slab->next != NULL) {
            slab->next->prev = slab->prev;
        }
        slab->prev = NULL;
        slab->next = NULL;
    } else if (slab->prev != NULL && slab->top < slab->prev->top) {
        if (slab->next != NULL) {
            slab->next->prev = slab->prev;
        }
        slab->prev->next = slab->next;
        slab->next = slab->prev;
        if (slab->prev->prev != NULL) {
            slab->prev->prev->next = slab;
        } else {
            *head = slab;
        }
        slab->prev = slab->prev->prev;
        slab->next->prev = slab;
    }
}
