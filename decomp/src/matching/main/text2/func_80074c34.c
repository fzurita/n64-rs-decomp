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
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;

typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody;

typedef struct {
    f32 m[9];
    Vec3 t;
} Mat34;

typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Mat34 local;
} ModelInst;

typedef struct {
    u8 pad0[0x1C];
    Mat34 local;
} ModelNode;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 offset;
} NodeInfo;

typedef struct {
    void *names[3];
    f32 f0C[11];
    f32 recoilDist;
} DevKindInfo;

typedef struct {
    u8 pad0[0x64];
    s32 evt0;
    s32 evt1;
    s32 evt2;
    s32 evt3;
    s32 evt4;
    s32 evt5;
    s32 targetMode1;
    s32 targetMode2;
} DevTurretActor;

typedef struct {
    DevTurretActor *actor;
    ObjBody body;
    f32 scale;
    u16 owner;
    s16 kind;
} DevTurretInit;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    DevTurretActor *actor;
    void *ai;
    ModelNode *node[3];
    NodeInfo *nodeInfo[3];
    Mat34 onHull;
    f32 scale;
    f32 radius;
    f32 yaw;
    f32 pitch;
    u32 pad94;
    f32 recoilTimer;
    f32 recoil;
    u32 padA0;
    s16 kind;
    u16 hull;
    u16 objNode;
    u16 groupNode;
    s16 dying;
    u16 padAE;
    f32 explosionTimer;
    s16 explosionsLeft;
    u16 padB6;
} WdevGunVars;

typedef struct {
    void *pad0;
    WdevGunVars *data;
    ObjFrame *frame;
    ModelInst *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;

typedef struct {
    void *view;
} DrawMsg;

typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    void *pos;
} HitMsg;

typedef struct {
    u16 id;
    s16 what;
    u8 pad4[0x14];
    u8 kind;
    u8 pad19[0x3];
} ActorNote;

