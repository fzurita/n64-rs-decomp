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
    u8 pad0[0x10];
    f32 unk10;
    u8 pad14[4];
    f32 unk18;
    u8 pad1C[0xC];
    f32 unk28;
    u8 pad2C[4];
    f32 unk30;
} Box_800de6e8;

typedef struct {
    u8 pad0[0x34];
    Box_800de6e8 **boxes;
} Level_800de6e8;

typedef struct {
    u16 pad0;
    u16 idx;
} Ref_800de6e8;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[0x68];
    s32 flagIdx;
    s32 flagVal;
    s32 cntIdx;
    s32 cntVal;
    u8 pad94[0x10];
    s32 hasBox;
    s32 boxOff;
} Def_800de6e8;

typedef struct {
    s32 unk0;
    Def_800de6e8 *def;
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x24];
    f32 bx0;
    f32 bz0;
    f32 bx1;
    f32 bz1;
    s32 unk48;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F;
} Gen_800de6e8;

typedef struct {
    u8 pad0[4];
    Gen_800de6e8 *gen;
    void *posPtr;
    u8 padC[0xA];
    u16 id;
} Obj_800de6e8;

extern s32 func_80035a54(u16, void *);
extern s32 func_80036144(u16);
extern u8 ovl0_func_800de1b0(void *, f32);
extern Level_800de6e8 *D_801281a8;
extern s32 D_80128c30[];
extern u8 D_80129470[];
extern u16 D_8012a16c;

s32 ovl0_func_800de6e8(Obj_800de6e8 *arg0, u16 arg1, void *arg2) {
    Gen_800de6e8 *gen = arg0->gen;

    switch (arg1) {
    case 1: {
        Def_800de6e8 *def = (Def_800de6e8 *)arg2;
        arg0->posPtr = &gen->x;
        gen->def = def;
        gen->x = def->x;
        gen->y = def->y;
        gen->z = def->z;
        gen->unk4D = 0;
        gen->unk48 = 0;
        gen->unk4C = 0;
        gen->unk0 = 0;
        if (gen->def->hasBox != 0) {
            Ref_800de6e8 *ref = (Ref_800de6e8 *)((u32)gen->def->boxOff + (u32)gen->def + 0xA4);
            Box_800de6e8 *box = D_801281a8->boxes[ref->idx];
            gen->bx0 = box->unk10;
            gen->bz0 = box->unk18;
            gen->bx1 = gen->bx0 + box->unk28;
            gen->bz1 = gen->bz0 + box->unk30;
            gen->unk4E = 1;
        } else {
            gen->unk4E = 0;
        }
        func_80035a54(D_8012a16c, arg0);
        return 1;
    }
    case 2:
        break;
    case 3: {
        Def_800de6e8 *def = gen->def;
        f32 dt = *(f32 *)arg2;
        if ((def->flagIdx == 0 || D_80129470[def->flagIdx - 1] == def->flagVal) &&
            (def->cntIdx == 0 || D_80128c30[def->cntIdx - 1] >= def->cntVal)) {
            if (ovl0_func_800de1b0(gen, dt) == 1) {
                func_80036144(arg0->id);
            }
        }
        return 1;
    }
    case 12:
        gen->unk4D = 0;
        gen->unk48 = 0;
        gen->unk4C = 0;
        break;
    default:
        return 1;
    }
    return 1;
}
