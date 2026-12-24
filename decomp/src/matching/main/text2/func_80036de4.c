/* @rodata_f32 0x3d088889=D_8003150c */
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
    void *handler;
    u32 f4;
    u32 f8;
    void *inst;
    u32 f10;
    u16 flags;
    u16 id;
    u8 f18;
    s8 prio;
    u8 lock;
    u8 f1B;
} GameObj_80036de4;
typedef struct { GameObj_80036de4 *obj; u16 next; u16 prev; } Node_80036de4;
typedef struct {
    u16 mode;
    u16 parentId;
    void *frame;
    void *offset;
    void *inst;
    s32 index;
    u16 flags;
} AttachParams_80036de4;
extern u16 func_800359c8(GameObj_80036de4 *);
extern void func_80035a54(u16, GameObj_80036de4 *);
extern s32 func_80035cac(u16, s16, void *);
extern void func_80035e1c(GameObj_80036de4 *);
extern void func_80036144(u16);
extern void func_800365a0(void);
extern void func_8004fde0(void *, char *, s32, s32 *, void *, void *, s32);
extern Node_80036de4 *D_80121780;
extern GameObj_80036de4 **D_8012178c;
extern s32 D_80121798;
static inline u16 obj_create(void *handler, void *params, s32 flags, s8 prio) {
    GameObj_80036de4 *obj;
    if (D_80121798 < 0) {
        u16 n = D_80121780[1].prev;
        while (n != 0xFFFF) {
            if (D_80121780[n].obj != NULL && D_80121780[n].obj->lock == 0) {
                func_80036144(n);
                break;
            }
            n = D_80121780[n].prev;
        }
    }
    obj = D_8012178c[D_80121798--];
    obj->f4 = 0;
    obj->f8 = 0;
    obj->inst = NULL;
    obj->handler = handler;
    obj->f10 = 0;
    obj->flags = flags;
    obj->f1B = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = func_800359c8(obj);
    D_80121780[obj->id].obj = obj;
    func_80035a54(0, obj);
    func_80035e1c(obj);
    func_80035cac(obj->id, 1, params);
    return obj->id;
}
u16 func_80036de4(u16 parentId, char *name, void *offset) {
    GameObj_80036de4 *parent = D_80121780[parentId].obj;
    AttachParams_80036de4 p;
    u8 frame[0x30];
    s32 index;
    u16 id;
    func_8004fde0(parent->inst, name, 0, &index, frame, NULL, 0);
    p.mode = 1;
    p.parentId = parentId;
    p.inst = parent->inst;
    p.frame = frame;
    p.index = index;
    if (offset != NULL) {
        p.flags = 1;
        p.offset = offset;
    } else {
        p.flags = 0;
    }
    id = obj_create(&func_800365a0, &p, 1, parent->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        func_80035cac(id, 3, &dt);
    }
    return id;
}
