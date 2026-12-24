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

typedef struct {
    u16 cur;
    u16 next;
    u16 next2;
} Iter_800362c4;

typedef struct {
    void *obj;
    u16 next;
    u16 prev;
} Node_800362c4;

extern Node_800362c4 *D_80121780;

u16 func_800362c4(Iter_800362c4 *it) {
    u16 node = it->next;

    if (node != D_80121780[it->cur].next) {
        if (node == 0xFFFF || it->next2 != D_80121780[node].next ||
            (it->next2 != 0xFFFF && node != D_80121780[it->next2].prev)) {
            return 0xFFFF;
        }
    }
    while (node != 0xFFFF) {
        if (D_80121780[node].obj != NULL) {
            it->cur = node;
            it->next = D_80121780[node].next;
            if (it->next != 0xFFFF) {
                it->next2 = D_80121780[it->next].next;
            } else {
                it->next2 = 0xFFFF;
            }
            return *(u16 *)((u8 *)D_80121780[node].obj + 0x16);
        }
        node = D_80121780[node].next;
    }
    return 0xFFFF;
}
