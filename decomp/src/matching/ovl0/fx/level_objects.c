/* Merged Pure-C TU: ovl0/fx/level_objects (44 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    void (*fn)(void);
    u8 pad[0x0C];
} FnEntry;
typedef struct {
    void (*f0)(void);
    void (*f4)(void);
    void (*f8)(void);
    void (*fc)(void);
} LevelFuncs;
typedef struct { u16 f0; u16 f2; s16 f4; u16 f6; s32 f8; u8 pad[4]; } MsgDmg;
typedef struct { u16 f0; s16 f2; s32 f4; } MsgHealth;
typedef struct {
    u16 f0;
    u8 pad2[4];
    u16 f6;
    u8 pad8[0x64];
    s32 f6C[1];
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
} ObjRef;
typedef struct { u8 pad[6]; u16 f6; } ObjBase;
typedef struct { u8 pad[0x10]; void *f10; u8 pad14[2]; u16 f16; } ObjWrap;
typedef struct { u8 pad[6]; u8 f6; } S_1216e0;
typedef struct { u8 pad[5]; u8 f5; } S_801216e0;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad0[6];
    u16 idx;
} ObjRef_u29;
typedef struct { s32 f0; f32 f4; s32 f8; f32 fC; s8 f10; u8 pad[7]; s8 f18; u8 pad2[7]; } Msg20;
typedef struct { u8 pad[6]; u16 f6; } ObjRef_u31;
typedef struct { u8 pad[0x4C]; f32 f4C; f32 f50; u8 pad2[0xBE]; u8 f112; } AiActor;
typedef struct { u8 pad[6]; u16 f6; } ObjRef_u33;
typedef struct { u8 pad[0x10]; AiActor *f10; } ObjWrap_u33;
typedef struct { u8 pad[2]; u8 f2; u8 pad3[3]; u16 f6; u8 pad8[0x64]; s32 f6C[4]; } ObjRef_u34;
typedef struct { u8 pad[0x10]; void *f10; } ObjWrap_u34;
typedef struct { s32 f0; u8 pad[0x14]; s8 f18; u8 pad2[7]; } Msg20_u36;
typedef struct { u8 pad[6]; u16 f6; } ObjRef_u36;

extern s32 D_80121740;
extern s32 D_801288b4;
extern u8 D_80129470[];
extern s32 D_80128c30[];
extern u8 D_8012a598[];
extern f32 D_80121774;
extern f32 ovl0_D_800fe5d4;
extern s32 ovl0_D_800fe5d0;
extern s32 ovl0_D_800fe610;
extern u8 D_801288b0;
extern u8 D_80121756;
extern s32 D_80092ce0;
extern f32 D_8012a30c;

extern void func_80035cac(u16, s32, void *);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern s32 ovl0_func_800e3bd8(void *);
extern s32 func_80061370();
extern s32 func_8005c388();
extern s16 func_80003b60(void);
extern s32 ovl0_func_800ebd1c(s32, u8, u8, u8, s32, s32);
extern s32 ovl0_func_800ebd9c();
extern Vec3f *func_8003752c(u16);
extern s32 func_800613c4(s32);
extern s32 func_80061320();
extern s32 ovl0_func_800eb004(void *, void *, f32, f32, f32, f32, f32);
extern u8 ovl0_func_800eb1fc(void *, void *, f32, f32, f32, f32, f32);
extern f32 ovl0_func_800e3c88(s32);
extern s32 ovl0_func_800e1230();
extern s32 ovl0_func_800e141c();
extern s32 ovl0_func_800e1794();

void ovl0_func_800b8b80(void) {
    extern FnEntry ovl0_D_800fc040[];

    ovl0_D_800fc040[D_80121740].fn();
}

void ovl0_func_800b8bb8(void) {
    extern LevelFuncs ovl0_D_800fc040[];

    ovl0_D_800fc040[D_80121740].f4();
}

void ovl0_func_800b8bf0(void) {
    extern LevelFuncs ovl0_D_800fc040[];

    ovl0_D_800fc040[D_80121740].f8();
}

void ovl0_func_800b8c28(void) {
    extern LevelFuncs ovl0_D_800fc040[];

    ovl0_D_800fc040[D_80121740].fc();
}

s32 ovl0_func_800b8c60(const char *arg0, s32 arg1) {
    extern ObjWrap *func_8003750c(u16);
    extern ObjBase *func_8003eed8(const char *);

    s32 res = 0;
    ObjBase *obj = func_8003eed8(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            MsgDmg dmg;
            ObjWrap *w;
            dmg.f4 = 7;
            dmg.f0 = 0xFFFF;
            dmg.f2 = 0xFFFF;
            dmg.f6 = (arg1 <= 0xFFFF) ? (u16)arg1 : 0xFFFF;
            dmg.f8 = 0;
            func_80035cac(obj->f6, 5, &dmg);
            w = func_8003750c(obj->f6);
            if (w->f10 != NULL) {
                res = ovl0_func_800e3bd8(func_8003750c(obj->f6)->f10);
            } else {
                MsgHealth h;
                h.f0 = 0xFFFF;
                h.f2 = -1;
                func_80035cac(w->f16, 0xB, &h);
                if (h.f2 != -1) {
                    res = h.f4;
                } else {
                    res = *(s32 *)((u8 *)obj + D_801288b4 * 4 + 0x6C);
                }
            }
        } else {
            ObjRef *a = (ObjRef *)((u32)obj | (((u32)obj << 1) & 1U));
            *(s32 *)((u8 *)a + D_801288b4 * 4 + 0x6C) -= arg1;
            res = *(s32 *)((u8 *)a + D_801288b4 * 4 + 0x6C);
            if (a->f0 == 0x14) {
                func_8005a334(a->f78, a->f7C, a->f70, a->f74, a->f80, a->f84);
            }
        }
    }
    return res;
}

s32 ovl0_func_800b8dd0(void) {
    return D_80121740;
}

s32 ovl0_func_800b8de0(void) {
    return D_801288b4;
}

void ovl0_func_800b8df0(void) {
    func_80061370(0);
}

s32 ovl0_func_800b8e0c(s32 arg0, u8 arg1) {
    if (arg0 != 0) {
        s32 old = D_80129470[arg0 - 1];
        D_80129470[arg0 - 1] = arg1;
        return old;
    }
    return 1;
}

void ovl0_func_800b8e34(u8 *arg0, s8 arg1) {
    while (*arg0 != 0) {
        D_80129470[*arg0++ - 1] = arg1;
    }
}

s32 ovl0_func_800b8e68(s32 arg0) {
    if (arg0 != 0) {
        return D_80129470[arg0 - 1];
    }
    return 1;
}

s32 ovl0_func_800b8e8c(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        s32 old = D_80128c30[arg0 - 1];
        D_80128c30[arg0 - 1] = arg1;
        return old;
    }
    return 0;
}

s32 ovl0_func_800b8eb8(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        D_80128c30[arg0 - 1] += arg1;
        return D_80128c30[arg0 - 1];
    }
    return 0;
}

s32 ovl0_func_800b8ee8(s32 arg0) {
    if (arg0 != 0) {
        return D_80128c30[arg0 - 1];
    }
    return 0;
}

s32 ovl0_func_800b8f14(s32 arg0, u8 arg1) {
    s32 old = D_8012a598[arg0];
    D_8012a598[arg0] = arg1;
    return old;
}

void ovl0_func_800b8f2c(s32 arg0, s32 arg1) {
    extern S_1216e0 D_801216e0;

    if (arg1 >= 1 && arg1 <= 8) {
        S_1216e0 *p = &D_801216e0;
        if (arg0 != 0) {
            p->f6 |= 1 << (arg1 - 1);
        } else {
            p->f6 &= ~(1 << (arg1 - 1));
        }
    }
}

void ovl0_func_800b8f7c(s32 arg0) {
    extern S_801216e0 D_801216e0;

    u32 bit = arg0 - 1;
    if (bit < 8U) {
        D_801216e0.f5 |= (1 << bit);
    }
}

f32 ovl0_func_800b8fac(s32 arg0) {
    extern s32 ovl0_D_800fe5e8;

    return *(f32 *) &((&ovl0_D_800fe5e8)[arg0]);
}

f32 ovl0_func_800b8fc8(s32 arg0, f32 arg1) {
    extern f32 ovl0_D_800fe5e8[];

    f32 old = ovl0_D_800fe5e8[arg0];
    ovl0_D_800fe5e8[arg0] = arg1;
    return old;
}

f32 ovl0_func_800b8fe4(void) {
    return D_80121774;
}

f32 ovl0_func_800b8ff4(void) {
    return ovl0_D_800fe5d4;
}

void ovl0_func_800b9004(void) {
    if (ovl0_D_800fe610 == 0) {
        ovl0_D_800fe5d0 |= 4;
        func_8005c388();
    }
}

void ovl0_func_800b9038(void) {
    if (ovl0_D_800fe610 == 0) {
        ovl0_D_800fe5d0 |= 8;
        func_8005c388();
    }
}

s32 ovl0_func_800b906c(void) {
    return D_801288b0 == 0;
}

void ovl0_func_800b907c(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 < 0) {
        var_a0 = 0;
    }
    if (var_a0 >= 0x100) {
        var_a0 = 0xFF;
    }
    D_80121756 = (u8) var_a0;
}

s16 ovl0_func_800b909c(s32 arg0) {
    return func_80003b60() % arg0;
}

s32 ovl0_func_800b90fc(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    return ovl0_func_800ebd1c(arg0, arg1, arg2, arg3, arg4, 0) & 0xFF;
}

s32 ovl0_func_800b9130(void) {
    return ovl0_func_800ebd9c() & 0xFF;
}

void ovl0_func_800b9150(s32 arg0) {
    D_80092ce0 = arg0;
    ovl0_D_800fe5d0 |= 0x40;
}

f32 ovl0_func_800b916c(void *arg0) {
    extern ObjRef_u29 *func_8003eed8(void *);

    ObjRef_u29 *p;
    Vec3f *a;
    Vec3f *b;
    Vec3f d;

    p = func_8003eed8(arg0);
    if (p != NULL && p->idx != 0xFFFF) {
        a = func_8003752c(p->idx);
        b = func_8003752c((u16)func_800613c4(0));
        d.x = a->x - b->x;
        d.y = a->y - b->y;
        d.z = a->z - b->z;
        return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    }
    return 10000000.0f;
}

f32 ovl0_func_800b9218(void) {
    return (*(f32 *)((s8 *)(func_80061320(0)) + (4))) * 4.0f;
}

void ovl0_func_800b9244(const char *arg0, f32 arg1, s8 arg2, f32 arg3) {
    extern ObjRef_u31 *func_8003eed8(const char *);

    Msg20 msg;
    ObjRef_u31 *obj = func_8003eed8(arg0);
    if (obj != NULL && obj->f6 != 0xFFFF) {
        msg.f18 = 5;
        msg.f4 = arg1;
        msg.f8 = 0;
        msg.fC = arg3;
        msg.f10 = arg2;
        func_80035cac(obj->f6, 9, &msg);
    }
}

s32 ovl0_func_800b92bc(s32 arg0, s32 arg1) {
    extern s32 func_8003750c();
    extern s32 func_8003eed8();

    f32 var_f2;
    f32 var_f4;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0_2 = func_8003eed8();
    if (temp_v0_2 != NULL) {
        if ((*(u16 *)((s8 *)(temp_v0_2) + (6))) != 0xFFFF) {
            temp_v0 = func_8003eed8(arg1);
            if (temp_v0 != NULL) {
                temp_a0 = (*(s32 **)((s8 *)(func_8003750c((*(u16 *)((s8 *)(temp_v0_2) + (6))))) + (0x10)));
                if (temp_a0 != NULL) {
                    if ((*(u8 *)((s8 *)(temp_a0) + (0x112))) == 1) {
                        var_f4 = (*(f32 *)((s8 *)(temp_a0) + (0x4C)));
                        var_f2 = (*(f32 *)((s8 *)(temp_a0) + (0x50)));
                    } else {
                        var_f2 = 0.0f;
                        var_f4 = 0.0f;
                    }
                    return ovl0_func_800eb004(temp_a0, temp_v0, var_f2, 0.0f, 0.0f, 0.0f, var_f4) & 0xFF;
                }
                goto block_8;
            }
        }
        return 0;
    }
block_8:
    return 0;
}

s32 ovl0_func_800b937c(const char *arg0, const char *arg1) {
    extern ObjRef_u33 *func_8003eed8(const char *);
    extern ObjWrap_u33 *func_8003750c(u16);

    ObjRef_u33 *a = func_8003eed8(arg0);
    if (a != NULL && a->f6 != 0xFFFF) {
        ObjRef_u33 *b = func_8003eed8(arg1);
        if (b != NULL) {
            AiActor *p = func_8003750c(a->f6)->f10;
            if (p != NULL && p->f112 == 1) {
                f32 t = p->f4C;
                f32 s = p->f50;
                return ovl0_func_800eb1fc(p, b, s, 0.0f, 0.0f, 0.0f, t);
            }
        }
    }
    return 0;
}

s32 ovl0_func_800b942c(const char *arg0) {
    extern ObjRef_u34 *func_8003eed8(const char *);
    extern ObjWrap_u34 *func_8003750c(u16);

    MsgHealth msg;
    ObjRef_u34 *obj = func_8003eed8(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            void *ai = func_8003750c(obj->f6)->f10;
            if (ai != NULL) {
                return ovl0_func_800e3bd8(ai);
            }
            msg.f0 = 0xFFFF;
            msg.f2 = -1;
            func_80035cac(obj->f6, 0xB, &msg);
            if (msg.f2 != -1) {
                return msg.f4;
            }
            return 0x7FFFFFFF;
        }
        if (obj->f2 == 0) {
            return *(s32 *)((u8 *)obj + D_801288b4 * 4 + 0x6C);
        }
    }
    return 0x7FFFFFFF;
}

f32 ovl0_func_800b94f4(s32 arg0) {
    extern void *func_8003750c(s32);
    extern void *func_8003eed8(s32);

    void *p = func_8003eed8(arg0);
    if (p != NULL && *(u16 *)((s8 *)p + 6) != 0xFFFF) {
        s32 x = *(s32 *)((s8 *)func_8003750c(*(u16 *)((s8 *)p + 6)) + 0x10);
        if (x != 0) return ovl0_func_800e3c88(x);
    }
    return 100.0f;
}

void ovl0_func_800b9554(const char *arg0, s32 arg1) {
    extern ObjRef_u36 *func_8003eed8(const char *);

    Msg20_u36 msg;
    ObjRef_u36 *obj = func_8003eed8(arg0);
    if (obj != NULL && obj->f6 != 0xFFFF && arg1 >= 0 && arg1 < 3) {
        msg.f18 = 8;
        msg.f0 = arg1;
        func_80035cac(obj->f6, 9, &msg);
    }
}

void ovl0_func_800b95b8(f32 arg0) {
    D_8012a30c = arg0;
}

void ovl0_func_800b95c4(s32 arg0) {
    extern void func_8005b934(s32, s32, s32, s32);

    func_8005b934(arg0, 0x73, 0, 0x43);
}

void ovl0_func_800b95e8(s32 arg0, f32 arg1) {
    extern s32 func_8005b934(s32, s32, f32, s32);

    func_8005b934(arg0, 0x73, arg1, 0x43);
}

void ovl0_func_800b9610(void) {
    func_8005c388();
}

void ovl0_func_800b962c(void) {
    ovl0_func_800e1230();
}

void ovl0_func_800b9648(void) {
    ovl0_func_800e141c();
}

void ovl0_func_800b9664(void) {
    ovl0_func_800e1794();
}
