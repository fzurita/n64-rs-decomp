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

typedef struct MsgHdr {
    u16 pad0;
    u16 seq;
    u8 flags;
    u8 pad5[3];
    void *reply_mq;
} MsgHdr;
typedef struct TaskRec {
    s32 id;
    u8 pad4[0x14];
    struct TaskRec *next;
    u8 pad1c[0x1B4];
    u8 mq[0x18];
    MsgHdr *msg;
} TaskRec;
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern TaskRec *D_801044c0;
extern u16 D_801044c8;
s32 func_80007878(s32 arg0, s32 arg1, MsgHdr *arg2, s32 arg3) {
    TaskRec *dst = D_801044c0;
    TaskRec *src;
    while (dst != NULL && dst->id != arg1) {
        dst = dst->next;
    }
    src = D_801044c0;
    while (src != NULL && src->id != arg0) {
        src = src->next;
    }
    arg2->flags = 0x80;
    arg2->reply_mq = src->mq;
    arg2->seq = D_801044c8++;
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
