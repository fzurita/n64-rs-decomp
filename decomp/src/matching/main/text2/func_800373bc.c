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
    u32 fC;
    u32 f10;
    u16 flags;
    u16 id;
    u8 f18;
    s8 prio;
    u8 lock;
    u8 f1B;
} GameObj_800373bc;
typedef struct { GameObj_800373bc *obj; u16 next; u16 prev; } Node_800373bc;
extern u16 func_800359c8(GameObj_800373bc *);
extern void func_80035a54(u16, GameObj_800373bc *);
extern s32 func_80035cac(u16, s16, void *);
extern void func_80035e1c(GameObj_800373bc *);
extern void func_80036144(u16);
extern Node_800373bc *D_80121780;
extern GameObj_800373bc **D_8012178c;
extern s32 D_80121798;
u16 func_800373bc(void *handler, void *params, s32 flags, s8 prio) {
    GameObj_800373bc *obj;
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
    obj->fC = 0;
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
