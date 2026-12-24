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
    u8 pad0[0xC];
    s32 id;
    u8 pad10[0x18];
    u8 unk28[4];
} SubObj;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C[0x13C - 0x2C];
} Inner13C;

typedef struct {
    u8 active;
    u8 pad1[3];
    SubObj *obj;
    Inner13C inner;
} Slot144;

typedef struct {
    u8 pad0[4];
    SubObj *obj;
} SingleHolder;

extern void func_8001700c(void *, void *);
extern void func_80046d90(void);
extern s32 D_80128e30;
extern SingleHolder *D_80129464;
extern Slot144 D_801298e8[];

void func_8004abf0(void) {
    s32 i;

    func_80046d90();
    for (i = 0; i < 1; i++) {
        Slot144 *p = &D_801298e8[i];
        if (p->active != 0) {
            SubObj *obj = p->obj;
            Inner13C *inn = &p->inner;
            if (D_80128e30 == 1) {
                D_80129464->obj = obj;
            } else {
                D_801298e8[obj->id].obj = obj;
            }
            func_8001700c(inn->unk2C, obj->unk28);
        }
    }
}
