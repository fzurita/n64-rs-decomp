typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct EngineTaskRec {
    s32 id;
    u8 prio;
    u8 active;
    u16 msg_cap;
    void *stack_top;
    u32 *sentinel;
    u32 stack_sz;
    void *entry;
    struct EngineTaskRec *next;
    void *msgs;
    u8 thread[0x1B0];
    u8 mq[0x18];
    u32 pad1e8[2];
} EngineTaskRec;

extern EngineTaskRec *func_800020c0(u32, u16);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void *, void *, void *, s32);

extern EngineTaskRec *D_801044c0;
extern s32 D_801044c4;

s32 func_80007358(u16 msg_count, u32 stack_sz, u8 prio, void *entry) {
    u32 total_sz;
    EngineTaskRec *t;
    u32 *sent;

    { u32 pad_sz = ((stack_sz + 0x20) >> 3) << 3; u32 msg_sz = msg_count << 2; u32 base = pad_sz + 0x1F0; total_sz = msg_sz + base; }
    t = func_800020c0(total_sz, 0x81);
    t->active = 1;
    t->stack_sz = ((stack_sz + 7) >> 3) << 3;
    t->stack_top = (void *)((((u32)t + total_sz - 8) >> 3) << 3);
    t->msgs = (u8 *)t + 0x1F0;
    t->next = NULL;
    t->entry = entry;
    t->msg_cap = msg_count;
    t->id = ++D_801044c4;
    sent = (u32 *)((u32)t->stack_top - t->stack_sz);
    t->sentinel = sent;
    t->prio = prio;
    sent[0] = 0xCDCDCDCDU;
    t->sentinel[1] = 0xCDCDCDCDU;
    if (t->msg_cap != 0) {
        osCreateMesgQueue(t->mq, t->msgs, t->msg_cap);
    }
    osCreateThread(t->thread, t->id, t->entry, t, t->stack_top, t->prio);
    if (D_801044c0 == NULL) {
        D_801044c0 = t;
    } else {
        EngineTaskRec *cur = D_801044c0;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = t;
    }
    return t->id;
}
