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

typedef struct DLNode {
    struct DLNode *next;
    struct DLNode *prev;
    u16 age;
    u16 bucket;
    s32 fC;
    s32 f10;
    s32 block;
} DLNode;
extern u16 D_8011aaf0;
extern DLNode *D_8011aaf8;
extern DLNode **D_8011ab00;
s32 func_8001c560(void) {
    u32 i;
    DLNode *best = NULL;
    for (i = 0; i < D_8011aaf0; i++) {
        DLNode *cur = D_8011ab00[i];
        while (cur != NULL) {
            if (cur->age != 0 && (best == NULL || cur->age >= best->age)) {
                best = cur;
            }
            cur = cur->next;
        }
    }
    if (best != NULL) {
        if (best->prev != NULL) {
            best->prev->next = best->next;
        } else {
            D_8011ab00[best->bucket] = best->next;
        }
        if (best->next != NULL) {
            best->next->prev = best->prev;
        }
        best->prev = NULL;
        best->next = D_8011aaf8;
        if (D_8011aaf8 != NULL) {
            D_8011aaf8->prev = best;
        }
        D_8011aaf8 = best;
        return best->block;
    }
    return 0;
}
