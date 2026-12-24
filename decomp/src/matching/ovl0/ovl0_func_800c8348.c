/* @rodata_base_mod8 4 */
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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;

typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x20];
    Mat3x4 mat;
} ModelInst;

typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} ModelNode;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 quat[4];
    Vec3f trans;
} NodeInfo;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x70 - 0x34];
    s32 destroyed[6];
    u8 pad88[4];
    s32 path_off;
    s32 spline_speed[3];
    u8 pad9C[4];
    s32 side;
    s32 in_radar;
    s32 targetMode1;
    s32 targetMode2;
    u8 padB0[0xD4 - 0xB0];
    f32 gunTurn[3];
} TankDroidActor;

typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
} HitMsg;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    TankDroidActor *actor;
    s32 ai;
    ModelNode *tnode_Guns;
    ModelNode *tnode_Barrels;
    NodeInfo *turretInfo;
    NodeInfo *barrelInfo;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 gunHeight;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 turnSound;
    u8 pad6C[0xAC - 0x6C];
    s32 treadSound;
    u8 padB0[0xF0 - 0xB0];
    u8 turnSoundOn;
    u8 treadSoundOn;
    s8 farTicks;
    u8 state;
    u8 padF4[4];
    f32 flash;
    f32 recoil;
} TankDroidVars;

