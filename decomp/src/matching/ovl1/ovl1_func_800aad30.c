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

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct ListHead10 {
    u8 pad00[0x10];
    ListNode *head;
} ListHead10;

void ovl1_func_800aad30(ListHead10 *list, ListNode *node) {
    ListNode *cur;
    if (list->head == NULL) {
        list->head = node;
        return;
    }
    cur = list->head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
    node->prev = cur;
}
