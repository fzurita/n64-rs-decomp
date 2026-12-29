/* Merged Pure-C TU: main/sys/engine_task (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct MsgHdr {
    u16 pad0;
    u16 seq;
    u8 flags;
    u8 pad5[3];
    F5_PTR_CELL(void) reply_mq;
    s32 result;
} MsgHdr;
typedef struct EngineTaskRec {
    s32 id;
    u8 prio;
    u8 active;
    u16 msg_cap;
    F5_PTR_CELL(void) stack_top;
    F5_PTR_CELL(u32) sentinel;
    u32 stack_sz;
    F5_PTR_CELL(void) entry;
    F5_PTR_CELL(struct EngineTaskRec) next;
    F5_PTR_CELL(void) msgs;
    u8 thread[0x1B0];
    u8 mq[0x18];
    u32 pad1e8[2];
} EngineTaskRec;
typedef struct TaskRec {
    s32 id;
    u8 prio;
    u8 state;
    u16 msg_cap;
    F5_PTR_CELL(void) stack_top;
    F5_PTR_CELL(s32) sentinel;
    u8 pad10[8];
    F5_PTR_CELL(struct TaskRec) next;
    u8 pad1c[4];
    u8 thread[0x1B0];
    u8 mq[0x18];
    F5_PTR_CELL(void) msg;
} TaskRec;
typedef struct TaskRpcRec {
    s32 id;
    u8 pad4[0x14];
    F5_PTR_CELL(struct TaskRpcRec) next;
    u8 pad1c[0x1B4];
    u8 mq[0x18];
    F5_PTR_CELL(MsgHdr) msg;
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
extern s32 osJamMesg(void *, void *, s32);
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
    F5_PTR_SET(t->stack_top, void, F5_PTR(void, (((F5_PTR_ADDR(t) + total_sz - 8) >> 3) << 3)));
    F5_PTR_SET(t->msgs, void, t + 1);
    F5_PTR_SET(t->next, EngineTaskRec, NULL);
    F5_PTR_SET(t->entry, void, entry);
    t->msg_cap = msg_count;
    t->id = ++engine_task_id_counter;
    sent = F5_PTR(u32, F5_PTR_ADDR(F5_PTR_GET(t->stack_top, void)) - t->stack_sz);
    F5_PTR_SET(t->sentinel, u32, sent);
    t->prio = prio;
    sent[0] = 0xCDCDCDCDU;
    F5_PTR_GET(t->sentinel, u32)[1] = 0xCDCDCDCDU;
    if (t->msg_cap != 0) {
        osCreateMesgQueue(t->mq, F5_PTR_GET(t->msgs, void), t->msg_cap);
    }
    osCreateThread(t->thread, t->id, F5_PTR_GET(t->entry, void), t, F5_PTR_GET(t->stack_top, void), t->prio);
    if (F5_PTR_GET(engine_task_roster, TaskRec) == NULL) {
        F5_PTR_SET(engine_task_roster, TaskRec, (TaskRec *)t);
    } else {
        EngineTaskRec *cur = (EngineTaskRec *)F5_PTR_GET(engine_task_roster, TaskRec);
        while (F5_PTR_GET(cur->next, EngineTaskRec) != NULL) {
            cur = F5_PTR_GET(cur->next, EngineTaskRec);
        }
        F5_PTR_SET(cur->next, EngineTaskRec, t);
    }
    return t->id;
}

s32 engine_task_start(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    cur->state = 2;
    osStartThread(cur->thread);
    return 1;
}

s32 validate_task_sentinel_magic_pair(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    s32 *sent;
    s32 magic;

    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    sent = F5_PTR_GET(cur->sentinel, s32);
    magic = sent[0];
    if (magic != (s32)0xCDCDCDCD || sent[1] != magic) {
        return 0;
    }
    return 1;
}

s32 engine_task_has_pending_msg(s32 taskId) {
    TaskRec *p = F5_PTR_GET(engine_task_roster, TaskRec);
    while (p != NULL && p->id != taskId) {
        p = F5_PTR_GET(p->next, TaskRec);
    }
    if (osRecvMesg(&p->mq, &p->msg, 0) == 0) {
        osJamMesg(&p->mq, &p->msg, 0);
        return 1;
    }
    return 0;
}

void *queue_sync_acquire_gate(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    if (osRecvMesg(cur->mq, &cur->msg, 0) == -1) {
        return NULL;
    }
    return F5_PTR_GET(cur->msg, void);
}

void *drive_sync_wait_result(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    osRecvMesg(cur->mq, &cur->msg, 1);
    return F5_PTR_GET(cur->msg, void);
}

s32 drive_completion_release(s32 srcTaskId, s32 dstTaskId, MsgHdr *msg, s32 flags) {
    TaskRec *dst;
    TaskRec *src;

    dst = F5_PTR_GET(engine_task_roster, TaskRec);
    while (dst != NULL && dst->id != dstTaskId) {
        dst = F5_PTR_GET(dst->next, TaskRec);
    }
    src = F5_PTR_GET(engine_task_roster, TaskRec);
    while (src != NULL && src->id != srcTaskId) {
        src = F5_PTR_GET(src->next, TaskRec);
    }
    msg->flags = 0;
    F5_PTR_SET(msg->reply_mq, void, &src->mq);
    msg->seq = g_engine_task_msg_seq++;

    while (osSendMesg(&dst->mq, msg, 0) == -1) {
        if (!(flags & 1)) return 0;
    }
    return 1;
}

s32 packet_flag40_mark_and_queue_send(void *msg) {
    MsgHdr *hdr = (MsgHdr *)msg;
    hdr->flags |= 0x40;
    osJamMesg(F5_PTR_GET(hdr->reply_mq, void), msg, 1);
    return 1;
}

s32 gsys_PutbackMsg(s32 taskId, void *msg) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    osSendMesg(cur->mq, msg, 1);
    return 1;
}

s32 engine_task_destroy(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    TaskRec *prev = cur;
    while (cur != NULL && cur->id != taskId) {
        prev = cur;
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    cur->state = 0;
    osDestroyThread(cur->thread);
    if (cur == F5_PTR_GET(engine_task_roster, TaskRec)) {
        F5_PTR_SET(engine_task_roster, TaskRec, F5_PTR_GET(cur->next, TaskRec));
    } else {
        F5_PTR_SET(prev->next, TaskRec, F5_PTR_GET(cur->next, TaskRec));
    }
    heap_free(cur);
    return 1;
}

s32 engine_task_send_sync_rpc(s32 srcTaskId, s32 dstTaskId, MsgHdr *msg, s32 flags) {
    TaskRpcRec *dst = (TaskRpcRec *)F5_PTR_GET(engine_task_roster, TaskRec);
    TaskRpcRec *src;
    while (dst != NULL && dst->id != dstTaskId) {
        dst = F5_PTR_GET(dst->next, TaskRpcRec);
    }
    src = (TaskRpcRec *)F5_PTR_GET(engine_task_roster, TaskRec);
    while (src != NULL && src->id != srcTaskId) {
        src = F5_PTR_GET(src->next, TaskRpcRec);
    }
    msg->flags = 0x80;
    F5_PTR_SET(msg->reply_mq, void, src->mq);
    msg->seq = g_engine_task_msg_seq++;
retry:
    if (osSendMesg(dst->mq, msg, 0) == -1) {
        if (flags & 1) goto retry;
        return 0;
    }
    while (1) {
        osRecvMesg(src->mq, &src->msg, 1);
        if (F5_PTR_GET(src->msg, MsgHdr)->seq == msg->seq) {
            break;
        }
        osSendMesg(src->mq, &src->msg, 1);
    }
    return 1;
}

s32 engine_task_set_priority(s32 taskId, u8 prio) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    cur->prio = prio;
    osSetThreadPri(cur->thread, prio);
    return 1;
}

s32 engine_task_yield(s32 taskId) {
    osYieldThread();
    return 1;
}

s32 engine_task_stop(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    cur->state = 4;
    osStopThread(cur->thread);
    return 1;
}

s32 engine_task_resume(s32 taskId) {
    TaskRec *cur = F5_PTR_GET(engine_task_roster, TaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, TaskRec);
    }
    cur->state = 2;
    osStartThread(cur->thread);
    return 1;
}

s32 gsys_GetMsgResult(MsgHdr *msg) {
    return msg->result;
}
