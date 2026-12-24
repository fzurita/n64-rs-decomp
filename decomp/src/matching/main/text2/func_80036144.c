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

typedef struct ObjNode {
    void (*cb)(struct ObjNode *, s32, s32);
    s32 unk4;
    s32 unk8;
    u8 padC[8];
    u16 flags;
    u8 pad16[4];
    u8 lock;
    u8 count;
    u16 items[1];
} ObjNode;

typedef struct {
    ObjNode *obj;
    u16 next;
    u16 prev;
} PoolNode;

extern void func_80035fe0(ObjNode *);
extern PoolNode *D_80121780;
extern u16 D_80121784;
extern ObjNode **D_8012178c;
extern s32 D_80121798;

void func_80036144(u16 arg0) {
    ObjNode *obj = D_80121780[arg0].obj;

    if (obj != NULL) {
        s32 i;
        if (obj->lock != 0) {
            obj->flags |= 8;
            return;
        }
        obj->unk8 = 0;
        obj->lock++;
        if (obj->cb != NULL) {
            obj->cb(obj, 2, 0);
        }
        obj->lock--;
        func_80035fe0(obj);
        for (i = obj->count - 1; i >= 0; i--) {
            if (D_80121780[obj->items[i]].next != 0xFFFF) {
                D_80121780[D_80121780[obj->items[i]].next].prev = D_80121780[obj->items[i]].prev;
            }
            if (D_80121780[obj->items[i]].prev != 0xFFFF) {
                D_80121780[D_80121780[obj->items[i]].prev].next = D_80121780[obj->items[i]].next;
            }
            D_80121780[obj->items[i]].next = D_80121784;
            if (D_80121784 != 0xFFFF) {
                D_80121780[D_80121784].prev = obj->items[i];
            }
            D_80121780[obj->items[i]].prev = 0xFFFF;
            D_80121784 = obj->items[i];
        }
        D_80121798++;
        D_8012178c[D_80121798] = obj;
    }
}
