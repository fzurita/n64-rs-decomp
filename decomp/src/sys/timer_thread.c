/* Merged Pure-C TU: main/sys/timer_thread (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 callback;
    F5_PTR_CELL(void) stack;
    u32 interval;
    u32 padC;
    u8 timer[0x20];
    u8 mq[0x18];
    F5_PTR_CELL(void) msgbuf[2];
    u8 thread[0x1B0];
} TimerCtx;

extern TimerCtx g_timer_thread_ctx;
extern s32 g_timer_thread_mq;

extern void *heap_alloc(s32, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern int osSetTimer(void *, u64, u64, void *, void *);
extern void osStartThread(void *);
extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
void timer_thread_entry(void);

void timer_thread_start(s32 callback, u32 interval_ms) {
    u32 ticks;
    osCreateMesgQueue(&g_timer_thread_ctx.mq, &g_timer_thread_ctx.msgbuf, 2);
    F5_PTR_SET(g_timer_thread_ctx.stack, void, heap_alloc(0x2000, 0x80));
    osCreateThread(&g_timer_thread_ctx.thread, 0, timer_thread_entry, NULL, (u8 *)F5_PTR_GET(g_timer_thread_ctx.stack, void) + 0x400, 0x14);
    osStartThread(&g_timer_thread_ctx.thread);
    ticks = interval_ms * 0xB71B;
    g_timer_thread_ctx.callback = callback;
    g_timer_thread_ctx.interval = ticks;
    osSetTimer(&g_timer_thread_ctx.timer, 0, (u64)ticks, &g_timer_thread_ctx.mq, NULL);
}

void timer_thread_entry(void) {
    do {
        osRecvMesg(&g_timer_thread_mq, 0, 1);
        osYieldThread();
        (*(s32 (**)())((s8 *)(&g_timer_thread_mq) + (-0x30)))();
    } while (1);
}
