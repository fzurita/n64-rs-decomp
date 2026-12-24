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
    s32 unk0;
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

s32 func_800359c8(Holder *arg0) {
    u16 id = D_80121784;

    if (id == 0xFFFF) {
        return 0xFFFF;
    }
    D_80121784 = D_80121780[id].next;
    if (D_80121784 != 0xFFFF) {
        D_80121780[D_80121784].prev = 0xFFFF;
    }
    D_80121780[id].prev = 0xFFFF;
    D_80121780[id].next = 0xFFFF;
    D_80121780[id].unk0 = 0;
    if (arg0 != NULL) {
        arg0->items[arg0->count++] = id;
    }
    return id;
}
