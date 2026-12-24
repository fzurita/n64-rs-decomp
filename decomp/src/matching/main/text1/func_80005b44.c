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

typedef struct MemNode {
    struct MemNode *next;
    struct MemNode *prev;
    u32 size;
    s32 flags;
} MemNode;

extern MemNode *D_80102e50;
extern u32 D_80102e5c;

void *func_80005b44(s32 arg0, s32 arg1) {
    MemNode *cur;
    u32 need;
    void *ret;

    if (D_80102e50 != NULL) {
        cur = D_80102e50;
        need = ((arg0 + 0xF) & ~0xF) + 0x10;
        while (cur->next != NULL) {
            if (cur->size >= need && cur->flags == 0) {
                MemNode *split = (MemNode *)((u8 *)cur + need);
                ret = cur + 1;
                split->size = cur->size - need;
                split->prev = cur;
                split->next = cur->next;
                split->flags = 0;
                D_80102e5c -= need;
                cur->next->prev = cur;
                cur->size = need;
                cur->flags = arg1;
                cur->next = split;
                goto done;
            }
            cur = cur->next;
        }
        ret = NULL;
done:
        return ret;
    }
    return NULL;
}
