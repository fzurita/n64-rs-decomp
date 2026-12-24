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
    void *obj;
    u16 next;
    u16 prev;
} PoolNode;

typedef struct {
    u8 pad0[0x1B];
    u8 count;
    u16 items[1];
} Holder;

extern PoolNode *D_80121780;
extern u16 D_80121784;

void func_80035ba0(u16 arg0, Holder *arg1) {
    s32 i;

    for (i = arg1->count - 1; i >= 0; i--) {
        if (arg1->items[i] == arg0) {
            arg1->count--;
            for (; i < arg1->count; i++) {
                arg1->items[i] = arg1->items[i + 1];
            }
            if (D_80121780[arg0].next != 0xFFFF) {
                D_80121780[D_80121780[arg0].next].prev = D_80121780[arg0].prev;
            }
            if (D_80121780[arg0].prev != 0xFFFF) {
                D_80121780[D_80121780[arg0].prev].next = D_80121780[arg0].next;
            }
            D_80121780[arg0].next = D_80121784;
            if (D_80121784 != 0xFFFF) {
                D_80121780[D_80121784].prev = arg0;
            }
            D_80121784 = arg0;
            D_80121780[arg0].prev = 0xFFFF;
            break;
        }
    }
}
