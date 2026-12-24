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
    u8 pad0[0x112];
    u8 moveMode;
} AiSys;

typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x3C];
    s32 evt0;
    s32 evt1;
    s32 evt2;
    s32 evt3;
    s32 evt4;
    s32 evt5;
    s32 removeWhenFar;
    s32 pathName;
    f32 moveSpeed;
    f32 pathLiftDist;
    f32 pathLiftRoll;
    s32 pathStart;
    f32 path_a0;
    f32 spinAmp;
    u8 padA8[0xC];
    s32 side;
    s32 inRadarList;
    u8 padBC[0x4];
    s32 genEvt0;
    s32 genEvt1;
    s32 genEvt2;
    s32 genEvt3;
    s32 genEvt4;
    s32 genEvt5;
} DevActor;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    DevActor *actor;
    AiSys *ai;
    f32 radius;
    f32 scale;
    f32 scaleY;
    u8 pad48[0x4];
    u16 objNode;
    u16 sideNode;
    u16 groupNode;
    u16 radarNode;
    f32 spinPhase;
    f32 spinRate;
    u8 pad5C[0x7D];
    u8 breaksUp;
    u8 padDA[0x2];
    f32 vacDotMin;
    f32 vacMaxDist;
    f32 vacStrength;
    s32 sectionHealth[4];
    u8 shielded;
    u8 sectionsGone;
    u16 numGone;
    u16 vortexIds[4];
    u16 oldVortex[4];
    u16 shieldGlow[4];
    u16 section[4];
    u16 piece[4];
    s32 farTicks;
    u8 engineSound[0x44];
    u8 vacuumSound[0x44];
    u8 engineSoundOn;
    u8 vacuumSoundOn;
    s16 state;
    s16 numChildren;
    u16 turrets[0x20];
    u16 generatorId;
    ObjBody flown;
    u8 pad228[0x94];
    u8 glowsType;
    u8 glowsRest[0x37];
} DevVars;

typedef struct {
    void *pad0;
    DevVars *data;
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
    u8 pad0[0x24];
    u8 *partName;
} WorldHit;

typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    WorldHit *pos;
} HitMsg;

typedef struct {
    u16 id;
    s16 what;
    f32 f4;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 padB[0xD];
    u8 kind;
    u8 pad19[0x3];
} ActorNote;

typedef struct {
    f32 waitTime;
    s32 count;
    u8 counter;
    u8 flag;
    u8 flagValue;
    u8 padB[0xD];
    u8 kind;
    u8 pad19[0x3];
} WaitNote;

typedef struct {
    u16 objId;
    u16 pad2;
    Vec3 pos;
} LandedMsg;

