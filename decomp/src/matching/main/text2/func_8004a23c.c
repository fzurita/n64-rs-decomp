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
    u8 pad0[0xF4];
    u16 unkF4;
} ShipObj;

typedef struct {
    u8 active;
    u8 pad1[3];
    ShipObj *obj;
    u8 pad8[0x144 - 8];
} Slot144;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 pad10[0x2A0 - 0x10];
} Struct2A0;

typedef struct {
    u16 type;
    u8 pad2[0xE];
    f32 x, y, z;
    u8 pad1C[0x4C];
    s32 nameOff;
} ScriptObj;

extern void func_80036498(u16);
extern ScriptObj *func_8003eed8(u8 *);
extern void func_800a12a0(Struct2A0 *, s32);
extern void func_800f2154(s32);
extern u8 *D_80092ce0;
extern s32 D_800fe5d0;
extern Struct2A0 D_8012898c[];
extern Slot144 D_801298e8[];

void func_8004a23c(s32 arg0, u8 *arg1) {
    Struct2A0 *st = &D_8012898c[arg0];
    ShipObj *obj = D_801298e8[arg0].obj;

    if (obj->unkF4 != 0xFFFF) {
        func_80036498(obj->unkF4);
        obj->unkF4 = 0xFFFF;
    }
    if (arg1 != NULL) {
        ScriptObj *sc = func_8003eed8(arg1);
        u8 *nextName = (u8 *)((u32)sc->nameOff + (u32)sc);
        if (*nextName != '-' && *nextName != 0) {
            ScriptObj *target = func_8003eed8(nextName);
            u16 type = target->type;
            switch (type) {
                case 2:
                    st->unk4 = target->x;
                    st->unk8 = target->y;
                    D_800fe5d0 |= 0x80;
                    st->unkC = target->z;
                    if (((u32)nextName << 1) & 1U) {
                        do {
                            do {
                                D_800fe5d0 = (s32)target->type;
                            } while (0);
                        } while (0);
                    }
                    return;
                case 1:
                    func_800f2154(0);
                    func_800a12a0(st, 0);
                    break;
                case 38:
                    D_80092ce0 = nextName;
                    D_800fe5d0 |= 0x40;
                    return;
            }
        }
    }
    D_800fe5d0 |= 0x80;
}
