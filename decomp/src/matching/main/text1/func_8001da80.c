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
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    s32 f10;
} DLNode;
extern s32 D_80107fb8[];
extern s32 *D_80107fec;
extern u8 D_8010c491;
extern u8 D_8010c500;
extern DLNode **D_8011ab00;
DLNode *func_8001da80(u16 arg0, s32 arg1) {
    if (D_80107fec == &D_80107fb8[D_8010c491]) {
        DLNode *cur = D_8011ab00[arg0];
        while (cur != NULL) {
            if (cur->f10 == (arg1 & 7)) {
                if ((((cur->fC & 0x7F) == 2) && (D_8010c500 & 0x80)) ||
                    ((cur->fC == cur->fE) && !(D_8010c500 & 0x80))) {
                    cur->age = 0;
                    return cur;
                }
            }
            cur = cur->next;
        }
    }
    return NULL;
}
