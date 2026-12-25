/* Merged Pure-C TU: main/sys/engine_task (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct MsgHdr {
    u16 pad0;
    u16 seq;
    u8 flags;
    u8 pad5[3];
    void *reply_mq;
} MsgHdr;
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
typedef struct TaskRec {
    s32 id;
    u8 prio;
    u8 state;
    u16 msg_cap;
    void *stack_top;
    s32 *sentinel;
    u8 pad10[8];
    struct TaskRec *next;
    u8 pad1c[4];
    u8 thread[0x1B0];
    u8 mq[0x18];
    void *msg;
} TaskRec;
typedef struct TaskRpcRec {
    s32 id;
    u8 pad4[0x14];
    struct TaskRpcRec *next;
    u8 pad1c[0x1B4];
    u8 mq[0x18];
    MsgHdr *msg;
} TaskRpcRec;

extern s32 engine_task_id_counter;
extern u16 g_engine_task_msg_seq;
extern F5_PTR_CELL(TaskRec) engine_task_roster;

extern EngineTaskRec *heap_alloc(u32, u16);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void *, void *, void *, s32);
extern void osStartThread(void *);
extern void heap_free(void *);
extern void osDestroyThread(void *);
extern void osSetThreadPri(void *, s32);
extern void osYieldThread(void);
extern void osStopThread(void *);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osJamMesg(void *, s32, s32);
extern s32 osSendMesg(void *, void *, s32);

s32 engine_task_roster_and_id_counter_zero(void) {
    F5_PTR_SET(engine_task_roster, TaskRec, NULL);
    engine_task_id_counter = 0;
    g_engine_task_msg_seq = 0;
    return 1;
}

s32 gsys_ShutdownThreads(void) {
    return 1;
}

s32 engine_task_alloc(u16 msg_count, u32 stack_sz, u8 prio, void *entry) {
    u32 total_sz;
    EngineTaskRec *t;
    u32 *sent;

    { u32 pad_sz = ((stack_sz + 0x20) >> 3) << 3; u32 msg_sz = msg_count << 2; u32 base = pad_sz + 0x1F0; total_sz = msg_sz + base; }
    t = heap_alloc(total_sz, 0x81);
    t->active = 1;
    t->stack_sz = ((stack_sz + 7) >> 3) << 3;
    t->stack_top = (void *)((((u32)t + total_sz - 8) >> 3) << 3);
    t->msgs = (u8 *)t + 0x1F0;
    t->next = NULL;
    t->entry = entry;
    t->msg_cap = msg_count;
    t->id = ++engine_task_id_counter;
    sent = (u32 *)((u32)t->stack_top - t->stack_sz);
    t->sentinel = sent;
    t->prio = prio;
    sent[0] = 0xCDCDCDCDU;
    t->sentinel[1] = 0xCDCDCDCDU;
    if (t->msg_cap != 0) {
        osCreateMesgQueue(t->mq, t->msgs, t->msg_cap);
    }
    osCreateThread(t->thread, t->id, t->entry, t, t->stack_top, t->prio);
    if (F5_PTR_GET(engine_task_roster, TaskRec) == NULL) {
        F5_PTR_SET(engine_task_roster, TaskRec, (TaskRec *)t);
    } else {
        EngineTaskRec *cur = (EngineTaskRec *)F5_PTR_GET(engine_task_roster, TaskRec);
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = t;
    }
    return t->id;
}

s32 engine_task_start(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    cur->state = 2;
    osStartThread(cur->thread);
    return 1;
}

s32 validate_task_sentinel_magic_pair(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    s32 *sent;
    s32 magic;

    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    sent = cur->sentinel;
    magic = sent[0];
    if (magic != (s32)0xCDCDCDCD || sent[1] != magic) {
        return 0;
    }
    return 1;
}

s32 engine_task_has_pending_msg(s32 arg0) {
    TaskRec *p = F5_PTR_GET(engine_task_roster, TaskRec);
    while (p != NULL && p->id != arg0) {
        p = p->next;
    }
    if (osRecvMesg(&p->mq, &p->msg, 0) == 0) {
        osJamMesg(&p->mq, &p->msg, 0);
        return 1;
    }
    return 0;
}

void *queue_sync_acquire_gate(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    if (osRecvMesg(cur->mq, &cur->msg, 0) == -1) {
        return NULL;
    }
    return cur->msg;
}

void *drive_sync_wait_result(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    osRecvMesg(cur->mq, &cur->msg, 1);
    return cur->msg;
}

s32 drive_completion_release(s32 arg0, s32 arg1, MsgHdr *arg2, s32 arg3) {
    TaskRec *dst;
    TaskRec *src;

    dst = F5_PTR_GET(engine_task_roster, TaskRec);
    while (dst != NULL && dst->id != arg1) {
        dst = dst->next;
    }
    src = F5_PTR_GET(engine_task_roster, TaskRec);
    while (src != NULL && src->id != arg0) {
        src = src->next;
    }
    arg2->flags = 0;
    arg2->reply_mq = &src->mq;
    arg2->seq = g_engine_task_msg_seq++;

    while (osSendMesg(&dst->mq, arg2, 0) == -1) {
        if (!(arg3 & 1)) return 0;
    }
    return 1;
}

s32 packet_flag40_mark_and_queue_send(void *arg0) {
    MsgHdr *hdr = (MsgHdr *)arg0;
    hdr->flags |= 0x40;
    osJamMesg(hdr->reply_mq, arg0, 1);
    return 1;
}

s32 gsys_PutbackMsg(s32 arg0, void *arg1) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    osSendMesg(cur->mq, arg1, 1);
    return 1;
}

s32 engine_task_destroy(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    TaskRec *prev = cur;
    while (cur != NULL && cur->id != arg0) {
        prev = cur;
        cur = cur->next;
    }
    cur->state = 0;
    osDestroyThread(cur->thread);
    if (cur == F5_PTR_GET(engine_task_roster, TaskRec)) {
        F5_PTR_SET(engine_task_roster, TaskRec, cur->next);
    } else {
        prev->next = cur->next;
    }
    heap_free(cur);
    return 1;
}

s32 engine_task_send_sync_rpc(s32 arg0, s32 arg1, MsgHdr *arg2, s32 arg3) {
    TaskRpcRec *dst = (TaskRpcRec *)F5_PTR_GET(engine_task_roster, TaskRec);
    TaskRpcRec *src;
    while (dst != NULL && dst->id != arg1) {
        dst = dst->next;
    }
    src = (TaskRpcRec *)F5_PTR_GET(engine_task_roster, TaskRec);
    while (src != NULL && src->id != arg0) {
        src = src->next;
    }
    arg2->flags = 0x80;
    arg2->reply_mq = src->mq;
    arg2->seq = g_engine_task_msg_seq++;
retry:
    if (osSendMesg(dst->mq, arg2, 0) == -1) {
        if (arg3 & 1) goto retry;
        return 0;
    }
    while (1) {
        osRecvMesg(src->mq, &src->msg, 1);
        if (src->msg->seq == arg2->seq) {
            break;
        }
        osSendMesg(src->mq, &src->msg, 1);
    }
    return 1;
}

s32 engine_task_set_priority(s32 arg0, u8 arg1) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    cur->prio = arg1;
    osSetThreadPri(cur->thread, arg1);
    return 1;
}

s32 engine_task_yield(s32 arg0) {
    osYieldThread();
    return 1;
}

s32 engine_task_stop(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    cur->state = 4;
    osStopThread(cur->thread);
    return 1;
}

s32 engine_task_resume(s32 arg0) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    cur->state = 2;
    osStartThread(cur->thread);
    return 1;
}

s32 gsys_GetMsgResult(void *arg0) {
    return (*(s32 *)((s8 *)(arg0) + (0xC)));
}
