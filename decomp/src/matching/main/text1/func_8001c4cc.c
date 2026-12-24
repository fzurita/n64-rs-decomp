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
extern DLNode *D_8011aaf4;
extern DLNode *D_8011aaf8;
extern DLNode **D_8011ab00;
void func_8001c4cc(void) {
    u32 i;
    for (i = 0; i < D_8011aaf0; i++) {
        D_8011ab00[i] = NULL;
    }
    D_8011aaf8 = D_8011aaf4;
    D_8011aaf4[0].prev = NULL;
    for (i = 1; i < 0x200; i++) {
        D_8011aaf4[i - 1].next = &D_8011aaf4[i];
        D_8011aaf4[i].prev = &D_8011aaf4[i - 1];
    }
    D_8011aaf4[i - 1].next = NULL;
}
