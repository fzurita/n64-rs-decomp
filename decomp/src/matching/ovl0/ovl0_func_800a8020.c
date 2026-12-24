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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[12];
} Mat3x4;

typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} PartInst;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} PartDef;

typedef struct {
    void *inst;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 objId;
    s32 ownerIdx;
    u8 padBC[0x158 - 0xBC];
    u16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    u8 pad16C[0x178 - 0x16C];
    s32 secondaryType;
    u8 pad17C[4];
    u16 statusFlags;
    u8 pad182[0x29C - 0x182];
} CraftVars;

typedef struct {
    u8 pad0[4];
    CraftVars cv;
} CraftSlot;

extern CraftSlot D_80128988[];

typedef struct {
    s32 player;
    u8 pad4[0x20];
    PartDef *gunInfo[2];
    PartInst *gunNode[2];
    u16 aimId;
    u16 pad36;
    f32 gunPitch;
    f32 gunPitchTarget;
    f32 gunYaw[2];
    u8 secGun;
} AwingVars;

typedef struct {
    u16 cur;
    u8 pad2[4];
} PadState;

typedef struct {
    u8 pad0[0x1A];
    u16 fireMask;
    u8 pad1C;
    u8 secMask;
    u16 modeMask;
    u8 pad20[4];
} InputMap;

typedef struct {
    u8 pad0[4];
    u16 mode;
} CamObj;

typedef struct {
    s32 pad0;
    CamObj *cam;
    u8 pad8[0x144 - 8];
} Viewport;

extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern f32 func_80016ce0(f32);
extern void func_8001700c(Mat3x4 *, Mat3x4 *);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_800513b0(Mat3x4 *, void *, f32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u16 ovl0_func_800a7a58(void *, Vec3f *, u16, f32, f32, f32, s32);
extern void ovl0_func_800a7e30(AwingVars *, s32, Vec3f *);
extern u8 ovl0_func_800ee2e0(s32, f32, void *, void *, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, void *, s32, u8, u16);
extern void ovl0_func_800f2510(s32, f32);

extern PadState D_80121758[];
extern InputMap ovl0_D_800fda08[];
extern Viewport D_801298e8[];
extern f32 ovl0_D_800fb478;
extern Vec3f ovl0_D_800fb488;
extern Vec3f ovl0_D_800fb494;

static __inline__ void apply_part_x(PartInst *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = &inst->mat;
    func_80017e0c(pm);
    if (pd->flags & 1) {
        func_80017e4c(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
    }
    if (pd->flags & 2) {
        func_80017e80(pm, pd->scale.x, pd->scale.y, pd->scale.z);
    }
    if (pd->flags & 4) {
        func_80018768(pm, pd->rot);
    }
    func_80017edc(pm, ang);
    if ((pd->flags & 9) == 9) {
        func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ u16 find_aim_w(void *a, Vec3f *b, u16 c, f32 d, f32 e, f32 f) {
    return ovl0_func_800a7a58(a, b, c, d, e, f, 0);
}

void ovl0_func_800a8020(AwingVars *vars, f32 dt) {
    Mat3x4 m;
    Mat3x4 inv;
    Vec3f local;
    Vec3f aimPos;
    Vec3f shot;
    Vec3f v1;
    Vec3f v0;
    u16 target;
    CraftVars *cv = &D_80128988[vars->player].cv;
    u16 aim;

    if (D_80128988[cv->ownerIdx].cv.statusFlags & 1) {
        if (cv->refireTimer > 0.0f) {
            cv->refireTimer -= dt;
        } else if (D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].fireMask) {
            if (D_80128988[vars->player].cv.fireMode == 1) {
                cv->refireTimer += cv->refireDelayMulti;
                ovl0_func_800a7e30(vars, cv->gunIndex, &shot);
                func_800864bc(NULL, &shot, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                ovl0_func_800a7e30(vars, cv->gunIndex + 1, &shot);
                func_800864bc(NULL, &shot, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                cv->gunIndex ^= 2;
            } else {
                cv->refireTimer += cv->refireDelay;
                ovl0_func_800a7e30(vars, cv->gunIndex, &shot);
                cv->gunIndex = (cv->gunIndex + 1) & 1;
                func_800864bc(NULL, &shot, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
            }
        }
        if (ovl0_func_800ee2e0(0, dt, &cv->pos, cv->inst,
                D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].secMask,
                &target, cv->objId)) {
            ovl0_func_800f00cc(0, cv->objId, &cv->pos, cv->inst, cv->secondaryType, vars->secGun, target);
            vars->secGun ^= 1;
        }
        if (D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].modeMask) {
            cv->fireMode ^= 1;
            cv->gunIndex = 0;
        }
    }

    aim = find_aim_w(&cv->pos, &aimPos, vars->aimId, 10.0f, 0.9659258f, 15.0f);
    target = aim;
    if (aim != 0xFFFF) {
        vars->aimId = aim;
        func_800513b0(&m, &cv->pos, 1.0f);
        if (D_801298e8[vars->player].cam->mode == 3) {
            m.m[9] += cv->fwd.x * ovl0_D_800fb478;
            m.m[10] += cv->fwd.y * ovl0_D_800fb478;
            m.m[11] += cv->fwd.z * ovl0_D_800fb478;
        }
        func_8001700c(&inv, &m);
        func_80013e38(&inv, &aimPos, &local);
        if (func_800188a4(&local) <= 0.0f) {
            goto no_aim;
        }
        v0.x = local.x + -0.4f;
        v0.y = 0.0f;
        v0.z = local.z;
        func_800188d0(&v0);
        vars->gunYaw[0] = func_80016ce0(func_80018960(&v0, &ovl0_D_800fb494)) * 57.295776f;
        v1.x = local.x + 0.4f;
        v1.y = 0.0f;
        v1.z = local.z;
        func_800188d0(&v1);
        vars->gunYaw[1] = func_80016ce0(func_80018960(&v1, &ovl0_D_800fb494)) * 57.295776f;
        local.x = 0.0f;
        func_800188d0(&local);
        vars->gunPitchTarget = func_80016ce0(func_80018960(&local, &ovl0_D_800fb488)) * 57.295776f;
    } else {
no_aim:
        vars->gunPitchTarget = vars->gunYaw[0] = vars->gunYaw[1] = 0.0f;
    }

    if (vars->gunPitch < vars->gunPitchTarget) {
        vars->gunPitch += dt * 21.0f;
        if (vars->gunPitch > vars->gunPitchTarget) {
            vars->gunPitch = vars->gunPitchTarget;
        }
    } else {
        vars->gunPitch -= dt * 21.0f;
        if (vars->gunPitch < vars->gunPitchTarget) {
            vars->gunPitch = vars->gunPitchTarget;
        }
    }

    apply_part_x(vars->gunNode[0], vars->gunInfo[0], vars->gunPitch);
    apply_part_x(vars->gunNode[1], vars->gunInfo[1], vars->gunPitch);
    ovl0_func_800f2510(0, dt);
}
