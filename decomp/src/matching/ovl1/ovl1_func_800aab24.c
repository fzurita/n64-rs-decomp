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

typedef struct ItemNode {
    struct ItemNode *next;
    u8 pad04[0x58];
    void *data;
} ItemNode;

typedef struct {
    u8 pad0[0x10];
    ItemNode *head;
} ItemList;

extern void func_8000227c(void *);
extern void *ovl1_D_800bfbc0;

void ovl1_func_800aab24(ItemList *list) {
    ItemNode *cur = list->head;

    while (cur != NULL) {
        ItemNode *tmp = cur;
        cur = cur->next;
        if (tmp->data != NULL) {
            func_8000227c(tmp->data);
        }
        func_8000227c(tmp);
    }
    func_8000227c(ovl1_D_800bfbc0);
}
