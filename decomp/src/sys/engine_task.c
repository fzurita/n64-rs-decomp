/* Merged Pure-C TU: main/sys/engine_task (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct MsgHdr {
    u16 pad0;
    u16 seq;
    u8 flags;
    F5_PTR_CELL(void) reply_mq;
    s32 result;
} MsgHdr;
typedef struct EngineTaskRec {
    s32 id;
    u8 prio;
    u8 state;
    u16 msg_cap;
    F5_PTR_CELL(void) stack_top;
    F5_PTR_CELL(u32) sentinel;
    u32 stack_sz;
    F5_PTR_CELL(void) entry;
    F5_PTR_CELL(struct EngineTaskRec) next;
    F5_PTR_CELL(void) msgs;
    u8 thread[0x1B0];
    u8 mq[0x18];
    F5_PTR_CELL(void) msg;
    u32 reserved1ec;
} EngineTaskRec;

extern s32 engine_task_id_counter;
extern u16 g_engine_task_msg_seq;
extern F5_PTR_CELL(EngineTaskRec) engine_task_roster;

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
    F5_PTR_SET(engine_task_roster, EngineTaskRec, NULL);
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
    t->state = 1;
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
    if (F5_PTR_GET(engine_task_roster, EngineTaskRec) == NULL) {
        F5_PTR_SET(engine_task_roster, EngineTaskRec, t);
    } else {
        EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
        while (F5_PTR_GET(cur->next, EngineTaskRec) != NULL) {
            cur = F5_PTR_GET(cur->next, EngineTaskRec);
        }
        F5_PTR_SET(cur->next, EngineTaskRec, t);
    }
    return t->id;
}

s32 engine_task_start(s32 taskId) {
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    cur->state = 2;
    osStartThread(cur->thread);
    return 1;
}

s32 validate_task_sentinel_magic_pair(s32 taskId) {
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    s32 *sent;
    s32 magic;

    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    sent = F5_PTR_GET(cur->sentinel, s32);
    magic = sent[0];
    if (magic != (s32)0xCDCDCDCD || sent[1] != magic) {
        return 0;
    }
    return 1;
}

s32 engine_task_has_pending_msg(s32 taskId) {
    EngineTaskRec *p = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (p != NULL && p->id != taskId) {
        p = F5_PTR_GET(p->next, EngineTaskRec);
    }
    if (osRecvMesg(&p->mq, &p->msg, 0) == 0) {
        osJamMesg(&p->mq, &p->msg, 0);
        return 1;
    }
    return 0;
}

void *queue_sync_acquire_gate(s32 taskId) {
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    if (osRecvMesg(cur->mq, &cur->msg, 0) == -1) {
        return NULL;
    }
    return F5_PTR_GET(cur->msg, void);
}

void *drive_sync_wait_result(s32 taskId) {
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    osRecvMesg(cur->mq, &cur->msg, 1);
    return F5_PTR_GET(cur->msg, void);
}

s32 drive_completion_release(s32 srcTaskId, s32 dstTaskId, MsgHdr *msg, s32 flags) {
    EngineTaskRec *dst;
    EngineTaskRec *src;

    dst = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (dst != NULL && dst->id != dstTaskId) {
        dst = F5_PTR_GET(dst->next, EngineTaskRec);
    }
    src = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (src != NULL && src->id != srcTaskId) {
        src = F5_PTR_GET(src->next, EngineTaskRec);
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
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    osSendMesg(cur->mq, msg, 1);
    return 1;
}

s32 engine_task_destroy(s32 taskId) {
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    EngineTaskRec *prev = cur;
    while (cur != NULL && cur->id != taskId) {
        prev = cur;
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    cur->state = 0;
    osDestroyThread(cur->thread);
    if (cur == F5_PTR_GET(engine_task_roster, EngineTaskRec)) {
        F5_PTR_SET(engine_task_roster, EngineTaskRec, F5_PTR_GET(cur->next, EngineTaskRec));
    } else {
        F5_PTR_SET(prev->next, EngineTaskRec, F5_PTR_GET(cur->next, EngineTaskRec));
    }
    heap_free(cur);
    return 1;
}

s32 engine_task_send_sync_rpc(s32 srcTaskId, s32 dstTaskId, MsgHdr *msg, s32 flags) {
    EngineTaskRec *dst = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    EngineTaskRec *src;
    while (dst != NULL && dst->id != dstTaskId) {
        dst = F5_PTR_GET(dst->next, EngineTaskRec);
    }
    src = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (src != NULL && src->id != srcTaskId) {
        src = F5_PTR_GET(src->next, EngineTaskRec);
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
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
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
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    cur->state = 4;
    osStopThread(cur->thread);
    return 1;
}

s32 engine_task_resume(s32 taskId) {
    EngineTaskRec *cur = F5_PTR_GET(engine_task_roster, EngineTaskRec);
    while (cur != NULL && cur->id != taskId) {
        cur = F5_PTR_GET(cur->next, EngineTaskRec);
    }
    cur->state = 2;
    osStartThread(cur->thread);
    return 1;
}

s32 gsys_GetMsgResult(MsgHdr *msg) {
    return msg->result;
}
