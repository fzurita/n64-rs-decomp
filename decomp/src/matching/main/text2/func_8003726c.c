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
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    u16 unk16;
    u8 pad18;
    s8 unk19;
    u8 lock;
    s8 unk1B;
} ObjNode;

typedef struct {
    ObjNode *obj;
    u16 next;
    u16 prev;
} PoolNode;

extern u16 func_800359c8(ObjNode *);
extern void func_80035a54(s32, ObjNode *);
extern void func_80035cac(u16, s32, s32);
extern void func_80035e1c(ObjNode *);
extern void func_80036144(u16);
extern PoolNode *D_80121780;
extern ObjNode **D_8012178c;
extern s32 D_80121798;

u16 func_8003726c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ObjNode *obj;

    if (D_80121798 < 0) {
        u16 id = D_80121780[1].prev;
        while (id != 0xFFFF) {
            if (D_80121780[id].obj != NULL && D_80121780[id].obj->lock == 0) {
                func_80036144(id);
                break;
            }
            id = D_80121780[id].prev;
        }
    }
    obj = D_8012178c[D_80121798];
    D_80121798--;
    obj->unk4 = 0;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk0 = arg0;
    obj->unk10 = 0;
    obj->unk14 = arg2;
    obj->unk1B = 0;
    obj->lock = 0;
    obj->unk19 = arg3;
    obj->unk16 = func_800359c8(obj);
    D_80121780[obj->unk16].obj = obj;
    func_80035a54(0, obj);
    func_80035e1c(obj);
    func_80035cac(obj->unk16, 8, arg1);
    if (((u32)obj << 1) & 1U) {
        do {
            obj->unk19 = arg3;
        } while (0);
    }
    return obj->unk16;
}
