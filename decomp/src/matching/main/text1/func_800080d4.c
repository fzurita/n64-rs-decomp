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
typedef struct HalCtx {
    u8 pad[0x61];
    u8 parity;
} HalCtx;
extern void func_80008020(void);
extern DLChunk *D_80107fa0;
extern DLChunk *D_80107fb8[2];
extern DLChunk *D_8010c048[2];
extern DLChunk *D_8010c058[2];
extern DLChunk *D_8010c090[2];
extern DLChunk *D_8010c0a0[2];
extern HalCtx D_8010c430;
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
void func_800080d4(void) {
    prepend_chain(D_80107fb8[D_8010c430.parity]);
    prepend_chain(D_8010c0a0[D_8010c430.parity]);
    prepend_chain(D_8010c048[D_8010c430.parity]);
    prepend_chain(D_8010c090[D_8010c430.parity]);
    prepend_chain(D_8010c058[D_8010c430.parity]);
    D_80107fb8[D_8010c430.parity] = NULL;
    D_8010c0a0[D_8010c430.parity] = NULL;
    D_8010c048[D_8010c430.parity] = NULL;
    D_8010c090[D_8010c430.parity] = NULL;
    D_8010c058[D_8010c430.parity] = NULL;
    func_80008020();
}
