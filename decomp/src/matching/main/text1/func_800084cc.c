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
static __inline__ DLChunk *pop_chunk(void) {
    DLChunk *res = D_80107fa0;
    if (res == NULL) {
        res = func_8001c560();
        if (res != NULL) {
            DLChunk *tail = res;
            DLChunk *head;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            head = D_80107fa0;
            tail->next = head;
            if (head != NULL) {
                head->prev = tail;
            }
            D_80107fa0 = res;
            res->prev = NULL;
        }
        res = D_80107fa0;
    }
    D_80107fa0 = D_80107fa0->next;
    if (D_80107fa0 != NULL) {
        D_80107fa0->prev = NULL;
    }
    return res;
}

extern DLChunk **D_8010c09c;
void *func_800084cc(void) {
    DLChunk *c = pop_chunk();
    if (*D_8010c09c != NULL) {
        (*D_8010c09c)->prev = c;
    }
    c->next = *D_8010c09c;
    *D_8010c09c = c;
    return (u8 *)c + 8;
}
