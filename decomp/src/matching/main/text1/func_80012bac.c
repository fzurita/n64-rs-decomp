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
typedef struct DLChunk {
    struct DLChunk *next;
    struct DLChunk *prev;
} DLChunk;
extern DLChunk *func_8001c560(void);
extern DLChunk *D_80107fa0;
static __inline__ void prepend_chain(DLChunk *arg0) {
    DLChunk *tail;
    DLChunk *head;
    if (arg0 != NULL) {
        tail = arg0;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        head = D_80107fa0;
        tail->next = head;
        if (head != NULL) {
            head->prev = tail;
        }
        D_80107fa0 = arg0;
        arg0->prev = NULL;
    }
}

DLChunk *func_80012bac(void) {
    DLChunk *res = D_80107fa0;
    if (res == NULL) {
        prepend_chain(func_8001c560());
        res = D_80107fa0;
    }
    D_80107fa0 = D_80107fa0->next;
    if (D_80107fa0 != NULL) {
        D_80107fa0->prev = NULL;
    }
    return res;
}