typedef struct {
    u8 pad0[4];
    TankDroidVars *data;
    TankDroidVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern f64 fabs(f64);
extern s16 func_80003b60(void);
extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018014(Mat3x4 *, f32);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern void func_80018128(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern void *func_8003eed8(u8 *);
extern s32 func_8003f0d0(TankDroidVars *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(s32, ModelInst *, TankDroidVars *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, NodeInfo **);
extern void func_800513b0(Mat3x4 *, TankDroidVars *, f32);
extern void func_800515d8(TankDroidVars *, f32, f32, f32);
extern void func_80056438(Vec3f *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_80061124(TankDroidVars *, f32, f32, s32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80068250(Vec3f *, u16, f32, f32, f32, f32);
extern void func_8006ad68(void *);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void ovl0_func_8009b9b0(TankDroidVars *, f32, u8 *);
extern void ovl0_func_800c7990(void);
extern void ovl0_func_800c7cfc(TankDroidVars *, f32);
extern void ovl0_func_800de048(s32 *, s32, GameObj *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern u8 ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e226c(s32);
extern u8 ovl0_func_800e2664(s32, f32, f32);
extern void ovl0_func_800e3968(s32, s32, TankDroidActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4824(s32, f32, f32, s32);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eb004(s32, void *, s32, f32, f32, f32, f32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb640(s32, s32, u8, u8, s32, s32);
extern void ovl0_func_800eb67c(s32, s32, s32);

extern s32 ovl0_D_800fc470;
extern u8 D_80121709;
extern s32 D_801288b4;
extern u16 D_8012a130[];
extern u16 D_8012a144;

static __inline__ void node_mtx_begin(Mat3x4 *m, NodeInfo *info) {
    func_80017e0c(m);
    if (info->flags & 1) {
        func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        func_80018768(m, info->quat);
    }
}

static __inline__ void node_mtx_end(Mat3x4 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

static __inline__ void update_timers(TankDroidVars *tdroid, f32 step) {
    if (tdroid->flash < 1.0f) {
        tdroid->flash += step;
        if (tdroid->flash > 1.0f) {
            tdroid->flash = 1.0f;
            tdroid->recoil = 0.0f;
        } else if (tdroid->flash < 0.2f) {
            tdroid->recoil = tdroid->flash * 5.0f;
        } else {
            tdroid->recoil = 1.0f - (tdroid->flash - 0.2f) * 1.25f;
        }
    }
}

static __inline__ void update_follow(TankDroidVars *tdroid, f32 dt) {
    if (ovl0_func_800e217c(tdroid->ai) == 1) {
        ObjBody saved;
        Mat3x4 m;
        saved = tdroid->body;
        func_80018128(&m, tdroid->pitch);
        func_80017f78(&m, tdroid->yaw);
        func_80013e38(&m, &saved.fwd, &tdroid->body.fwd);
        func_80013e38(&m, &saved.up, &tdroid->body.up);
        if (ovl0_func_800e226c(tdroid->ai) == 1) {
            ovl0_func_800e4824(tdroid->ai, dt, 0.0f, 0);
        }
        if (ovl0_func_800e2664(tdroid->ai, 80.0f,
                               ((TankDroidActor *)((u32)(D_801288b4 * 4) + (u32)tdroid->actor))->gunTurn[0]) == 1) {
            ovl0_func_800e4824(tdroid->ai, dt, 0.0f, 1);
        }
        tdroid->body = saved;
    }
}

s32 ovl0_func_800c8348(GameObj *arg0, u16 arg1, void *arg2) {
    TankDroidVars *tdroid = arg0->data;

    switch (arg1) {
    case 1: {
        TankDroidActor *a = (TankDroidActor *)arg2;
        f32 inv;
        u8 *pathName;

        tdroid->actor = a;
        tdroid->inst = func_8004e714("tankdroid");
        tdroid->inst->lodDist = &ovl0_D_800fc470;
        tdroid->body.pos.x = a->pos.x;
        tdroid->body.pos.y = a->pos.y;
        tdroid->body.pos.z = a->pos.z;
        func_800515d8(tdroid, a->rot.x, a->rot.y, a->rot.z);
        tdroid->body.vel.x = tdroid->body.vel.y = tdroid->body.vel.z = 0.0f;
        inv = 1.0f / tdroid->inst->def->radius;
        tdroid->scale = inv * a->scale.x;
        func_800180f0(&tdroid->inst->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&tdroid->inst->mat, a->rot.x);
        func_80017f78(&tdroid->inst->mat, a->rot.y);
        func_80018014(&tdroid->inst->mat, a->rot.z);
        func_80017e4c(&tdroid->inst->mat, tdroid->body.pos.x, tdroid->body.pos.y, tdroid->body.pos.z);
        arg0->frame = tdroid;
        arg0->inst = tdroid->inst;
        tdroid->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
        tdroid->targetNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
        tdroid->gunHeight = (tdroid->scale / 0.075f) * -0.54f;
        tdroid->tnode_Guns = func_80050c98(tdroid->inst, "toptrns", &tdroid->turretInfo);
        tdroid->tnode_Barrels = func_80050c98(tdroid->inst, "barreltr", &tdroid->barrelInfo);
        tdroid->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
        if (a->in_radar != 0) {
            tdroid->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            tdroid->radarNode = 0xFFFF;
        }
        tdroid->radius = tdroid->inst->def->sphereScale * tdroid->scale;
        tdroid->yaw = 0.0f;
        tdroid->pitch = 0.0f;
        tdroid->farTicks = 0;
        tdroid->turnSoundOn = 0;
        tdroid->treadSoundOn = 0;
        ovl0_func_800de048(&tdroid->ai, 0, arg0, ovl0_func_800c7990, NULL);
        pathName = (u8 *)((u32)a->path_off + (u32)a);
        if (*pathName != '-') {
            ovl0_func_800eb004(tdroid->ai, func_8003eed8(pathName),
                               ((TankDroidActor *)((u32)(D_801288b4 * 4) + (u32)tdroid->actor))->spline_speed[0],
                               0.0f, 0.0f, 0.0f, 0.0f);
            ovl0_func_800eb67c(tdroid->ai, 7, 0);
            tdroid->treadSoundOn = 1;
            func_800866c0(&tdroid->treadSound, &tdroid->body.pos, &tdroid->body.vel, 12.0f, 0.5f, 0xF, 0x3A, 1, 0x78, 0);
        }
        break;
    }
    case 2:
        if (tdroid->turnSoundOn == 1) {
            tdroid->turnSoundOn = 0;
            func_800868bc(&tdroid->turnSound);
        }
        if (tdroid->treadSoundOn == 1) {
            tdroid->treadSoundOn = 0;
            func_800868bc(&tdroid->treadSound);
        }
        ovl0_func_800e3968(tdroid->ai, ovl0_func_800e3bd8(tdroid->ai) <= 0, tdroid->actor, 0, tdroid->actor->destroyed);
        ovl0_func_800de144(&tdroid->ai);
        func_8004f000(tdroid->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        update_timers(tdroid, dt * 4.0f);
        switch (tdroid->state) {
        case 0:
            tdroid->state = 1;
        case 1:
            ovl0_func_8009b9b0(tdroid, dt, tdroid->actor->zones);
            ovl0_func_800eb59c(tdroid->ai, dt);
            if (ovl0_func_800e18a0(tdroid->ai, tdroid->actor->targetMode1, tdroid->actor->targetMode2, dt) != 0) {
                tdroid->state = 1;
            }
            ovl0_func_800c7cfc(tdroid, dt);
            update_follow(tdroid, dt);
            break;
        case 2: {
            s32 count = (s16)(func_80003b60() % 2) + 3;
            s32 i;
            for (i = 0; i < count; i++) {
                Vec3f p;
                Vec3f v;
                f32 spin;
                f32 life;
                f32 scale;
                func_80066b2c(&p, &v, tdroid->radius * 0.5f, 0x5A, 0, 0);
                p.x += tdroid->body.pos.x;
                p.y += tdroid->body.pos.y;
                p.z += tdroid->body.pos.z;
                func_80066e00(&v, 3.0f, 4.0f);
                spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 27.0);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 91.42857f)) + 0.6f);
                scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                func_80066e84(&p, &v, spin, life, scale);
            }
            func_80068250(&tdroid->body.pos, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
            func_80061124(tdroid, tdroid->scale * 8.0f, tdroid->scale * 10.0f, 0xC);
            func_80058ba0(&tdroid->body.pos, tdroid->radius * 5.0f);
            func_80056438(&tdroid->body.pos);
            func_800864bc(0, &tdroid->body.pos, &tdroid->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            func_80036144(arg0->id);
            return 1;
        }
        default:
            break;
        }
        if (func_8003f0d0(tdroid) != 0) {
            tdroid->farTicks = 0;
        } else {
            tdroid->farTicks++;
            if (tdroid->farTicks > 0x14) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        ovl0_func_800de180(tdroid->ai);
        break;
    }
    case 4: {
        Mat3x4 *nm;
        NodeInfo *info;

        nm = &tdroid->tnode_Guns->mat;
        info = tdroid->turretInfo;
        node_mtx_begin(nm, info);
        func_80017f78(nm, tdroid->yaw);
        node_mtx_end(nm, info);

        nm = &tdroid->tnode_Barrels->mat;
        info = tdroid->barrelInfo;
        node_mtx_begin(nm, info);
        func_80017e4c(nm, 0.0f, 0.0f, -tdroid->recoil * 1.2f);
        func_80017edc(nm, tdroid->pitch);
        node_mtx_end(nm, info);

        if (tdroid->turnSoundOn != 0) {
            sndUpdateEmitter(&tdroid->turnSound, &tdroid->body.pos, &tdroid->body.vel, 0x64);
        }
        func_800513b0(&tdroid->inst->mat, tdroid, tdroid->scale);
        func_8004f4f0(*(s32 *)arg2, tdroid->inst, tdroid, tdroid->radius);
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (ovl0_func_800e3bd8(tdroid->ai) > 0) {
            func_8006ad68(hit);
            func_800864bc(0, &tdroid->body.pos, &tdroid->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
            if (ovl0_func_800e4368(tdroid->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(tdroid->ai, hit->damage) <= 0) {
                tdroid->state = 2;
                func_80035ba0(tdroid->objNode, arg0);
                func_80035ba0(tdroid->targetNode, arg0);
                func_80035ba0(tdroid->sideNode, arg0);
                if (tdroid->radarNode != 0xFFFF) {
                    func_80035ba0(tdroid->radarNode, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(tdroid->actor->destroyed[2], tdroid->actor->destroyed[3], tdroid->actor->destroyed[0],
                              tdroid->actor->destroyed[1], tdroid->actor->destroyed[4], tdroid->actor->destroyed[5]);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4510(tdroid->ai);
                ovl0_func_800e4590(arg0);
                if (tdroid->turnSoundOn == 1) {
                    tdroid->turnSoundOn = 0;
                    func_800868bc(&tdroid->turnSound);
                }
                if (tdroid->treadSoundOn == 1) {
                    tdroid->treadSoundOn = 0;
                    func_800868bc(&tdroid->treadSound);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 9: {
        NoteMsg *note = (NoteMsg *)arg2;
        switch (note->kind) {
        case 1:
            ovl0_func_800eb640(tdroid->ai, note->f0, note->f9, note->fA, note->f8, note->f4);
            break;
        case 2:
            break;
        case 3:
            break;
        case 8:
            if (ovl0_func_800e3bd8(tdroid->ai) > 0) {
                func_80035ba0(tdroid->targetNode, arg0);
                tdroid->targetNode = func_80035a54(D_8012a130[(note->f0 == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(tdroid->sideNode, arg0);
                tdroid->sideNode = func_80035a54(D_8012a130[(note->f0 == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (tdroid->radarNode != 0xFFFF) {
                    func_80035ba0(tdroid->radarNode, arg0);
                    if (tdroid->actor->in_radar != 0) {
                        tdroid->radarNode = func_80035a54(D_8012a130[(note->f0 == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                ovl0_func_800e431c(tdroid->ai, note->f0);
            }
            break;
        default:
            break;
        }
        break;
    }
    case 7:
        ovl0_func_800e1840(arg0, arg2);
        break;
    default:
        break;
    }
    return 1;
}
