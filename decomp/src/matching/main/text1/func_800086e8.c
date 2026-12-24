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

typedef struct BlockNode {
    struct BlockNode *next;
    struct BlockNode *prev;
} BlockNode;

typedef struct {
    BlockNode *f0;
    BlockNode *f4[2];
    BlockNode *fC[2];
    BlockNode *f14;
    BlockNode *f18;
} UncacheSlot;

extern UncacheSlot D_80104720[0x40];
extern u16 D_80104e20;
extern BlockNode *D_80107fa0;

static __inline__ void free_chain(BlockNode *head) {
    if (head != NULL) {
        BlockNode *tail = head;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = D_80107fa0;
        if (D_80107fa0 != NULL) {
            D_80107fa0->prev = tail;
        }
        D_80107fa0 = head;
        head->prev = NULL;
    }
}

void func_800086e8(void) {
    s32 i, j;

    for (i = 0; i < D_80104e20; i++) {
        free_chain(D_80104720[i].f0);
        for (j = 0; j < 2; j++) {
            free_chain(D_80104720[i].f4[j]);
            free_chain(D_80104720[i].fC[j]);
        }
        free_chain(D_80104720[i].f18);
        free_chain(D_80104720[i].f14);
    }
    D_80104e20 = 0;
}
