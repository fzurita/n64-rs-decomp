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
    s32 (*handler)(void *, u16, void *);
    u8 pad4[0x10];
    u16 flags;
    u16 id;
    u8 pad18[2];
    u8 lock;
    u8 pad1B;
} GameObj_80035cac;
typedef struct { GameObj_80035cac *obj; u16 next; u16 prev; } Node_80035cac;
extern void func_80036144(u16);
extern Node_80035cac *D_80121780;
s32 func_80035cac(u16 list, u32 msg, void *data) {
    u16 node = list;
    while (node != 0xFFFF) {
        u16 next;
        if (D_80121780[node].obj != NULL) {
            GameObj_80035cac *obj = D_80121780[node].obj;
            obj->lock++;
            if ((obj->flags & 8) == 0) {
                u16 prev = D_80121780[node].prev;
                next = D_80121780[node].next;
                if (obj->handler(obj, msg, data) == 0) {
                    next = 0xFFFF;
                } else if (D_80121780[node].prev == prev) {
                    next = D_80121780[node].next;
                } else if (next != 0xFFFF && D_80121780[next].prev != prev) {
                    next = 0xFFFF;
                }
            } else {
                next = D_80121780[node].next;
            }
            obj->lock--;
            if (obj->lock == 0 && (obj->flags & 8) != 0) {
                func_80036144(node);
            }
        } else {
            next = D_80121780[node].next;
        }
        node = next;
    }
    return 1;
}
