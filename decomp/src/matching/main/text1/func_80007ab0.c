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

extern void *func_800020c0(s32, s32);
extern void func_80007bac(void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osSetTimer(void *, u64, u64, void *, void *);
extern void osStartThread(void *);
extern TimerCtx D_801044d0;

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
