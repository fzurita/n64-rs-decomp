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
    u8 pad5[0x13];
    struct TaskRec *next;
    u8 pad1c[4];
    u8 thread[4];
} TaskRec;
extern s32 osSetThreadPri();
extern TaskRec *D_801044c0;
s32 func_8000798c(s32 arg0, u8 arg1) {
    TaskRec *cur = D_801044c0;
    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    cur->prio = arg1;
    osSetThreadPri(cur->thread, arg1);
    return 1;
}
