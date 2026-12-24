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

typedef struct CacheNode {
    struct CacheNode *next;
    struct CacheNode *prev;
    u16 age;
    u16 padA;
    u8 padC[8];
    s32 f14;
} CacheNode;

extern void func_80012b40(s32);
extern u16 D_8011aaf0;
extern CacheNode *D_8011aaf8;
extern CacheNode **D_8011ab00;

void func_8001d964(void) {
    u32 i;
    for (i = 0; i < D_8011aaf0; i++) {
        CacheNode *node = D_8011ab00[i];
        while (node != NULL) {
            CacheNode *next = node->next;
            if (node->age < 0x708U) {
                node->age++;
            } else {
                CacheNode *head;
                func_80012b40(node->f14);
                if (node->prev != NULL) {
                    node->prev->next = node->next;
                } else {
                    D_8011ab00[i] = node->next;
                }
                if (node->next != NULL) {
                    node->next->prev = node->prev;
                }
                head = D_8011aaf8;
                node->next = head;
                if (head != NULL) {
                    head->prev = node;
                }
                node->prev = NULL;
                D_8011aaf8 = node;
            }
            node = next;
        }
    }
}
