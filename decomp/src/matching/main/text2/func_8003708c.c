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

s32 func_8003708c(u16 arg0, Iter *arg1) {
    while (arg0 != 0xFFFF) {
        ObjNode *obj = D_80121780[arg0].obj;
        if (obj != NULL && obj->unk8 != 0) {
            if (arg1 != NULL) {
                arg1->unk0 = arg0;
                arg1->unk2 = D_80121780[arg0].next;
                if (arg1->unk2 != 0xFFFF) {
                    arg1->unk4 = D_80121780[arg1->unk2].next;
                } else {
                    arg1->unk4 = 0xFFFF;
                }
            }
            return obj->unk8;
        }
        arg0 = D_80121780[arg0].next;
    }
    return 0;
}
