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

typedef struct TaskRec {
    s32 id;
    u8 pad4[0x14];
    struct TaskRec *next;
    u8 pad1c[0x1B4];
    u8 mq[0x18];
} TaskRec;
extern s32 osSendMesg();
extern TaskRec *D_801044c0;
s32 func_800077a0(s32 arg0, s32 arg1) {
    TaskRec *cur = D_801044c0;
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    osSendMesg(cur->mq, arg1, 1);
    return 1;
}
