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
} Matrix3x4;

typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Matrix3x4 local;
} ModelInst;

typedef struct {
    u8 pad0[0x1C];
    Matrix3x4 local;
} ModelNode;

typedef struct {
    u8 pad0[0x4C];
    u32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeInfo;

typedef struct {
    u16 baseType;
    u8 pad2[0xE];
    Vec3f pos;
    Vec3f euler;
    Vec3f scale;
    u8 pad34[0x38];
    s32 health[1];
    s32 destroyed_70;
    s32 destroyed_74;
    s32 destroyed_78;
    s32 destroyed_7C;
    s32 destroyed_80;
    s32 destroyed_84;
    s32 unk88;
    s32 side;
    s32 inRadarList;
    s32 targetMode1;
} TurretActor;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    ModelInst *inst;
    TurretActor *actor;
    void *ai;
    ModelNode *tnode_Body;
    ModelNode *tnode_Guns;
    ModelNode *tnode_Barrels;
    NodeInfo *turretInfo;
    NodeInfo *gunsInfo;
    NodeInfo *barrelsInfo;
    f32 scale;
    f32 radius;
    f32 yaw;
    f32 pitch;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 farTicks;
    s16 kind;
    s16 state;
    u8 pad74[8];
    f32 flash;
    f32 recoil;
    f32 blastTimer;
    s32 blastsLeft;
    u8 turnSound[0x44];
    u16 turnPitch;
    u8 turnSoundOn;
    u8 padD3;
} TurretVars;

typedef struct {
    u32 unk0;
    TurretVars *data;
    void *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} GameObj;

typedef struct {
    void *view;
} DrawMsgArgs;

typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    f32 *pos;
} ObjHitMsg;

typedef struct {
    s32 side;
    u8 pad4[0x14];
    u8 kind;
} ActorNote;

typedef struct {
    u16 pad0;
    u16 type;
} ActorQuery;

extern const char ovl0_D_80097a8c[];
extern const char ovl0_D_80097a98[];
extern const char ovl0_D_80097aa4[];
extern const char ovl0_D_80097ab0[];
extern s32 D_801288b4;
extern u16 D_8012a130[];
extern u8 D_8012a598[];
extern s32 D_80121740;

extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, void *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, NodeInfo **);
extern void func_800515d8(void *, f32, f32, f32);
extern void func_80017e0c(Matrix3x4 *);
extern void func_80017e4c(Matrix3x4 *, f32, f32, f32);
extern void func_80017e80(Matrix3x4 *, f32, f32, f32);
extern void func_80017edc(Matrix3x4 *, f32);
extern void func_80017f78(Matrix3x4 *, f32);
extern void func_80018014(Matrix3x4 *, f32);
extern void func_800180f0(Matrix3x4 *, f32, f32, f32);
extern void func_80018128(Matrix3x4 *, f32);
extern void func_80018768(Matrix3x4 *, f32 *);
extern void func_80013e38(Matrix3x4 *, Vec3f *, Vec3f *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern s32 func_8003f0d0(Vec3f *);
extern void ovl0_func_800de048(void **, s32, GameObj *, void *, void *);
extern void ovl0_func_800b9680(GameObj *);
extern void func_800de144(void **);
extern void func_800de180(void *);
extern void func_800e3968(void *, s32, TurretActor *, s32, s32 *);
extern s32 func_800e3bd8(void *);
extern s32 func_800e3c0c(void *, u16);
extern void ovl0_func_800e18a0(void *, s32, s32, f32);
extern u8 func_800e226c(void *);
extern void func_800e4824(void *, f32, s32, f32);
extern void func_800e4d4c(GameObj *);
extern void func_800e4510(void *);
extern void func_800e4590(GameObj *);
extern void func_800e431c(void *, s32);
extern void func_800e1840(GameObj *, void *);
extern void func_800ba238(TurretVars *, f32);
extern void func_800ba750(TurretVars *);
extern void func_800868bc(void *);
extern void func_80086958(void *, Vec3f *, Vec3f *, s32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern s32 func_80086458(void *);
extern void func_8008dd50(s32, u16);
extern s16 func_80003b60(void);
extern void func_80058b64(Vec3f *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_80056438(Vec3f *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_8006ad68(void *);
extern void func_80068250(Vec3f *, u16, f32, f32, f32, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern f64 fabs(f64);

static __inline__ void node_mtx_begin(Matrix3x4 *m, NodeInfo *info) {
    func_80017e0c(m);
    if (info->flags & 1) {
        func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        func_80018768(m, info->rot);
    }
}

static __inline__ void node_mtx_end(Matrix3x4 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 ovl0_func_800ba850(GameObj *obj, s16 msg, void *data) {
    TurretVars *turret = obj->data;

    switch ((u16)msg) {
    case 1: {
        TurretActor *a = (TurretActor *)data;
        s16 type;
        s32 health;
        const char *modelName;

        switch (a->baseType) {
        case 0x0D:
        default:
            type = 0;
            break;
        case 0x1E:
            type = 1;
            break;
        case 0x28:
            type = 2;
            break;
        case 0x41:
            type = 3;
            break;
        case 0x42:
            type = 4;
            break;
        }
        turret->actor = a;
        health = *(s32 *)((u32)(D_801288b4 << 2) + (u32)a + 0x6C);
        switch (type) {
        default:
            modelName = health > 0 ? "i_gtu_hi" : ovl0_D_80097ab0;
            break;
        case 1:
            modelName = health > 0 ? "i_mtu_hi" : ovl0_D_80097ab0;
            break;
        case 2:
            modelName = health > 0 ? "megaturret" : ovl0_D_80097a8c;
            break;
        case 3:
            modelName = health > 0 ? "r_tur_hi" : ovl0_D_80097a98;
            break;
        case 4:
            modelName = health > 0 ? "b_ttu_hi" : ovl0_D_80097aa4;
            break;
        }
        turret->inst = func_8004e714(modelName);
        turret->pos.x = a->pos.x;
        turret->pos.y = a->pos.y;
        turret->pos.z = a->pos.z;
        func_800515d8(turret, a->euler.x, a->euler.y, a->euler.z);
        turret->vel.x = turret->vel.y = turret->vel.z = 0.0f;
        turret->scale = (1.0f / turret->inst->def->radius) * a->scale.x;
        func_800180f0(&turret->inst->local, a->scale.x, a->scale.y, a->scale.z);
        func_80017edc(&turret->inst->local, a->euler.x);
        func_80017f78(&turret->inst->local, a->euler.y);
        func_80018014(&turret->inst->local, a->euler.z);
        func_80017e4c(&turret->inst->local, turret->pos.x, turret->pos.y, turret->pos.z);
        obj->frame = turret;
        obj->inst = turret->inst;
        if (health > 0) {
            const char *bodyName;
            const char *gunsName;
            const char *barrelName;

            turret->objNode = func_80035a54(D_8012a130[14], obj);
            turret->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 23 : 22], obj);
            if (type == 0 || type > 2) {
                bodyName = "top_tran";
                gunsName = "barrel_t";
                barrelName = "rohr_tra";
            } else {
                bodyName = "top_tran";
                gunsName = "barrel_t";
                barrelName = "barrels";
            }
            turret->tnode_Body = func_80050c98(turret->inst, bodyName, &turret->turretInfo);
            turret->tnode_Guns = func_80050c98(turret->inst, gunsName, &turret->gunsInfo);
            turret->tnode_Barrels = func_80050c98(turret->inst, barrelName, &turret->barrelsInfo);
            turret->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 6 : 8], obj);
            if (a->inRadarList != 0) {
                turret->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 13 : 12], obj);
            } else {
                turret->radarNode = 0xFFFF;
            }
        } else {
            func_80035a54(D_8012a130[10], obj);
        }
        turret->radius = turret->inst->def->sphereScale * turret->scale;
        turret->kind = type;
        ovl0_func_800de048(&turret->ai, 0, obj, (void *)ovl0_func_800b9680, NULL);
        turret->yaw = 0.0f;
        turret->pitch = 0.0f;
        turret->farTicks = 0;
        turret->turnSoundOn = 0;
        break;
    }
    case 2:
        if (turret->turnSoundOn == 1) {
            turret->turnSoundOn = 0;
            func_800868bc(turret->turnSound);
        }
        func_800e3968(turret->ai, 0, turret->actor, 0, &turret->actor->destroyed_70);
        func_800de144(&turret->ai);
        func_8004f000(turret->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        turret->blastTimer -= dt;
        switch (turret->state) {
        case 0:
            ovl0_func_800e18a0(turret->ai, turret->actor->targetMode1, 6, 10.0f);
            turret->state = 1;
            break;
        case 1: {
            s32 scriptIndex = 0;
            switch (turret->kind) {
            case 0:
                scriptIndex = 0;
                break;
            case 1:
                scriptIndex = 1;
                break;
            case 2:
                scriptIndex = 2;
                break;
            case 3:
                scriptIndex = 4;
                break;
            case 4:
                scriptIndex = 5;
                break;
            }
            if (D_8012a598[scriptIndex] == 1) {
                Vec3f saved;
                Matrix3x4 m;
                u8 inRange;

                ovl0_func_800e18a0(turret->ai, turret->actor->targetMode1, 6, dt);
                turret->state = 1;
                func_800ba238(turret, dt);
                saved = turret->fwd;
                func_80018128(&m, turret->pitch);
                func_80017f78(&m, turret->yaw + 180.0f);
                func_80013e38(&m, &saved, &turret->fwd);
                inRange = func_800e226c(turret->ai);
                turret->fwd = saved;
                if (inRange != 0) {
                    func_800e4824(turret->ai, dt, 0, 0.0f);
                }
            }
            break;
        }
        case 2:
            turret->blastTimer -= dt;
            if ((f64)turret->blastTimer <= 0.0) {
                Vec3f pos;
                turret->blastTimer = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 800.0f)) + (f64)0.1f);
                pos.x = turret->pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 400.0f) * 4.0f;
                pos.y = (f32)((f64)turret->pos.y - fabs((f64)((((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) * 4.0f)));
                pos.z = turret->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 400.0f) * 4.0f;
                func_80058b64(&pos);
                func_800864bc(0, &turret->pos, &turret->vel, 24.0f, 0.5f, 0, 0x29, 0x7F, 0x50);
                turret->blastsLeft--;
                if (turret->blastsLeft <= 0) {
                    s32 count;
                    s32 i;
                    func_80058ba0(&turret->pos, turret->radius * 3.0f);
                    func_80056438(&turret->pos);
                    func_800864bc(0, &turret->pos, &turret->vel, 25.0f, 0.8f, 0, 0x25, 0x7F, 0x5A);
                    turret->state = 3;
                    func_800ba750(turret);
                    obj->inst = NULL;
                    func_80035ba0(turret->objNode, obj);
                    if (turret->kind != 2) {
                        count = (s16)(func_80003b60() % 4) + 3;
                    } else {
                        count = (s16)(func_80003b60() % 3) + 5;
                    }
                    for (i = 0; i < count; i++) {
                        Vec3f p, v;
                        func_80066b2c(&p, &v, turret->radius * 0.5f, 0x3C, 0, 0);
                        p.x += turret->pos.x;
                        p.y += turret->pos.y;
                        p.z += turret->pos.z;
                        func_80066e00(&v, 3.0f, 4.0f);
                        if (turret->kind != 2) {
                            f32 spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                            f32 life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.66666793823242f)) + 2.0);
                            f32 scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.3333282470703f)) + (f64)0.3f);
                            func_80066e84(&p, &v, spin, life, scale);
                        } else {
                            f32 spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 8.0f)) + 18.0);
                            f32 life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f)) + 3.0);
                            f32 scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 0.5);
                            func_80066e84(&p, &v, spin, life, scale);
                        }
                    }
                }
            }
            break;
        }
        if (turret->kind != 1) {
            f32 step = dt * 4.0f;
            if (turret->flash < 1.0f) {
                turret->flash += step;
                if (turret->flash > 1.0f) {
                    turret->flash = 1.0f;
                    turret->recoil = 0.0f;
                } else if (turret->flash < 0.2f) {
                    turret->recoil = turret->flash * 5.0f;
                } else {
                    turret->recoil = 1.0f - (turret->flash - 0.2f) * 1.25f;
                }
            }
        }
        if (func_8003f0d0(&turret->pos) != 0) {
            turret->farTicks = 0;
        } else {
            turret->farTicks++;
            if (turret->farTicks > 20) {
                func_80036144(obj->id);
                return 1;
            }
        }
        func_800de180(turret->ai);
        break;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (turret->state != 3) {
            Matrix3x4 *m;
            NodeInfo *info;

            m = &turret->tnode_Body->local;
            info = turret->turretInfo;
            node_mtx_begin(m, info);
            func_80017f78(m, turret->yaw);
            node_mtx_end(m, info);

            m = &turret->tnode_Guns->local;
            info = turret->gunsInfo;
            node_mtx_begin(m, info);
            func_80017edc(m, turret->pitch);
            node_mtx_end(m, info);

            m = &turret->tnode_Barrels->local;
            info = turret->barrelsInfo;
            node_mtx_begin(m, info);
            func_80017e4c(m, 0.0f, 0.0f, turret->recoil * 4.0f);
            node_mtx_end(m, info);
        }
        if (turret->turnSoundOn != 0) {
            func_80086958(turret->turnSound, &turret->pos, &turret->vel, 100);
            func_8008dd50(func_80086458(turret->turnSound), turret->turnPitch);
        }
        func_8004f4f0(args->view, turret->inst, turret, turret->radius);
        break;
    }
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (func_800e3bd8(turret->ai) > 0) {
            func_8006ad68(hit);
            func_800864bc(0, &turret->pos, &turret->vel, 24.0f, 0.5f, 0, 0x29, 0x7F, 0x50);
            if (func_800e3c0c(turret->ai, hit->damage) <= 0) {
                if (turret->turnSoundOn == 1) {
                    turret->turnSoundOn = 0;
                    func_800868bc(turret->turnSound);
                }
                turret->state = 2;
                turret->blastTimer = 0.0f;
                turret->blastsLeft = (s16)(func_80003b60() % 3) + 3;
                if (D_80121740 != 0x11) {
                    func_80068250(&turret->pos, 0xFFFF, 1.6f, 0.7f, 1.2f, 1.5f);
                }
                func_80035ba0(turret->targetNode, obj);
                func_80035ba0(turret->sideNode, obj);
                if (turret->radarNode != 0xFFFF) {
                    func_80035ba0(turret->radarNode, obj);
                }
                func_80035a54(D_8012a130[10], obj);
                func_8005a334(turret->actor->destroyed_78, turret->actor->destroyed_7C,
                              turret->actor->destroyed_70, turret->actor->destroyed_74,
                              turret->actor->destroyed_80, turret->actor->destroyed_84);
                func_800e4d4c(obj);
                func_800e4510(turret->ai);
                func_800e4590(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 9: {
        ActorNote *note = (ActorNote *)data;
        if (note->kind == 8 && func_800e3bd8(turret->ai) > 0) {
            func_80035ba0(turret->targetNode, obj);
            turret->targetNode = func_80035a54(D_8012a130[note->side == 1 ? 23 : 22], obj);
            func_80035ba0(turret->sideNode, obj);
            turret->sideNode = func_80035a54(D_8012a130[note->side == 1 ? 7 : 9], obj);
            if (turret->radarNode != 0xFFFF) {
                func_80035ba0(turret->radarNode, obj);
                if (turret->actor->inRadarList != 0) {
                    turret->radarNode = func_80035a54(D_8012a130[note->side == 1 ? 13 : 12], obj);
                }
            }
            func_800e431c(turret->ai, note->side);
        }
        func_800e1840(obj, data);
        break;
    }
    case 7:
        func_800e1840(obj, data);
        break;
    case 11:
        ((ActorQuery *)data)->type = turret->actor->baseType;
        return 1;
    }
    return 1;
}
