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
    u8 pad0[8];
    s32 unk8;
} ObjNode;

typedef struct {
    ObjNode *obj;
    u16 next;
    u16 prev;
} PoolNode;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Iter;

extern PoolNode *D_80121780;

s32 func_800363ac(Iter *arg0) {
    u16 id = arg0->unk2;

    if (id != D_80121780[arg0->unk0].next) {
        if (id == 0xFFFF || arg0->unk4 != D_80121780[id].next || (arg0->unk4 != 0xFFFF && id != D_80121780[arg0->unk4].prev)) {
            return 0;
        }
    }
    while (id != 0xFFFF) {
        ObjNode *obj = D_80121780[id].obj;
        if (obj != NULL && obj->unk8 != 0) {
            arg0->unk0 = id;
            arg0->unk2 = D_80121780[id].next;
            if (arg0->unk2 != 0xFFFF) {
                arg0->unk4 = D_80121780[arg0->unk2].next;
            } else {
                arg0->unk4 = 0xFFFF;
            }
            return obj->unk8;
        }
        id = D_80121780[id].next;
    }
    return 0;
}
