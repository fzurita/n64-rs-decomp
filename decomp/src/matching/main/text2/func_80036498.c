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

typedef struct { void *obj; u16 next; u16 prev; } Node_80036498;
extern void func_80035ba0(u16, void *);
extern Node_80036498 *D_80121780;
extern u16 D_80121784;
void func_80036498(u16 node) {
    while (node != 0xFFFF) {
        void *obj = D_80121780[node].obj;
        u16 next = D_80121780[node].next;
        if (obj != NULL) {
            func_80035ba0(node, obj);
        } else {
            if (D_80121780[node].next != 0xFFFF) {
                D_80121780[D_80121780[node].next].prev = D_80121780[node].prev;
            }
            if (D_80121780[node].prev != 0xFFFF) {
                D_80121780[D_80121780[node].prev].next = D_80121780[node].next;
            }
            D_80121780[node].next = D_80121784;
            if (D_80121784 != 0xFFFF) {
                D_80121780[D_80121784].prev = node;
            }
            D_80121784 = node;
            D_80121780[node].prev = 0xFFFF;
        }
        node = next;
    }
}
