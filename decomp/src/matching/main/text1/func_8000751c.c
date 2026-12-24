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
    u8 pad4[8];
    s32 *sentinel;
    u8 pad10[8];
    struct TaskRec *next;
} TaskRec;
extern TaskRec *D_801044c0;
s32 func_8000751c(s32 arg0) {
    TaskRec *cur = D_801044c0;
    s32 *sent;
    s32 magic;

    while (cur != NULL && cur->id != arg0) {
        cur = cur->next;
    }
    sent = cur->sentinel;
    magic = sent[0];
    if (magic != (s32)0xCDCDCDCD || sent[1] != magic) {
        return 0;
    }
    return 1;
}
