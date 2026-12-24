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
    f32 m[12];
    u8 pad[0x2A0 - 0x30];
} CraftOrient;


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
    u8 pad0[0xB8];
    s32 ownerIdx;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 targetSpeed;
    f32 accel;
    f32 decel;
    u8 padF8[0x118 - 0xF8];
    f32 yawGain;
    u8 pad11C[0x180 - 0x11C];
    u16 statusFlags;
    u8 pad182[0x250 - 0x182];
    Mat3x4 orient;
    u8 pad280[0x2A0 - 0x280];
} CraftVars;

typedef struct {
    s32 player;
    f32 brakeT[2];
    PartInst *partNode[4];
    PartDef *partInfo[4];
    u8 pad2C;
    u8 slow;
} SpeederVars;

typedef struct {
    u16 cur;
    u8 pad2[4];
} PadState;

typedef struct {
    u8 pad0[6];
    u16 lookMask;
    u8 pad8[0xC];
    u16 brakeLMask;
    u16 brakeRMask;
    u16 boostMask;
    u8 pad1A[0xA];
} InputMap;

typedef struct {
    f32 turn;
    f32 pitch;
} CtrlAxes;

extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern f32 func_80025000(f32);
extern void func_80047084(s32, f32, f32, CraftOrient *, f32, f32);
extern f32 ovl0_func_800a31e0(CraftVars *, f32);

extern CraftVars D_8012898c[];
extern PadState D_80121758[];
extern InputMap ovl0_D_800fda08[];
extern CtrlAxes ovl0_D_800fd9c8[];

static __inline__ void Speeder_Flap(PartInst *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = &inst->mat;
    func_80017e0c(pm);
    if (pd->flags & 1) {
        func_80017e4c(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
    }
    if (pd->flags & 2) {
        func_80017e80(pm, pd->scale.x, pd->scale.y, pd->scale.z);
    }
    func_80017edc(pm, ang);
    if (pd->flags & 4) {
        func_80018768(pm, pd->rot);
    }
    if ((pd->flags & 9) == 9) {
        func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ void stub_engine(f32 max_s, f32 min_s, f32 cur_s) {
    (void)max_s;
    (void)min_s;
    (void)cur_s;
}

static __inline__ void call_47084(SpeederVars *v, f32 d, f32 dt) {
    s32 p = v->slow;
    f32 s = p ? 0.75f : 1.0f;
    func_80047084(v->player, d, d, &((CraftOrient *)((u8 *)D_8012898c + 0x250))[p = v->player], s, dt);
}

#define MIN_SPD ((vars->slow == 0) ? 1.875f : 0.9375f)
#define CRU_SPD ((vars->slow == 0) ? 2.625f : 1.3125f)
#define MAX_SPD ((vars->slow == 0) ? 3.5625f : 1.78125f)

void ovl0_func_8009c0b4(SpeederVars *vars, f32 dt) {
    CraftVars *cv = &D_8012898c[vars->player];
    u8 rightWingUp = 0;

    if (*(u16 *)(((u8 *)D_8012898c + 0x180) + cv->ownerIdx * (s32)sizeof(CraftVars)) & 1) {
        Vec3f right;
        Vec3f up;
        f32 target = cv->targetSpeed;

        right.x = ((CraftOrient *)((u8 *)D_8012898c + 0x250))[cv->ownerIdx].m[0];
        right.y = ((CraftOrient *)((u8 *)D_8012898c + 0x250))[cv->ownerIdx].m[3];
        right.z = ((CraftOrient *)((u8 *)D_8012898c + 0x250))[cv->ownerIdx].m[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        if (func_80018960(&right, &up) > 0.0f) {
            rightWingUp = 1;
        }
        cv->yawGain = 35.0f;

        if (D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeLMask) {
            target = MIN_SPD + (CRU_SPD - MIN_SPD) / 3.0f;
            vars->brakeT[0] += dt;
            if (vars->brakeT[0] > 0.5f) {
                vars->brakeT[0] = 0.5f;
            }
            if (rightWingUp && !(D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeRMask)) {
                cv->yawGain = 60.0f;
            }
        } else {
            vars->brakeT[0] -= dt;
            if (vars->brakeT[0] < 0.0f) {
                vars->brakeT[0] = 0.0f;
            }
            cv->yawGain = 35.0f;
        }

        if (D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeRMask) {
            target = MIN_SPD + (CRU_SPD - MIN_SPD) / 3.0f;
            vars->brakeT[1] += dt;
            if (vars->brakeT[1] > 0.5f) {
                vars->brakeT[1] = 0.5f;
            }
            if (!rightWingUp && !(D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeLMask)) {
                cv->yawGain = 60.0f;
            }
        } else {
            vars->brakeT[1] -= dt;
            if (vars->brakeT[1] < 0.0f) {
                vars->brakeT[1] = 0.0f;
            }
        }

        if ((D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeLMask) &&
            (D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeRMask)) {
            target = MIN_SPD;
        }

        Speeder_Flap(vars->partNode[0], vars->partInfo[0], (vars->brakeT[0] / 0.5f) * -90.0f);
        Speeder_Flap(vars->partNode[1], vars->partInfo[1], (vars->brakeT[1] / 0.5f) * -90.0f);

        if (!(D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].lookMask)) {
            f32 turn = ovl0_D_800fd9c8[vars->player].turn;
            if (turn < 0.0f) {
                turn = (1.0f - func_80025000(-turn * 1.5707964f));
                Speeder_Flap(vars->partNode[2], vars->partInfo[2], turn * 45.0f);
                Speeder_Flap(vars->partNode[3], vars->partInfo[3], 0.0f);
            } else {
                turn = 1.0f - func_80025000(turn * 1.5707964f);
                Speeder_Flap(vars->partNode[2], vars->partInfo[2], 0.0f);
                Speeder_Flap(vars->partNode[3], vars->partInfo[3], turn * 45.0f);
            }
        } else {
            Speeder_Flap(vars->partNode[2], vars->partInfo[2], 0.0f);
            Speeder_Flap(vars->partNode[3], vars->partInfo[3], 0.0f);
        }

        if (D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].boostMask) {
            target = MAX_SPD;
        }
        if (!(D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeRMask) &&
            !(D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].brakeLMask) &&
            !(D_80121758[vars->player].cur & ovl0_D_800fda08[vars->player].boostMask)) {
            if (cv->speed < CRU_SPD) {
                target = CRU_SPD;
            }
        }
        if (target < MIN_SPD) {
            target = MIN_SPD;
        }
        if (target > MAX_SPD) {
            target = MAX_SPD;
        }
        cv->targetSpeed = target;
        if (target - cv->speed > cv->accel) {
            cv->speed += cv->accel;
        } else {
            cv->speed = target;
        }
        if (target - cv->speed < -cv->decel) {
            cv->speed -= cv->decel;
        } else {
            cv->speed = target;
        }
    } else {
        Speeder_Flap(vars->partNode[0], vars->partInfo[0], 0.0f);
        Speeder_Flap(vars->partNode[1], vars->partInfo[1], 0.0f);
        Speeder_Flap(vars->partNode[2], vars->partInfo[2], 0.0f);
        Speeder_Flap(vars->partNode[3], vars->partInfo[3], 0.0f);
    }

    {
        f32 r = ovl0_func_800a31e0(cv, dt);
        f32 max_s = MAX_SPD;
        f32 min_s = MIN_SPD;
        f32 cur_s = cv->speed;
        if (r != max_s && max_s != min_s && cur_s != r && cur_s != max_s) {}
        call_47084(vars, 0.046875f, dt);
    }
}
