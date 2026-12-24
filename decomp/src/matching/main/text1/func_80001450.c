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

typedef struct DmaReq {
    s32 len;
    void *src;
    void *dst;
} DmaReq;
typedef struct BootCfg {
    s32 f0;
    void (*entry)(s32 *);
    s32 timer_cb;
    s32 timer_ms;
    u8 pad10[0xC];
    s32 f1c;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23;
    u16 f24;
    u16 pad26;
    s32 f28;
} BootCfg;
extern void pad_gate_msgq_init(void);
extern void func_80005dcc(DmaReq *, s32, void *);
extern void func_80007ab0(s32, s32);
extern void func_8001e844(s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void func_80026140(void *, s32);
extern s32 osRecvMesg(void *, s32, s32);
extern void osStopThread(void *);
extern s32 func_80087100(s32, u8, u8, u8, u16, s32);
extern void hwSetHooks(void *);
extern u8 EntryPoint[];
extern s32 D_8002e590;
extern u8 D_800fedf0[];
extern u8 D_800fee00;
extern s32 D_800fefc0;
extern s32 D_800ffbf8;
extern u8 D_80100400[];
extern BootCfg *D_801018a0;
extern u8 D_b0101000[];
void func_80001450(s32 *arg0) {
    s32 sz;
    osStopThread(&D_800fefc0);
    D_800ffbf8 = *arg0;
    func_8001e844(D_800ffbf8);
    sz = (s32)(D_800fedf0 - EntryPoint) - 0x100000;
    if (sz > 0) {
        DmaReq req;
        u8 mq[0x18];
        s32 mq_buf[2];
        osCreateMesgQueue(mq, mq_buf, 1);
        req.len = (sz + 0xF) & ~0xF;
        req.src = D_b0101000;
        req.dst = D_80100400;
        func_80005dcc(&req, 1, mq);
        osRecvMesg(mq, 0, 1);
        func_80026140(req.dst, req.len);
    }
    pad_gate_msgq_init();
    if (D_801018a0->timer_cb != 0) {
        func_80007ab0(D_801018a0->timer_cb, D_801018a0->timer_ms);
    }
    D_800fee00 = 0;
    if (D_801018a0->f20 != 0) {
        hwSetHooks(&D_8002e590);
        if (func_80087100(D_801018a0->f1c, D_801018a0->f20, D_801018a0->f21, D_801018a0->f22, D_801018a0->f24, D_801018a0->f28) == 0) {
            D_800fee00 = 1;
        }
    }
    D_801018a0->entry(arg0);
}
