/* Merged Pure-C TU: main/text1/tu_80007ab0 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 f0;
    void *stack;
    u32 interval;
    u32 padC;
    u8 timer[0x20];
    u8 mq[0x18];
    void *msgbuf[2];
    u8 thread[0x1B0];
} TimerCtx;

extern TimerCtx D_801044d0;
extern s32 D_80104500;

extern void *func_800020c0(s32, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osSetTimer(void *, u64, u64, void *, void *);
extern void osStartThread(void *);
extern s32 osRecvMesg();
extern void osYieldThread();
void func_80007bac(void);

void func_80007ab0(s32 arg0, u32 arg1) {
    u32 ticks;
    osCreateMesgQueue(&D_801044d0.mq, &D_801044d0.msgbuf, 2);
    D_801044d0.stack = func_800020c0(0x2000, 0x80);
    osCreateThread(&D_801044d0.thread, 0, func_80007bac, NULL, (u8 *)D_801044d0.stack + 0x400, 0x14);
    osStartThread(&D_801044d0.thread);
    ticks = arg1 * 0xB71B;
    D_801044d0.f0 = arg0;
    D_801044d0.interval = ticks;
    osSetTimer(&D_801044d0.timer, 0, (u64)ticks, &D_801044d0.mq, NULL);
}

void func_80007bac(void) {
    do {
        osRecvMesg(&D_80104500, 0, 1);
        osYieldThread();
        (*(s32 (**)())((s8 *)(&D_80104500) + (-0x30)))();
    } while (1);
}
