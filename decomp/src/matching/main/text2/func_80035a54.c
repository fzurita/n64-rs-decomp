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
    u8 pad0[0x19];
    u8 prio;
    u8 lock;
    u8 count;
    u16 items[16];
} ObjNode;

typedef struct {
    ObjNode *obj;
    u16 next;
    u16 prev;
} PoolNode;

extern PoolNode *D_80121780;
extern u16 D_80121784;

u16 func_80035a54(u16 arg0, ObjNode *arg1) {
    u8 prio;
    u16 id;
    u16 cur;

    if (arg1 != NULL && arg1->count >= 16) {
        return 0xFFFF;
    }
    if (arg1 != NULL) {
        prio = arg1->prio;
    } else {
        prio = 0;
    }
    id = D_80121784;
    if (id == 0xFFFF) {
        return 0xFFFF;
    }
    D_80121784 = D_80121780[id].next;
    if (D_80121784 != 0xFFFF) {
        do { D_80121780[D_80121784].prev = 0xFFFF; } while (0);
    }
    if (((u32)arg0 << 1) & 1U) { do { D_80121784 = 0; } while (0); }
    cur = arg0;
    while (cur != 0xFFFF) {
        ObjNode *o = D_80121780[cur].obj;
        if (o != NULL && prio >= o->prio) {
            break;
        }
        if (o != NULL) {
            arg0 = cur;
        }
        cur = D_80121780[cur].next;
    }
    D_80121780[id].next = D_80121780[arg0].next;
    if (D_80121780[id].next != 0xFFFF) {
        D_80121780[D_80121780[id].next].prev = id;
    }
    D_80121780[id].prev = arg0;
    D_80121780[arg0].next = id;
    D_80121780[id].obj = arg1;
    if (arg1 != NULL) {
        arg1->items[arg1->count++] = id;
    }
    return id;
}
