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
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u16 id;
    u8 pad2[0x1A];
    void *ptrs[2];
} CompData;

typedef struct {
    u8 pad0[4];
    CompData *data;
    u8 pad8[0xE];
    u16 selfId;
} ObjArg;

typedef struct {
    u8 pad0[4];
    void *unk4;
    s32 unk8;
    void *unkC;
} EntityObj;

typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} PhysObj;

typedef struct {
    u8 pad0[0x4C];
    Vec3f pos;
} GlobalShip;

extern void func_8000227c(void *);
extern void func_80035a54(u16, ObjArg *);
extern void func_80036144(u16);
extern EntityObj *func_8003750c(u16);
extern PhysObj *func_8003752c(u16);
extern void func_8004b408(EntityObj *, CompData *, u16);
extern void func_8004b780(CompData *, Vec3f *, f32);
extern s32 D_80092ca0;
extern GlobalShip *D_801298ec;
extern u16 D_8012a164[1];

s32 func_8004ba80(ObjArg *arg0, u16 arg1, u16 *arg2) {
    CompData *data = arg0->data;
    EntityObj *ent;

    switch (arg1) {
        case 1:
            data->id = *arg2;
            ent = (EntityObj *)func_8003750c(data->id)->unkC;
            if (ent == NULL) {
                func_80036144(arg0->selfId);
                return 1;
            }
            func_8004b408(ent, data, data->id);
            ent->unk4 = &D_80092ca0;
            func_80035a54(D_8012a164[0], arg0);
            break;
        case 2: {
            s32 i;
            for (i = 0; i < 2; i++) {
                func_8000227c(data->ptrs[i]);
            }
            break;
        }
        case 4:
            ent = (EntityObj *)func_8003750c(data->id)->unkC;
            if (ent != NULL) {
                PhysObj *phys = func_8003752c(data->id);
                Vec3f pos;
                f32 speed = sqrtf(phys->vel.x * phys->vel.x + phys->vel.y * phys->vel.y + phys->vel.z * phys->vel.z);
                pos.x = D_801298ec->pos.x;
                pos.y = D_801298ec->pos.y;
                pos.z = D_801298ec->pos.z;
                func_8004b780(data, &pos, speed);
            }
            break;
    }
    return 1;
}
