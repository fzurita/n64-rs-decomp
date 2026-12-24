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
    s32 msg;
} Node7578;

extern s32 osRecvMesg(void *, void *, s32);
extern s32 osJamMesg(void *, void *, s32);
extern Node7578 *D_801044c0;

s32 func_80007578(s32 arg0) {
    Node7578 *p = D_801044c0;
    while (p != NULL && p->id != arg0) {
        p = p->next;
    }
    if (osRecvMesg(&p->mq, &p->msg, 0) == 0) {
        osJamMesg(&p->mq, &p->msg, 0);
        return 1;
    }
    return 0;
}
