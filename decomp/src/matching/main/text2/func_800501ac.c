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
    u32 unk4;
    u32 unk8;
    struct Node *child;
    u32 unk10;
    u8 pad14[8];
    u8 mtx[0x30];
    u32 flags;
    f32 px, py, pz;
    f32 rx, ry, rz;
    u8 unk68[0x10];
    f32 tx, ty, tz;
} Node;

extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80018768(void *, void *);
extern void func_80050054(u32, s32, s32, s32, s32);

void func_800501ac(Node *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    while (arg0 != NULL) {
        if (arg0->next != NULL) {
            arg0->next = (Node *)((u8 *)arg0->next + arg1);
        }
        if (arg0->unk4 != 0) {
            arg0->unk4 += arg1;
        }
        if (arg0->unk8 != 0) {
            arg0->unk8 += arg1;
        }
        if (arg0->child != NULL) {
            arg0->child = (Node *)((u8 *)arg0->child + arg1);
        }
        if (arg0->unk10 != 0) {
            arg0->unk10 += arg1;
            func_80050054(arg0->unk10, arg1, arg2, arg3, arg4);
        }
        if (arg0->child != NULL) {
            func_800501ac(arg0->child, arg1, arg2, arg3, arg4);
        }
        func_80017e0c(arg0->mtx);
        if (arg0->flags & 1) {
            func_80017e4c(arg0->mtx, -arg0->px, -arg0->py, -arg0->pz);
        }
        if (arg0->flags & 2) {
            func_80017e80(arg0->mtx, arg0->rx, arg0->ry, arg0->rz);
        }
        if (arg0->flags & 4) {
            func_80018768(arg0->mtx, arg0->unk68);
        }
        if ((arg0->flags & 9) == 9) {
            func_80017e4c(arg0->mtx, arg0->tx + arg0->px, arg0->ty + arg0->py, arg0->tz + arg0->pz);
        } else if ((arg0->flags & 9) == 8) {
            func_80017e4c(arg0->mtx, arg0->tx, arg0->ty, arg0->tz);
        } else if (arg0->flags & 1) {
            func_80017e4c(arg0->mtx, arg0->px, arg0->py, arg0->pz);
        }
        arg0 = arg0->next;
    }
}
