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

typedef struct Node {
    struct Node *next;
} Node;
typedef struct ViewSlot {
    u8 pad[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} ViewSlot;
extern s32 func_80010588(Node *, s32);
extern s32 D_801097f0;
extern u16 D_8010c052;
extern ViewSlot D_8010c060[];
void func_8001121c(Node *arg0, s32 arg1, u8 arg2) {
    if (arg0 != NULL) {
        if (arg2) {
            D_8010c060[D_801097f0].f4 = D_8010c052;
        } else {
            D_8010c060[D_801097f0].f8 = D_8010c052;
        }
        while (arg0 != NULL) {
            func_80010588(arg0, arg1);
            arg0 = arg0->next;
        }
        if (arg2) {
            D_8010c060[D_801097f0].f6 = D_8010c052;
        } else {
            D_8010c060[D_801097f0].fA = D_8010c052;
        }
    } else {
        if (arg2) {
            D_8010c060[D_801097f0].f4 = 0;
            D_8010c060[D_801097f0].f6 = 0;
        } else {
            D_8010c060[D_801097f0].f8 = 0;
            D_8010c060[D_801097f0].fA = 0;
        }
    }
}
