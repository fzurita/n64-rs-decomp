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

typedef struct OSThread_s {
    struct OSThread_s *next;
    u8 pad04[0x0C];
    s16 state;
} OSThread;

typedef struct OSMesgQueue_s {
    OSThread *mtqueue;
    OSThread *fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    void **msg;
} OSMesgQueue;

extern void os_thread_suspend_park(OSThread **);
extern OSThread *os_thread_pop(OSThread **);
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern s32 osStartThread(OSThread *);
extern OSThread *os_running_thread;

s32 osRecvMesg(OSMesgQueue *mq, void **msg, s32 flags) {
    s32 saveMask;

    saveMask = __osDisableInt();
    while (mq->validCount == 0) {
        if (flags == 0) {
            __osRestoreInt(saveMask);
            return -1;
        }
        os_running_thread->state = 8;
        os_thread_suspend_park(&mq->mtqueue);
    }
    if (msg != NULL) {
        *msg = mq->msg[mq->first];
    }
    mq->validCount--;
    mq->first = (mq->first + 1) % mq->msgCount;
    if (mq->fullqueue->next != NULL) {
        osStartThread(os_thread_pop(&mq->fullqueue));
    }
    __osRestoreInt(saveMask);
    return 0;
}
