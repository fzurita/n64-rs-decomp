/* @rodata_f32 0x3d088889=D_80031ac8 */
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
    f32 m[12];
} Mtx3x4;

typedef struct ShipObj {
    u16 flags;
    u16 type;
    u8 pad4[8];
    s32 slotId;
    f32 x, y, z;
    u8 pad1C[0xC];
    Mtx3x4 mtx;
    u8 pad58[0x40];
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    u8 padA4[0x18];
    struct ShipObj *subA;
    struct ShipObj *subB;
    u8 padC4[0x30];
    u16 unkF4;
    u16 padF6;
} ShipObj;

typedef struct {
    u8 active;
    u8 pad1[3];
    ShipObj *obj;
    u8 pad8[0x144 - 8];
} Slot144;

extern void func_80036498(u16);
extern void func_800446b4(ShipObj *, f32);
extern void func_800455c8(Slot144 *, ShipObj *, f32);
extern void func_8005b4a0(void);
extern ShipObj D_80129500[1][4];
extern Slot144 D_801298e8[];

void func_80046450(s32 arg0, s32 arg1, u8 arg2) {
    ShipObj *oldObj = D_801298e8[arg0].obj;
    ShipObj *newObj = &D_80129500[arg0][arg1];

    if (oldObj != newObj) {
        oldObj->flags &= ~1;
        if (oldObj->type == 4) {
            ShipObj *sub = oldObj->subA;
            if (sub->unkF4 != 0xFFFF) {
                func_80036498(sub->unkF4);
                sub->unkF4 = 0xFFFF;
            }
            oldObj->subA->flags &= ~1;
            sub = oldObj->subB;
            if (sub->unkF4 != 0xFFFF) {
                func_80036498(sub->unkF4);
                sub->unkF4 = 0xFFFF;
            }
            oldObj->subB->flags &= ~1;
        }
        if (oldObj->unkF4 != 0xFFFF) {
            func_80036498(oldObj->unkF4);
            oldObj->unkF4 = 0xFFFF;
        }
        D_801298e8[arg0].obj = newObj;
        newObj->flags |= 1;
        if (!(newObj->flags & 0x20) && arg2 != 0) {
            newObj->mtx = oldObj->mtx;
            newObj->x = newObj->mtx.m[9];
            newObj->y = newObj->mtx.m[10];
            newObj->z = newObj->mtx.m[11];
            newObj->unk98 = newObj->unkA0;
            newObj->unk9C = newObj->unkA0;
        }
        func_800446b4(newObj, 1.0f / 30.0f);
        func_800455c8(&D_801298e8[newObj->slotId], newObj, 1.0f / 30.0f);
        func_8005b4a0();
    }
}
