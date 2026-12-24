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

typedef struct Node10 {
    u8 f0;
    s8 f1[7];
    struct Node10 *prev;
    struct Node10 *next;
} Node10;

typedef struct Arg_dde48 {
    Node10 *node;
    u8 count;
    u8 off;
} Arg_dde48;

extern void func_8000227c(void *);
extern Node10 *ovl0_D_800fdcc0;
extern Node10 *ovl0_D_800fdcc4;
void ovl0_func_800dde48(Arg_dde48 *arg0) {
    Node10 *node = arg0->node;
    s32 count = arg0->count;
    s32 cur = node->f0;
    s32 i;
    u8 was_empty;
    if (cur + count == 4) {
        Node10 **head = (cur == 0) ? &ovl0_D_800fdcc4 : &ovl0_D_800fdcc0;
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == *head) {
            *head = node->next;
        }
        func_8000227c(node);
        return;
    }
    was_empty = (cur == 0);
    for (i = 0; i < arg0->count; i++) {
        node->f1[arg0->off + i] = 1;
    }
    node->f0 += arg0->count;
    if (was_empty == 1) {
        if (node->prev != NULL) {
            node->prev->next = node->next;
        }
        if (node->next != NULL) {
            node->next->prev = node->prev;
        }
        if (node == ovl0_D_800fdcc4) {
            ovl0_D_800fdcc4 = node->next;
        }
        node->prev = NULL;
        if (ovl0_D_800fdcc0 != NULL) {
            node->next = ovl0_D_800fdcc0;
            ovl0_D_800fdcc0->prev = node;
            ovl0_D_800fdcc0 = node;
            return;
        }
        ovl0_D_800fdcc0 = node;
        node->next = NULL;
    }
}