extern f64 fabs(f64);
extern s16 func_80003b60(void);
extern void func_80013c14(Mat34 *, Mat34 *, Mat34 *);
extern void func_80013e38(Mat34 *, Vec3 *, Vec3 *);
extern void func_8001700c(Mat34 *, Mat34 *);
extern void func_80017e0c(Mat34 *);
extern void func_80017e4c(Mat34 *, f32, f32, f32);
extern void func_80017e80(Mat34 *, f32, f32, f32);
extern void func_80017edc(Mat34 *, f32);
extern void func_80017f78(Mat34 *, f32);
extern void func_80018128(Mat34 *, f32);
extern void func_80018768(Mat34 *, f32 *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern ObjBody *func_8003752c(u16);
extern ModelInst *func_8004e714(void *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(void *, ModelInst *, ObjFrame *, f32);
extern ModelNode *func_80050c98(ModelInst *, void *, NodeInfo **);
extern void func_800513b0(Mat34 *, ObjFrame *, f32);
extern void func_80051578(ObjFrame *, Mat34 *);
extern void func_80058b64(Vec3 *);
extern void func_80058ba0(Vec3 *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_8006ad68(HitMsg *);
extern void func_80070df0(void);
extern void func_800718d4(WdevGunVars *, f32);
extern void func_800864bc(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800de048(void **, s32, GameObj *, void (*)(void), s32);
extern void func_800de144(void **);
extern void func_800de180(void *);
extern void func_800e1840(GameObj *, void *);
extern void func_800e18a0(void *, s32, s32, f32);
extern u8 func_800e217c(void *);
extern u8 func_800e226c(void *);
extern s32 func_800e3bd8(void *);
extern s32 func_800e3c0c(void *, s32);
extern void func_800e4510(void *);
extern void func_800e4590(GameObj *);
extern void func_800e4824(void *, f32, f32, s32);

extern u8 D_800347d8[];
extern u8 D_800347dc[];
extern u8 D_800347e0[];
extern u8 D_800347e4[];
extern u8 D_800347e8[];
extern DevKindInfo D_80093f9c[];
extern u16 D_8012a130[];

static __inline__ void Devastator_UpdateTimers(WdevGunVars *wgun, f32 step) {
    if (wgun->recoilTimer < 1.0f) {
        wgun->recoilTimer += step;
        if (wgun->recoilTimer > 1.0f) {
            wgun->recoilTimer = 1.0f;
            wgun->recoil = 0.0f;
        } else if (wgun->recoilTimer < 0.2f) {
            wgun->recoil = wgun->recoilTimer * 5.0f;
        } else {
            wgun->recoil = 1.0f - (wgun->recoilTimer - 0.2f) * 1.25f;
        }
    }
}

static __inline__ s32 Devastator_UpdateFollowLeader(WdevGunVars *wgun) {
    s32 res = 0;
    if (func_800e217c(wgun->ai) == 1) {
        ObjBody saved = wgun->body;
        Mat34 rot;
        func_80018128(&rot, wgun->pitch);
        func_80017f78(&rot, wgun->yaw);
        func_80013e38(&rot, &saved.frame.fwd, &wgun->body.frame.fwd);
        func_80013e38(&rot, &saved.frame.up, &wgun->body.frame.up);
        if (func_800e226c(wgun->ai) == 1) {
            res = 1;
        }
        wgun->body = saved;
    }
    return res;
}

static __inline__ void Obj_NodeMatrixBegin(Mat34 *m, NodeInfo *info) {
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

static __inline__ void Obj_NodeMatrixEnd(Mat34 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        func_80017e4c(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        func_80017e4c(m, info->offset.x, info->offset.y, info->offset.z);
    } else if (info->flags & 1) {
        func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 func_80074c34(GameObj *obj, u16 msg, void *data) {
    WdevGunVars *wgun = obj->data;
    switch (msg) {
    case 1: {
        DevTurretInit *init = (DevTurretInit *)data;
        void *modelName = NULL;
        ObjBody *hull;
        Mat34 hullM;
        Mat34 inv2;
        Vec3 d;
        ObjBody rel;
        wgun->actor = init->actor;
        switch (init->kind) {
        case 0:
            modelName = D_800347d8;
            break;
        case 1:
            modelName = D_800347dc;
            break;
        case 2:
            modelName = D_800347e0;
            break;
        case 3:
            modelName = D_800347e4;
            break;
        case 4:
            modelName = D_800347e8;
            break;
        }
        wgun->inst = func_8004e714(modelName);
        wgun->kind = init->kind;
        wgun->body = init->body;
        wgun->body.vel.x = wgun->body.vel.y = wgun->body.vel.z = 0.0f;
        wgun->scale = (1.0f / wgun->inst->def->radius) * init->scale;
        func_800513b0(&wgun->inst->local, &wgun->body.frame, wgun->scale);
        obj->frame = &wgun->body.frame;
        obj->inst = wgun->inst;
        wgun->objNode = func_80035a54(D_8012a130[14], obj);
        wgun->groupNode = func_80035a54(D_8012a130[6], obj);
        wgun->node[0] = func_80050c98(wgun->inst, D_80093f9c[wgun->kind].names[0], &wgun->nodeInfo[0]);
        wgun->node[1] = func_80050c98(wgun->inst, D_80093f9c[wgun->kind].names[1], &wgun->nodeInfo[1]);
        wgun->node[2] = func_80050c98(wgun->inst, D_80093f9c[wgun->kind].names[2], &wgun->nodeInfo[2]);
        wgun->yaw = 0.0f;
        wgun->pitch = 0.0f;
        wgun->radius = wgun->inst->def->sphereScale * wgun->scale;
        func_800de048(&wgun->ai, 0, obj, func_80070df0, 0);
        wgun->hull = init->owner;
        hull = func_8003752c(init->owner);
        func_800513b0(&hullM, &hull->frame, 1.0f);
        hullM.t.x = hullM.t.y = hullM.t.z = 0.0f;
        func_8001700c(&inv2, &hullM);
        d.x = wgun->body.frame.pos.x - hull->frame.pos.x;
        d.y = wgun->body.frame.pos.y - hull->frame.pos.y;
        d.z = wgun->body.frame.pos.z - hull->frame.pos.z;
        func_80013e38(&inv2, &d, &rel.frame.pos);
        func_80013e38(&inv2, &wgun->body.frame.fwd, &rel.frame.fwd);
        func_80013e38(&inv2, &wgun->body.frame.up, &rel.frame.up);
        func_800513b0(&wgun->onHull, &rel.frame, 1.0f);
        break;
    }
    case 2:
        func_800de144(&wgun->ai);
        func_8004f000(wgun->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        ObjBody *hull = func_8003752c(wgun->hull);
        Mat34 hullM;
        Mat34 world;
        func_800513b0(&hullM, &hull->frame, 1.0f);
        func_80013c14(&hullM, &wgun->onHull, &world);
        func_80051578(&wgun->body.frame, &world);
        wgun->body.vel = hull->vel;
        switch (wgun->dying) {
        case 0:
            Devastator_UpdateTimers(wgun, dt * 4.0f);
            func_800e18a0(wgun->ai, wgun->actor->targetMode1, wgun->actor->targetMode2, dt);
            func_800718d4(wgun, dt);
            if (Devastator_UpdateFollowLeader(wgun) == 1) {
                func_800e4824(wgun->ai, dt, 0.0f, 0);
            }
            break;
        case 1:
            Devastator_UpdateTimers(wgun, dt * 4.0f);
            wgun->explosionTimer -= dt;
            if (wgun->explosionTimer <= 0.0f) {
                wgun->explosionsLeft--;
                if (wgun->explosionsLeft <= 0) {
                    func_80058ba0(&wgun->body.frame.pos, wgun->radius * 5.0f);
                    func_800864bc(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.6f, 0, 0x21, 0x7D, 0x50);
                    func_80036144(obj->id);
                    return 1;
                }
                wgun->explosionTimer = (f32)(func_80003b60() % 3) * 0.033333335f;
                func_800864bc(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.4f, 0, 0x29, 0x7E, 0x3C);
                {
                    Vec3 p;
                    p.x = wgun->body.frame.pos.x + ((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / (wgun->radius * 0.5f));
                    p.y = (f32)((f64)wgun->body.frame.pos.y - fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / (wgun->radius * 0.5f)))));
                    p.z = wgun->body.frame.pos.z + ((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / (wgun->radius * 0.5f));
                    func_80058b64(&p);
                }
            }
            break;
        }
        func_800de180(wgun->ai);
        break;
    }
    case 4: {
        DrawMsg *args = (DrawMsg *)data;
        Mat34 *m;
        NodeInfo *info;
        func_800513b0(&wgun->inst->local, &wgun->body.frame, wgun->scale);
        switch (wgun->kind) {
        default:
            m = &wgun->node[0]->local;
            info = wgun->nodeInfo[0];
            Obj_NodeMatrixBegin(m, info);
            func_80017f78(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[1]->local;
            info = wgun->nodeInfo[1];
            Obj_NodeMatrixBegin(m, info);
            func_80017edc(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[2]->local;
            info = wgun->nodeInfo[2];
            Obj_NodeMatrixBegin(m, info);
            func_80017e4c(m, 0.0f, 0.0f, wgun->recoil * D_80093f9c[wgun->kind].recoilDist);
            Obj_NodeMatrixEnd(m, info);
            break;
        case 4:
            m = &wgun->node[0]->local;
            info = wgun->nodeInfo[0];
            Obj_NodeMatrixBegin(m, info);
            func_80017f78(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[1]->local;
            info = wgun->nodeInfo[1];
            Obj_NodeMatrixBegin(m, info);
            func_80017edc(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[2]->local;
            info = wgun->nodeInfo[2];
            Obj_NodeMatrixBegin(m, info);
            func_80017edc(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            break;
        case 2:
            m = &wgun->node[1]->local;
            info = wgun->nodeInfo[1];
            Obj_NodeMatrixBegin(m, info);
            func_80017edc(m, wgun->pitch);
            func_80017f78(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[2]->local;
            info = wgun->nodeInfo[2];
            Obj_NodeMatrixBegin(m, info);
            func_80017e4c(m, 0.0f, 0.0f, wgun->recoil * D_80093f9c[wgun->kind].recoilDist);
            Obj_NodeMatrixEnd(m, info);
            break;
        }
        func_8004f4f0(args->view, wgun->inst, &wgun->body.frame, wgun->radius);
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)data;
        if (func_800e3bd8(wgun->ai) > 0) {
            func_8006ad68(hit);
            func_800864bc(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.4f, 0, 0x29, 0x7E, 0x3C);
            if (func_800e3c0c(wgun->ai, hit->damage) <= 0) {
                ActorNote note;
                wgun->dying = 1;
                wgun->explosionsLeft = 3;
                wgun->explosionTimer = 0.0f;
                func_80035ba0(wgun->objNode, obj);
                func_80035ba0(wgun->groupNode, obj);
                func_80035a54(D_8012a130[10], obj);
                func_8005a334(wgun->actor->evt2, wgun->actor->evt3, wgun->actor->evt0, wgun->actor->evt1, wgun->actor->evt4, wgun->actor->evt5);
                func_800e4510(wgun->ai);
                func_800e4590(obj);
                note.kind = 0xF;
                note.id = obj->id;
                note.what = 0;
                func_80035cac(wgun->hull, 9, &note);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 7:
        func_800e1840(obj, data);
        break;
    }
    return 1;
}
