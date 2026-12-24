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
    u8 prio;
    u8 state;
    u8 pad6[0x12];
    struct TaskRec *next;
    u8 pad1c[4];
    u8 thread[0x1B0];
    u8 mq[0x18];
    s32 msg;
} TaskRec;
extern TaskRec *D_801044c0;

extern void func_8000227c(void *);
extern s32 osDestroyThread();
s32 func_800077ec(s32 arg0) {
    TaskRec *cur = D_801044c0;
    TaskRec *prev = cur;
    while (cur != NULL && cur->id != arg0) {
        prev = cur;
        cur = cur->next;
    }
    cur->state = 0;
    osDestroyThread(cur->thread);
    if (cur == D_801044c0) {
        D_801044c0 = cur->next;
    } else {
        prev->next = cur->next;
    }
    func_8000227c(cur);
    return 1;
}
