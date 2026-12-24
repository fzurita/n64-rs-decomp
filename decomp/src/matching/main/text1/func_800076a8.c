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

typedef struct Node7578 {
    s32 id;
    u8 pad4[0x14];
    struct Node7578 *next;
    u8 pad1C[0x1B4];
    u8 mq[0x18];
} Node7578;

typedef struct {
    u16 f0;
    u16 f2;
    u8 f4;
    u8 pad5[3];
    void *f8;
} Msg76A8;

extern s32 osSendMesg(void *, void *, s32);
extern Node7578 *D_801044c0;
extern u16 D_801044c8;

s32 func_800076a8(s32 arg0, s32 arg1, Msg76A8 *arg2, s32 arg3) {
    Node7578 *dst;
    Node7578 *src;

    dst = D_801044c0;
    while (dst != NULL && dst->id != arg1) {
        dst = dst->next;
    }
    src = D_801044c0;
    while (src != NULL && src->id != arg0) {
        src = src->next;
    }
    arg2->f4 = 0;
    arg2->f8 = &src->mq;
    arg2->f2 = D_801044c8++;

    while (osSendMesg(&dst->mq, arg2, 0) == -1) {
        if (!(arg3 & 1)) return 0;
    }
    return 1;
}
