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
    f32 x, y, z;
} Vec3f;

typedef struct {
    f32 m[12];
} Mtx3x4;

typedef struct ShipObj {
    u16 flags;
    s16 type;
    u8 pad4[0xC];
    Vec3f pos;
    Vec3f vel;
    Mtx3x4 mtx;
    u8 pad58[0x1C];
    s32 unk74;
    u8 pad78[0x20];
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    u8 padA4[0x18];
    struct ShipObj *subA;
    struct ShipObj *subB;
    s32 unkC4;
    f32 unkC8;
    f32 unkCC;
    u8 padD0[0x3E0 - 0xD0];
} ShipObj;

typedef struct {
    u8 active;
    u8 pad1[3];
    ShipObj *obj;
    u8 pad8[0x144 - 8];
} Slot144;

typedef struct {
    u8 pad0[4];
    ShipObj *obj;
} SingleHolder;

extern void func_8005b4a0(void);
extern s32 D_80128e30;
extern SingleHolder *D_80129464;
extern ShipObj D_80129500[];
extern Slot144 D_801298e8[];

void func_8004a8c4(s32 arg0, ShipObj *arg1, ShipObj *arg2, s32 arg3, f32 arg4, f32 arg5) {
    if (arg1 != arg2) {
        ShipObj *dst = &D_80129500[arg0];
        dst->type = 4;
        dst->subA = arg1;
        dst->subB = arg2;
        dst->unkC4 = 0;
        dst->unkC8 = arg4;
        dst->unkCC = arg5;
        dst->flags |= 1;
        dst->unk74 = arg3;
        if (D_80128e30 == 1) {
            D_80129464->obj = dst;
            D_801298e8[arg0].obj = dst;
        } else {
            D_801298e8[arg0].obj = dst;
        }
        dst->mtx = arg1->mtx;
        dst->pos = arg1->pos;
        dst->vel = arg1->vel;
        arg1->flags |= 1;
        arg2->flags |= 1;
        arg2->mtx = arg1->mtx;
        arg2->pos.x = arg2->mtx.m[9];
        arg2->pos.y = arg2->mtx.m[10];
        arg2->pos.z = arg2->mtx.m[11];
        arg2->unk98 = arg2->unkA0;
        arg2->unk9C = arg2->unkA0;
        D_801298e8[arg0].obj = dst;
        func_8005b4a0();
    }
}
