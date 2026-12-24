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

typedef struct HeapBlock {
    struct HeapBlock *next;
    struct HeapBlock *prev;
    s32 size;
    s32 *owner;
} HeapBlock;

extern s32 D_80102e5c;
void func_80005bf4(void *arg0) {
    HeapBlock *blk;
    HeapBlock *next;
    HeapBlock *prev;

    blk = (HeapBlock *)((u8 *)arg0 - 0x10);
    if (arg0 != NULL) {
        D_80102e5c += blk->size;
        *blk->owner = 0;
        blk->owner = NULL;
        next = ((HeapBlock **)arg0)[-4];
        if (next->owner == NULL) {
            blk->size += next->size;
            next = ((HeapBlock **)arg0)[-4];
            if (next->next != NULL) {
                ((HeapBlock **)arg0)[-4] = next->next;
            } else {
                next->prev = blk;
            }
        }
        prev = blk->prev;
        if (prev != NULL && prev->owner == NULL) {
            prev->size += blk->size;
            blk->prev->next = blk->next;
        }
    }
}