extern f64 fabs(f64);
extern void *func_800020c0(s32, s32);
extern s16 func_80003b60(void);
extern void func_80013e38(Mat34 *, Vec3 *, Vec3 *);
extern void func_80017e4c(Mat34 *, f32, f32, f32);
extern void func_80017edc(Mat34 *, f32);
extern void func_80017f78(Mat34 *, f32);
extern void func_80018014(Mat34 *, f32);
extern void func_800180f0(Mat34 *, f32, f32, f32);
extern f32 func_800188d0(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern f32 func_8002b2e0(f32);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern ObjFrame *func_8003752c(u16);
extern void *func_8003eed8(u8 *);
extern s32 func_8003f0d0(Vec3 *);
extern void func_8004c47c(void *, s32, s32, f32, s32);
extern ModelInst *func_8004e714(void *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(void *, ModelInst *, ObjFrame *, f32);
extern void func_8004fbc4(ModelInst *, void *, s32, ObjFrame *, s32, s32);
extern void *func_80050c98(ModelInst *, u8 *, s32);
extern void func_800513b0(Mat34 *, ObjFrame *, f32);
extern void func_80051484(Mat34 *, ObjFrame *, Vec3 *);
extern void func_800515d8(ObjFrame *, f32, f32, f32);
extern void func_80056438(Vec3 *);
extern void func_80058ba0(Vec3 *, f32);
extern void func_80058c38(Vec3 *, f32, f32, void *);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_8005f6bc(ModelInst *, Vec3 *);
extern Vec3 *func_80061320(s32);
extern void func_80065e08(void *, ModelInst *);
extern void func_80066428(void *, ModelInst *, void *);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_80067184(s32, Vec3 *, s32, void *, f32, f32, f32, f32);
extern void func_800675f8(void *, ModelInst *);
extern void func_800676e0(void *, ModelInst *, f32);
extern void func_8006ad68(HitMsg *);
extern void func_8006c2b4(WorldHit *, s32, Vec3 *, f32);
extern void func_8006e510(void *, Mat34 *);
extern void func_8006e5e4(f32 *);
extern u16 func_8006e718(f32 *, GameObj *, u8 *);
extern void func_80071d0c(DevVars *);
extern void func_80071fc0(DevVars *, s32);
extern void func_8007236c(DevVars *, f32);
extern void func_80072ca4(DevVars *, f32);
extern void func_80072eb0(DevVars *, f32);
extern void func_80073360(DevVars *);
extern void func_80076c7c(void);
extern void func_800864bc(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, s32);
extern void func_8009b9b0(ObjBody *, f32, void *);
extern void func_800a577c(s32, Vec3 *);
extern void func_800de048(AiSys **, s32, GameObj *, void (*)(void), s32);
extern void func_800de144(AiSys **);
extern void func_800de180(AiSys *);
extern void func_800e1840(GameObj *, void *);
extern void func_800e3968(AiSys *, s32, DevActor *, s32, s32 *);
extern s32 func_800e3bd8(AiSys *);
extern void func_800e4590(GameObj *);
extern void func_800e4d4c(GameObj *);
extern void func_800eb004(AiSys *, void *, f32, s32, f32, f32, s32);
extern void func_800eb37c(AiSys *, f32);
extern void func_800eb59c(AiSys *, f32);
extern void func_800eb640(AiSys *, f32, u8, u8, s32, s32);
extern void func_800eb67c(AiSys *, s32, s32);

extern u8 D_80034518[];
extern u8 D_800346d0[];
extern u8 D_800346dc[];
extern u16 D_8012a130[];
extern u8 D_8012b520;

static __inline__ void Devastator_UpdateSpin(DevVars *wdev, f32 dt) {
    Mat34 m;
    Vec3 in;
    Vec3 out;
    wdev->spinPhase += dt * wdev->spinRate;
    if (wdev->spinPhase > 1.0f) {
        wdev->spinPhase -= 2.0f;
    }
    func_800513b0(&m, &wdev->body.frame, 1.0f);
    m.t.z = 0.0f;
    m.t.y = 0.0f;
    m.t.x = 0.0f;
    in.z = 0.0f;
    in.x = 0.0f;
    in.y = func_8002b2e0(wdev->spinPhase * 3.1415927f) * wdev->actor->spinAmp * 0.25f;
    func_80013e38(&m, &in, &out);
    wdev->body.frame.pos.x += out.x;
    wdev->body.frame.pos.y += out.y;
    wdev->body.frame.pos.z += out.z;
}

static __inline__ void Devastator_UpdateVacuumPull(DevVars *wdev) {
    ObjBody vent;
    Vec3 diff;
    Vec3 *playerPos;
    f32 dist;
    func_8004fbc4(wdev->inst, D_80034518, 0, &vent.frame, 0, 0);
    playerPos = func_80061320(0);
    diff.x = playerPos->x - vent.frame.pos.x;
    diff.y = playerPos->y - vent.frame.pos.y;
    diff.z = playerPos->z - vent.frame.pos.z;
    dist = func_800188d0(&diff);
    if (func_80018960(&vent.frame.fwd, &diff) > wdev->vacDotMin) {
        if (dist < wdev->vacMaxDist) {
            dist = wdev->vacMaxDist - dist;
            dist *= wdev->vacStrength;
            dist = dist * -dist;
            diff.x *= dist;
            diff.y *= dist;
            diff.z *= dist;
            func_800a577c(0, &diff);
        }
    }
}

static __inline__ void Devastator_SendFadeNote(GameObj *obj, DevVars *wdev) {
    ActorNote note;
    s32 i;
    note.kind = 0x10;
    note.id = obj->id;
    note.what = 0;
    for (i = 0; i < 4; i++) {
        if (wdev->vortexIds[i] != 0xFFFF) {
            func_80035cac(wdev->vortexIds[i], 9, &note);
            wdev->vortexIds[i] = 0xFFFF;
        }
    }
}

static __inline__ void Devastator_UpdateLanded(DevVars *wdev, f32 dt) {
    Vec3 scale;
    func_80072eb0(wdev, dt);
    scale.x = scale.z = wdev->scale;
    scale.y = wdev->scaleY;
    func_80051484(&wdev->inst->local, &wdev->body.frame, &scale);
}

s32 func_80073a80(GameObj *obj, u16 msg, void *data) {
    DevVars *wdev = obj->data;
    switch (msg) {
    case 1: {
        DevActor *a = (DevActor *)data;
        f32 inv;
        u8 *pathName;
        wdev = (DevVars *)func_800020c0(sizeof(DevVars), 0);
        obj->data = wdev;
        obj->flags |= 0x100;
        wdev->actor = a;
        wdev->inst = func_8004e714(D_800346d0);
        if (D_8012b520 == 0) {
            D_8012b520 = 1;
            func_8004c47c(D_800346dc, 0x80, 0x10, 10.0f, 1);
            func_8004c47c(D_800346dc, 0x90, 0x10, 25.0f, 1);
            func_8004c47c(D_800346dc, 0xA0, 0x10, 25.0f, 1);
            func_8004c47c(D_800346dc, 0xB0, 0x10, 25.0f, 1);
        }
        wdev->body.frame.pos.x = a->pos.x;
        wdev->body.frame.pos.y = a->pos.y;
        wdev->body.frame.pos.z = a->pos.z;
        func_800515d8(&wdev->body.frame, a->euler.x, a->euler.y, a->euler.z);
        wdev->body.vel.x = wdev->body.vel.y = wdev->body.vel.z = 0.0f;
        inv = 1.0f / wdev->inst->def->radius;
        wdev->scale = inv * a->scale.x;
        func_800180f0(&wdev->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&wdev->inst->local, a->euler.x);
        func_80017f78(&wdev->inst->local, a->euler.y);
        func_80018014(&wdev->inst->local, a->euler.z);
        func_80017e4c(&wdev->inst->local, wdev->body.frame.pos.x, wdev->body.frame.pos.y, wdev->body.frame.pos.z);
        obj->frame = &wdev->body.frame;
        obj->inst = wdev->inst;
        wdev->objNode = func_80035a54(D_8012a130[14], obj);
        wdev->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? 25 : 24], obj);
        wdev->groupNode = func_80035a54(D_8012a130[5], obj);
        if (a->inRadarList != 0) {
            wdev->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? 13 : 12], obj);
        } else {
            wdev->radarNode = 0xFFFF;
        }
        wdev->radius = wdev->inst->def->sphereScale * wdev->scale;
        wdev->farTicks = 0;
        func_800de048(&wdev->ai, 0, obj, func_80076c7c, 0);
        func_80071d0c(wdev);
        func_80071fc0(wdev, 0);
        pathName = (u8 *)(a->pathName + (u32)a);
        if (*pathName != '-') {
            void *spline = func_8003eed8(pathName);
            func_800eb004(wdev->ai, spline, wdev->actor->moveSpeed, wdev->actor->pathStart, wdev->actor->pathLiftDist, wdev->actor->pathLiftRoll, 0);
            func_800eb37c(wdev->ai, wdev->actor->path_a0);
            func_800eb67c(wdev->ai, 4, 0);
        }
        wdev->engineSoundOn = 1;
        func_800866c0(&wdev->engineSound, &wdev->body.frame.pos, &wdev->body.vel, 34.0f, 0.8f, 7, 0x37, 1, 0x7F, 0x50);
        wdev->vacuumSoundOn = 1;
        func_800866c0(&wdev->vacuumSound, &wdev->body.frame.pos, &wdev->body.vel, 14.0f, 0.6f, 7, 0x13, 1, 0x78, 0x28);
        func_80065e08(&wdev->glowsType, wdev->inst);
        break;
    }
    case 2: {
        s32 i;
        for (i = 0; i < wdev->numChildren; i++) {
            if (wdev->turrets[i] != 0xFFFF) {
                func_80036144(wdev->turrets[i]);
            }
        }
        for (i = 0; i < 4; i++) {
            if (wdev->shieldGlow[i] != 0xFFFF) {
                func_80036144(wdev->shieldGlow[i]);
            }
            if (wdev->vortexIds[i] != 0xFFFF) {
                func_80036144(wdev->vortexIds[i]);
            }
        }
        if (wdev->generatorId != 0xFFFF) {
            func_80036144(wdev->generatorId);
        }
        if (wdev->engineSoundOn == 1) {
            func_800868bc(&wdev->engineSound);
        }
        if (wdev->vacuumSoundOn == 1) {
            func_800868bc(&wdev->vacuumSound);
        }
        func_800e3968(wdev->ai, func_800e3bd8(wdev->ai) <= 0, wdev->actor, 0, &wdev->actor->evt0);
        func_800de144(&wdev->ai);
        func_800675f8(&wdev->glowsType, wdev->inst);
        func_8004f000(wdev->inst);
        break;
    }
    case 3: {
        f32 dt = *(f32 *)data;
        switch (wdev->state) {
        case 0:
            wdev->state = 1;
        case 1:
            func_8009b9b0(&wdev->body, dt, wdev->actor->zones);
            func_800eb59c(wdev->ai, dt);
            if (wdev->ai->moveMode == 0) {
                func_800515d8(&wdev->body.frame, wdev->actor->euler.x, wdev->actor->euler.y, wdev->actor->euler.z);
            }
            wdev->flown = wdev->body;
            func_8007236c(wdev, dt);
            Devastator_UpdateSpin(wdev, dt);
            func_800513b0(&wdev->inst->local, &wdev->body.frame, wdev->scale);
            func_80073360(wdev);
            Devastator_UpdateVacuumPull(wdev);
            if (wdev->breaksUp != 0) {
                Devastator_SendFadeNote(obj, wdev);
                wdev->state = 2;
                if (wdev->vacuumSoundOn == 1) {
                    wdev->vacuumSoundOn = 0;
                    func_800868bc(&wdev->vacuumSound);
                }
                func_8005a334(wdev->actor->evt2, wdev->actor->evt3, wdev->actor->evt0, wdev->actor->evt1, wdev->actor->evt4, wdev->actor->evt5);
                func_80035ba0(wdev->sideNode, obj);
                wdev->sideNode = 0xFFFF;
                func_800e4590(obj);
                func_800e4d4c(obj);
            }
            break;
        case 2:
            func_8009b9b0(&wdev->body, dt, wdev->actor->zones);
            func_80072ca4(wdev, dt);
            func_8007236c(wdev, dt);
            func_800513b0(&wdev->inst->local, &wdev->body.frame, wdev->scale);
            break;
        case 3:
            Devastator_UpdateLanded(wdev, dt);
            break;
        case 4:
            func_80058ba0(&wdev->body.frame.pos, wdev->radius * 3.0f);
            func_800864bc(NULL, &wdev->body.frame.pos, &wdev->body.vel, 25.0f, 0.8f, 0, 0x22, 0x7F, 0x64);
            func_80036144(obj->id);
            return 1;
        default:
            break;
        }
        if (wdev->actor->removeWhenFar == 0 || func_8003f0d0(&wdev->body.frame.pos) != 0) {
            wdev->farTicks = 0;
        } else {
            wdev->farTicks++;
            if (wdev->farTicks > 0x14) {
                func_80036144(obj->id);
                return 1;
            }
        }
        if (wdev->glowsType != 0xFF) {
            func_800676e0(&wdev->glowsType, wdev->inst, *(f32 *)data);
        }
        func_800de180(wdev->ai);
        break;
    }
    case 4: {
        DrawMsg *args = (DrawMsg *)data;
        ObjBody vent;
        Vec3 center;
        s32 i;
        if (func_8004f4f0(args->view, wdev->inst, &wdev->body.frame, wdev->radius) != 0 && wdev->glowsType != 0xFF) {
            func_80066428(&wdev->glowsType, wdev->inst, data);
        }
        if (wdev->engineSoundOn != 0) {
            func_8005f6bc(wdev->inst, &center);
            sndUpdateEmitter(&wdev->engineSound, &center, &wdev->body.vel, 0x7F);
        }
        if (wdev->vacuumSoundOn != 0) {
            func_8004fbc4(wdev->inst, D_80034518, 0, &vent.frame, 0, 0);
            sndUpdateEmitter(&wdev->vacuumSound, &vent.frame.pos, &wdev->body.vel, 0x78);
        }
        for (i = 0; i < 4; i++) {
            if (wdev->piece[i] != 0xFFFF) {
                func_80035cac(wdev->piece[i], 0xE, data);
            }
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->pos != NULL) {
            if (wdev->shielded == 0) {
                func_8006ad68(hit);
                func_800864bc(NULL, &wdev->body.frame.pos, &wdev->body.vel, 24.0f, 0.7f, 0, 0x29, 0x7F, 0x50);
            } else {
                Vec3 point;
                func_8006c2b4(hit->pos, 0, &point, 0.2f);
                func_80058c38(&point, 0.2f, 0.8f, NULL);
                func_800864bc(NULL, &wdev->body.frame.pos, &wdev->body.vel, 24.0f, 0.3f, 0, 0x34, 0x7F, 0x46);
            }
            if (wdev->state < 3) {
                u8 *name = hit->pos->partName;
                if (name != NULL && name[0] == 'f' && name[1] == '_' && wdev->shielded == 0) {
                    s32 which = (u8)name[3] - 0x31;
                    if (wdev->sectionHealth[which] > 0) {
                        wdev->sectionHealth[which] -= hit->damage;
                        if (wdev->sectionHealth[which] <= 0) {
                            if (wdev->vortexIds[which] != 0xFFFF) {
                                ActorNote note;
                                note.kind = 0x10;
                                note.id = obj->id;
                                note.what = 0;
                                func_80035cac(wdev->vortexIds[which], 9, &note);
                                wdev->oldVortex[which] = wdev->vortexIds[which];
                                wdev->vortexIds[which] = 0xFFFF;
                            }
                            if (wdev->section[which] != 0xFFFF) {
                                f32 params[12];
                                ObjFrame *piece;
                                Mat34 world;
                                func_8006e5e4(params);
                                piece = func_8003752c(wdev->section[which]);
                                func_8006e510(func_80050c98(wdev->inst, name, 0), &world);
                                params[8] = piece->pos.x - world.t.x;
                                params[9] = piece->pos.y - world.t.y;
                                params[10] = piece->pos.z - world.t.z;
                                params[2] = 0.0f;
                                params[3] = 0.3f;
                                params[4] = 0.0f;
                                params[5] = 1.2f;
                                params[11] = 45.0f;
                                params[6] = -1.0f;
                                wdev->piece[which] = func_8006e718(params, obj, name);
                                func_80036144(wdev->section[which]);
                                wdev->section[which] = 0xFFFF;
                                wdev->sectionsGone |= (u8)(1 << which);
                                wdev->numGone++;
                            }
                        }
                    }
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 15: {
        LandedMsg *landed = (LandedMsg *)data;
        s32 i;
        for (i = 0; i < 4; i++) {
            if (wdev->piece[i] == landed->objId) {
                Vec3 p0, p, v;
                u8 color[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
                f32 big;
                f32 three;
                s32 k;
                s32 count;
                wdev->piece[i] = 0xFFFF;
                if (wdev->oldVortex[i] != 0xFFFF) {
                    func_80036144(wdev->oldVortex[i]);
                    wdev->oldVortex[i] = 0xFFFF;
                }
                p0 = landed->pos;
                big = 4.0f;
                three = 3.0f;
                func_80058ba0(&p0, 15.0f);
                count = 0x28;
                func_80056438(&p0);
                func_800864bc(NULL, &wdev->body.frame.pos, &wdev->body.vel, 25.0f, 0.8f, 0, 0x22, 0x7F, 0x64);
                func_80067184(2, &p0, 0, NULL, 0.75f * three, 1.2f * three, 1.0f, 0.6f);
                func_80067184(1, &p0, 0, color, 0.75f * three, 1.9f * three, 2.0f, 1.0f);
                for (k = 0; k < count; k++) {
                    f32 spin, life, scale;
                    func_80066b2c(&p, &v, big * 0.5f, 0x3C, 0, 0);
                    p.x += p0.x;
                    p.y += p0.y;
                    p.z += p0.z;
                    func_80066e00(&v, 1.5f, 2.8f);
                    spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0f);
                    life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f)) + 2.8f);
                    scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                    func_80066e84(&p, &v, spin, life, scale);
                }
                break;
            }
        }
        break;
    }
    case 9: {
        ActorNote *note = (ActorNote *)data;
        s32 i;
        switch (note->kind) {
        case 1: {
            WaitNote *wn = (WaitNote *)data;
            func_800eb640(wdev->ai, wn->waitTime, wn->flag, wn->flagValue, wn->counter, wn->count);
            break;
        }
        case 15:
            switch (note->what) {
            case 0:
                for (i = 0; i < wdev->numChildren; i++) {
                    if (wdev->turrets[i] == note->id) {
                        wdev->turrets[i] = 0xFFFF;
                    }
                }
                break;
            case 1:
                wdev->generatorId = 0xFFFF;
                wdev->shielded = 0;
                for (i = 0; i < 4; i++) {
                    if (wdev->shieldGlow[i] != 0xFFFF) {
                        func_80036144(wdev->shieldGlow[i]);
                        wdev->shieldGlow[i] = 0xFFFF;
                    }
                }
                func_8005a334(wdev->actor->genEvt2, wdev->actor->genEvt3, wdev->actor->genEvt0, wdev->actor->genEvt1, wdev->actor->genEvt4, wdev->actor->genEvt5);
                break;
            case 2:
                for (i = 0; i < 4; i++) {
                    if (wdev->oldVortex[i] == note->id) {
                        wdev->oldVortex[i] = 0xFFFF;
                    }
                }
                break;
            }
            break;
        }
        break;
    }
    case 7:
        func_800e1840(obj, data);
        break;
    }
    return 1;
}
