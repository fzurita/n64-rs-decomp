typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern char ovl0_D_8009927c[];
extern char ovl0_D_80099288[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 m[12];
} Mat34;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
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
    Mat34 local;
} ModelInst;

typedef struct {
    u8 pad0[0x4];
    f32 offsFwd;
    u8 pad8[0x8];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} Shadow;

typedef struct {
    f32 fadeHeight;
    f32 heightShift;
    f32 halfLength;
    f32 halfWidth;
    f32 offsFwd;
    f32 maxAlpha;
    u16 pad18;
    u16 type;
} TrainShadowInfo;

typedef struct {
    const char *base[3];
    const char *barrel[3];
    const char *muzzle[3];
    u8 rest[0x6C];
} TrainNodeNames;

typedef struct {
    u16 baseType;
    u8 pad2[0xE];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x3C];
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
    s32 pathNameOfs;
    u8 pad90[4];
    f32 pathLiftDist;
    f32 pathLiftRoll;
    s32 pathStart;
    f32 rollHeight;
    s32 side;
    s32 inRadarList;
    s32 gunsEvAC;
    s32 gunsEvB0;
    s32 gunsEvB4;
    s32 gunsEvB8;
    s32 gunsEvBC;
    s32 gunsEvC0;
    union {
        s32 gunHealth[3];
        struct {
            s32 padC4;
            s32 targetMode1;
            s32 targetMode2;
            s32 rebelHitCount;
        } extra;
    } u;
    u8 padD4[0x48];
    s32 hitFlag;
    s32 hitCounter;
    s32 hitCount;
} TrainActor;

typedef struct {
    f32 rollPhase;
    f32 rollRate;
    u8 pad8[4];
    f32 moveSpeed;
    f32 flash[3];
    f32 recoil[3];
    u8 turnSound[0x44];
    u8 engineSound[0x44];
    u8 turnSoundOn;
    u8 engineSoundOn;
    u8 engineVolume;
} TrainAi;

typedef struct {
    u8 pad0[0x198];
    u16 myId;
    u8 pad19A[0xE];
    TrainAi *vars;
} AiRec;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    TrainActor *actor;
    AiRec *ai;
    void *base[3];
    void *barrel[3];
    void *muzzle[3];
    void *baseInfo[3];
    void *barrelInfo[3];
    void *muzzleInfo[3];
    f32 radius;
    f32 scale;
    u8 pad8C[0x18];
    Shadow *shadow;
    u16 objNode;
    u16 sideNode;
    u16 groupNode;
    u16 radarNode;
    u8 farTicks;
    u8 gunsLost;
    u8 type;
    s8 explosionsLeft;
    s16 state;
    u8 padB6[2];
    f32 fallSpeed;
    f32 spin;
    f32 explosionTimer;
    s8 spinAxis;
    u8 smokeStarted;
    u8 wreckWanted;
    u8 padC7;
    s16 hatchAnimId;
    u16 linkId[16];
    u8 carAlive[16];
    s16 numCars;
    u8 padFC;
    u8 linked;
} TrainVars;

typedef struct {
    u8 pad0[4];
    TrainVars *data;
    TrainVars *frame;
    ModelInst *inst;
    AiRec *ai;
    u8 pad14[2];
    u16 id;
} GameObj;

typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
} DrawMsgArgs;

typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    void *pos;
} HitMsg;

typedef struct {
    union {
        f32 waitTime;
        s32 side;
    } u;
    s32 count;
    u8 counter;
    u8 flag;
    u8 flagValue;
    u8 padB;
    s32 speed3;
    u8 relative;
    u8 pad11[7];
    u8 kind;
} NoteMsg;

extern void func_8000227c(void *);
extern s32 func_80003b60(void);
extern void func_80013944(void *, void *, s32);
extern void func_80017e4c(Mat34 *, f32, f32, f32);
extern void func_80017edc(Mat34 *, f32);
extern void func_80017f78(Mat34 *, f32);
extern void func_80018014(Mat34 *, f32);
extern void func_800180f0(Mat34 *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern GameObj *func_8003750c(u16);
extern void *func_8003eed8(const u8 *);
extern s32 func_8003f0d0(TrainVars *);
extern s16 func_8004bfc0(const char *, const char *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, TrainVars *, f32);
extern void *func_80050c98(ModelInst *, const char *, void **);
extern void func_800513b0(Mat34 *, TrainVars *, f32);
extern void func_800515d8(TrainVars *, f32, f32, f32);
extern void func_80058ba0(Vec3 *, f32);
extern void func_80058bdc(Vec3 *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_8005b934(s32, s32, s32, s32);
extern Shadow *func_80060798(f32, f32, u16);
extern void func_80060948(void *, void *, TrainVars *, Shadow *);
extern u16 func_800613c4(s32);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_800672c0(s32, ObjBody *, s32, f32, f32, f32);
extern void func_80068250(TrainVars *, s32, f32, f32, f32, f32);
extern void func_80069674(u16, Vec3 *, Vec3 *);
extern void func_8006ad68(void *);
extern void func_8006c0a0(s32, u16, f32, s32);
extern void func_8006c2b4(void *, s32, Vec3 *, f32);
extern void func_800864bc(s32, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void func_80086958(void *, TrainVars *, Vec3 *, u32);
extern void ovl0_func_8009b9b0(TrainVars *, f32, u8 *);
extern void ovl0_func_800d15b0(GameObj *, TrainAi *);
extern void ovl0_func_800d2318(TrainVars *, f32);
extern void ovl0_func_800d2dcc(TrainVars *, f32);
extern void ovl0_func_800d383c(TrainVars *);
extern void ovl0_func_800d397c(TrainVars *, f32);
extern u8 ovl0_func_800d3e1c(TrainVars *, f32);
extern void ovl0_func_800d4098(TrainVars *);
extern void ovl0_func_800de048(AiRec **, s32, GameObj *, void (*)(GameObj *, TrainAi *), void *);
extern void ovl0_func_800de144(AiRec **);
extern void ovl0_func_800de180(AiRec *);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern void ovl0_func_800e18a0(AiRec *, s32, s32, f32);
extern void ovl0_func_800e3968(AiRec *, s32, TrainActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(AiRec *);
extern s32 ovl0_func_800e3c0c(AiRec *, u16);
extern void ovl0_func_800e431c(AiRec *, s32);
extern s32 ovl0_func_800e4368(AiRec *);
extern void ovl0_func_800e4510(AiRec *);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eb004(AiRec *, void *, f32, s32, f32, f32, s32);
extern void ovl0_func_800eb59c(AiRec *, f32);
extern void ovl0_func_800eb640(AiRec *, f32, u8, u8, u8, s32);
extern void ovl0_func_800eb67c(AiRec *, s32, s32);
extern void ovl0_func_800eb6bc(AiRec *, s32, s32, s32, s32);

extern f64 fabs(f64);
extern f32 fabsf(f32);

extern u8 D_80121709;
extern f32 D_80121774;
extern s32 D_801288b4;
extern s32 D_80128c30[];
extern u8 D_80129470[];
extern u16 D_8012a130[];
extern s32 ovl0_D_800fc6f0;
extern TrainShadowInfo ovl0_D_800fc704[];
extern TrainNodeNames ovl0_D_800fc880[];
extern f32 ovl0_D_800fdca0;
extern f32 ovl0_D_800fdca4;

static inline void Train_StartLoopSfx_45(TrainVars *train) {
    TrainAi *p = train->ai->vars;
    switch (train->type) {
        case 0:
        case 3:
            p->engineSoundOn = 1;
            p->engineVolume = 0x78;
            func_800866c0(p->engineSound, train, &train->body.vel, 10.0f, 0.6f, 0xF, 0x44, 1, 0x78, 0);
            break;
    }
}

static inline void Train_SwapModel(TrainVars *train) {
    func_8004f000(train->inst);
    if (train->type == 3 || train->type == 4) {
        train->inst = func_8004e714(ovl0_D_8009927c);
    } else {
        train->inst = func_8004e714(ovl0_D_80099288);
    }
    func_8003750c(train->ai->myId)->inst = train->inst;
    func_800513b0(&train->inst->local, train, train->scale);
}

static inline void Train_StopLoopSfx_A(TrainVars *train) {
    TrainAi *p = train->ai->vars;
    if (p->turnSoundOn == 1) {
        p->turnSoundOn = 0;
        func_800868bc(p->turnSound);
    }
}

static inline void Train_StopLoopSfx_B(TrainVars *train) {
    TrainAi *p = train->ai->vars;
    if (p->engineSoundOn == 1) {
        p->engineSoundOn = 0;
        func_800868bc(p->engineSound);
    }
}

static inline void Train_UpdateWheelRoll(TrainVars *train, f32 dt) {
    TrainAi *p = train->ai->vars;
    p->rollPhase += dt * p->rollRate;
    if (p->rollPhase > 1.0f) {
        p->rollPhase -= 2.0f;
    }
    train->body.pos.y += func_8002b2e0(p->rollPhase * 3.1415927f) * train->actor->rollHeight * 0.25f;
}

static inline void Train_ChainExplosion(TrainVars *train) {
    if ((train->type == 0 || train->type == 3) && train->linked == 1) {
        s32 i;
        for (i = train->numCars - 1; i >= 0; i--) {
            if (train->carAlive[i] == 1) {
                AiRec *ai = func_8003750c(train->linkId[i])->ai;
                if (ovl0_func_800e3bd8(ai) > 0) {
                    return;
                } else {
                    NoteMsg note;
                    note.kind = 10;
                    train->carAlive[i] = 0;
                    func_80035cac(train->linkId[i], 9, &note);
                }
            }
        }
    }
}

s32 ovl0_func_800d423c(GameObj *obj, u16 msg, void *data) {
    TrainVars *train = obj->data;

    switch (msg) {
        case 1: {
            TrainActor *a = (TrainActor *)data;
            const char *modelName;
            f32 inv;
            s32 i;
            TrainAi *user;
            const u8 *pathName;
            TrainShadowInfo *si;

            train->actor = a;
            switch (a->baseType) {
                default:
                case 0x2F:
                    train->type = 0;
                    modelName = "tr_engine";
                    break;
                case 0x30:
                    train->type = 1;
                    modelName = "tr_defense";
                    break;
                case 0x31:
                    train->type = 2;
                    modelName = "tr_container";
                    break;
                case 0x34:
                    train->type = 3;
                    modelName = "r_tr_engine";
                    break;
                case 0x35:
                    train->type = 4;
                    modelName = "r_tr_cargo";
                    break;
            }
            train->inst = func_8004e714(modelName);
            train->inst->lodDist = &ovl0_D_800fc6f0;
            if (train->type == 0) {
                train->hatchAnimId = func_8004bfc0("trn_eng_topmain", "imp_stuff/trainhatch");
            }
            train->body.pos.x = a->pos.x;
            train->body.pos.y = a->pos.y;
            train->body.pos.z = a->pos.z;
            func_800515d8(train, a->euler.x, a->euler.y, a->euler.z);
            train->body.vel.x = train->body.vel.y = train->body.vel.z = 0.0f;
            inv = 1.0f / train->inst->def->radius;
            train->scale = inv * a->scale.x;
            func_800180f0(&train->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            func_80017edc(&train->inst->local, a->euler.x);
            func_80017f78(&train->inst->local, a->euler.y);
            func_80018014(&train->inst->local, a->euler.z);
            func_80017e4c(&train->inst->local, train->body.pos.x, train->body.pos.y, train->body.pos.z);
            train->radius = train->inst->def->sphereScale * train->scale;
            obj->frame = train;
            obj->inst = train->inst;
            train->farTicks = 0;
            for (i = 0; i < 3; i++) {
                if (ovl0_D_800fc880[train->type].base[i] != NULL) {
                    train->base[i] = func_80050c98(train->inst, ovl0_D_800fc880[train->type].base[i], &train->baseInfo[i]);
                } else {
                    train->base[i] = NULL;
                }
                if (ovl0_D_800fc880[train->type].barrel[i] != NULL) {
                    train->barrel[i] = func_80050c98(train->inst, ovl0_D_800fc880[train->type].barrel[i], &train->barrelInfo[i]);
                } else {
                    train->barrel[i] = NULL;
                }
                if (ovl0_D_800fc880[train->type].muzzle[i] != NULL) {
                    train->muzzle[i] = func_80050c98(train->inst, ovl0_D_800fc880[train->type].muzzle[i], &train->muzzleInfo[i]);
                } else {
                    train->muzzle[i] = NULL;
                }
            }
            train->objNode = func_80035a54(D_8012a130[0xE], obj);
            train->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 0x17 : 0x16], obj);
            train->groupNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                train->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                train->radarNode = 0xFFFF;
            }
            ovl0_func_800de048(&train->ai, 0xE0, obj, ovl0_func_800d15b0, NULL);
            user = train->ai->vars;
            user->rollPhase = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f);
            user->rollRate = 1.0f;
            user->turnSoundOn = 0;
            user->engineSoundOn = 0;
            pathName = (u8 *)(a->pathNameOfs + (u32)a);
            if (*pathName != '-') {
                ovl0_func_800eb004(train->ai, func_8003eed8(pathName), user->moveSpeed, train->actor->pathStart, train->actor->pathLiftDist, train->actor->pathLiftRoll, 0);
                ovl0_func_800eb67c(train->ai, 3, 0);
                Train_StartLoopSfx_45(train);
            }
            si = ovl0_D_800fc704;
            train->shadow = func_80060798(si[train->type].halfWidth * train->scale, si[train->type].halfLength * train->scale, si[train->type].type);
            train->shadow->fadeHeight = si[train->type].fadeHeight;
            train->shadow->offsFwd = si[train->type].offsFwd * train->scale;
            train->shadow->heightShift = si[train->type].heightShift;
            train->shadow->maxAlpha = si[train->type].maxAlpha;
            break;
        }
        case 2: {
            Train_StopLoopSfx_A(train);
            Train_StopLoopSfx_B(train);
            if (train->shadow != NULL) {
                func_8000227c(train->shadow);
            }
            ovl0_func_800e3968(train->ai, ovl0_func_800e3bd8(train->ai) <= 0, train->actor, 0, &train->actor->ev70);
            ovl0_func_800de144(&train->ai);
            func_8004f000(train->inst);
            break;
        }
        case 3: {
            f32 dt = *(f32 *)data;
            f32 step = dt * 4.0f;
            TrainAi *t = train->ai->vars;
            s32 i;
            for (i = 0; i < 3; i++) {
                if (t->flash[i] < 1.0f) {
                    t->flash[i] += step;
                    if (t->flash[i] > 1.0f) {
                        t->flash[i] = 1.0f;
                        t->recoil[i] = 0.0f;
                    } else if (t->flash[i] < 0.2f) {
                        t->recoil[i] = t->flash[i] * 5.0f;
                    } else {
                        t->recoil[i] = 1.0f - (t->flash[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (train->state) {
                case 0:
                    train->state = 1;
                case 1:
                    ovl0_func_8009b9b0(train, dt, train->actor->zones);
                    ovl0_func_800eb59c(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    ovl0_func_800d397c(train, dt);
                    switch (train->type) {
                        case 3:
                            ovl0_func_800d383c(train);
                            Train_ChainExplosion(train);
                            break;
                        case 0:
                            ovl0_func_800d383c(train);
                            Train_ChainExplosion(train);
                        case 1:
                            if (train->gunsLost == 0) {
                                ovl0_func_800e18a0(train->ai, train->actor->u.extra.targetMode1, train->actor->u.extra.targetMode2, dt);
                                ovl0_func_800d2dcc(train, dt);
                                ovl0_func_800d2318(train, dt);
                            }
                            break;
                        default:
                            break;
                    }
                    break;
                case 2:
                    ovl0_func_800eb59c(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    ovl0_func_800d397c(train, dt);
                    if (train->smokeStarted == 0) {
                        train->smokeStarted = 1;
                        ovl0_func_800d4098(train);
                    } else {
                        train->explosionTimer -= dt;
                        if (train->explosionTimer <= 0.0f) {
                            s16 r = func_80003b60();
                            train->explosionTimer = (f32)(s16)(r % 4) * 0.033333335f;
                            train->explosionsLeft--;
                            if (train->explosionsLeft > 0) {
                                Vec3 p;
                                f32 sz;
                                p.x = train->body.pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 640.0f);
                                p.y = train->body.pos.y - 0.6f;
                                p.z = train->body.pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f);
                                sz = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) + 1.0);
                                func_80058ba0(&p, sz);
                                func_800864bc(0, train, &train->body.vel, 24.0f, 0.4f, 0, 0x29, 0x6E, 0x50);
                            } else {
                                func_80058ba0(&train->body.pos, train->radius * 3.0f);
                                func_800864bc(0, train, &train->body.vel, 24.0f, 0.5f, 0, 0x22, 0x7D, 0x50);
                                if (train->type == 0 || train->type == 3) {
                                    train->wreckWanted = 1;
                                } else {
                                    Train_SwapModel(train);
                                }
                                if (train->wreckWanted == 0) {
                                    train->state = 3;
                                } else {
                                    train->state = 4;
                                }
                                train->fallSpeed = 0.0f;
                                train->spin = 0.0f;
                                train->spinAxis = (func_80003b60() & 1) ? 2 : 5;
                            }
                        }
                    }
                    break;
                case 4: {
                    u8 stopped = ovl0_func_800d3e1c(train, dt);
                    ovl0_func_800d397c(train, dt);
                    if (stopped == 1) {
                        Vec3 p;
                        Vec3 v;
                        ObjBody frame;
                        s16 r = func_80003b60();
                        s32 count = (s16)(r % 5) + 5;
                        s32 j;
                        for (j = 0; j < count; j++) {
                            f32 spin;
                            f32 life;
                            f32 sc;
                            func_80066b2c(&p, &v, train->radius * 0.5f, 0x5A, 0, 0);
                            p.x += train->body.pos.x;
                            p.y += train->body.pos.y;
                            p.z += train->body.pos.z;
                            func_80066e00(&v, 3.0f, 4.0f);
                            spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f * 5.0f)) + 20.0);
                            life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
                            sc = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + 0.30000001192092896);
                            func_80066e84(&p, &v, spin, life, sc);
                        }
                        func_80068250(train, 0xFFFF, 2.0f, 1.5f, 1.2f, 0.8f);
                        func_80013944(&frame, train, 0x30);
                        func_80069674(obj->id, &frame.vel, &p);
                        frame.pos.x += p.x;
                        frame.pos.y += p.y;
                        frame.pos.z += p.z;
                        func_800672c0(2, &frame, 0, train->radius * 0.7f, train->radius * 1.1f, 0.5f);
                        func_80058ba0(&train->body.pos, train->radius * 3.5f);
                        func_800864bc(0, train, &train->body.vel, 24.0f, 0.5f, 0, 0x22, 0x7D, 0x50);
                        func_80036144(obj->id);
                        return 1;
                    }
                    break;
                }
                case 3:
                    ovl0_func_800eb59c(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    ovl0_func_800d397c(train, dt);
                    if (train->wreckWanted != 0) {
                        train->state = 4;
                    }
                    break;
                default:
                    break;
            }
            if (train->actor->removeWhenFar == 0 || func_8003f0d0(train) != 0) {
                train->farTicks = 0;
            } else {
                train->farTicks++;
                if ((s8)train->farTicks > 0x14) {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            ovl0_func_800de180(train->ai);
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            TrainAi *user = train->ai->vars;
            if (user->turnSoundOn != 0) {
                func_80086958(user->turnSound, train, &train->body.vel, 0x6E);
            }
            if (user->engineSoundOn != 0) {
                func_80086958(user->engineSound, train, &train->body.vel, user->engineVolume);
            }
            func_8004f4f0(args->view, train->inst, train, train->radius);
            if (train->shadow != NULL) {
                func_80060948(args->drawList, args->view, train, train->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (hit->sourceId != 0xFFFF) {
                s32 id = -1;
                f32 *clock = NULL;
                switch (train->type) {
                    case 0:
                    case 1:
                    case 2:
                        if (hit->type != 0xC && (func_800613c4(0) & 0xFFFF) == hit->shooterId) {
                            id = 0x15D;
                            clock = &ovl0_D_800fdca4;
                        }
                        break;
                    case 3:
                    case 4:
                        if ((func_800613c4(0) & 0xFFFF) == hit->shooterId) {
                            id = (func_80003b60() & 1) ? 0xAA : 0xC4;
                            clock = &ovl0_D_800fdca0;
                        }
                        break;
                    default:
                        goto done_speech;
                }
                if (id != -1 && (D_80121774 - *clock) >= 10.0f) {
                    *clock = D_80121774;
                    func_8005b934(id, 0x73, 0, 2);
                }
            }
        done_speech:
            switch (hit->type) {
                case 0xC:
                    if (hit->pos != NULL) {
                        Vec3 at;
                        func_8006c2b4(hit->pos, 0, &at, 0.05f);
                        func_80058bdc(&at, 0.4f);
                    }
                    func_800864bc(0, train, &train->body.vel, 18.0f, 0.3f, 0, 0x34, 0x78, 0x50);
                    if (ovl0_func_800e4368(train->ai) == 1 && D_80121709 == 0) {
                        ovl0_func_800e182c(0x1F4);
                    }
                    {
                        s32 *health = train->actor->u.gunHealth;
                        if (train->gunsLost == 0) {
                            health[D_801288b4] -= hit->damage;
                            if (health[D_801288b4] <= 0) {
                                s32 i;
                                train->gunsLost = 1;
                                func_8005a334(train->actor->gunsEvB4, train->actor->gunsEvB8, train->actor->gunsEvAC, train->actor->gunsEvB0, train->actor->gunsEvBC, train->actor->gunsEvC0);
                                for (i = 0; i < 6; i++) {
                                    func_8006c0a0(0, obj->id, 0.4f, 1);
                                }
                            }
                        }
                    }
                    break;
                case 0xB:
                    if (hit->shooterId == obj->id) {
                        break;
                    }
                default:
                    if (ovl0_func_800e3bd8(train->ai) > 0) {
                        func_8006ad68(hit);
                        func_800864bc(0, train, &train->body.vel, 24.0f, 0.4f, 0, 0x29, 0x6E, 0x50);
                        if (train->type == 0) {
                            if (train->actor->hitFlag != 0 && D_80129470[train->actor->hitFlag - 1] == 0) {
                                goto hit_done;
                            }
                            if (train->actor->hitCounter != 0 && D_80128c30[train->actor->hitCounter - 1] < train->actor->hitCount) {
                                goto hit_done;
                            }
                        }
                        if (train->type == 3) {
                            if (train->actor->u.extra.targetMode1 != 0 && D_80129470[train->actor->u.extra.targetMode1 - 1] == 0) {
                                goto hit_done;
                            }
                            if (train->actor->u.extra.targetMode2 != 0 && D_80128c30[train->actor->u.extra.targetMode2 - 1] < train->actor->u.extra.rebelHitCount) {
                                goto hit_done;
                            }
                        }
                        if (ovl0_func_800e4368(train->ai) == 1 && D_80121709 == 0) {
                            ovl0_func_800e182c(0x1F4);
                        }
                        if (ovl0_func_800e3c0c(train->ai, hit->damage) <= 0) {
                            s16 r;
                            train->state = 2;
                            r = func_80003b60();
                            train->explosionsLeft = (s16)(r % 8) + 10;
                            train->smokeStarted = 0;
                            train->explosionTimer = 0.0f;
                            func_80035ba0(train->objNode, obj);
                            if (train->radarNode != 0xFFFF) {
                                func_80035ba0(train->radarNode, obj);
                            }
                            func_8005a334(train->actor->ev78, train->actor->ev7C, train->actor->ev70, train->actor->ev74, train->actor->ev80, train->actor->ev84);
                            ovl0_func_800e4d4c(obj);
                            ovl0_func_800e4510(train->ai);
                            ovl0_func_800e4590(obj);
                            Train_StopLoopSfx_A(train);
                            Train_StopLoopSfx_B(train);
                        }
                    }
                    break;
            }
        hit_done:
            if (hit->sourceId != 0xFFFF) {
                func_80036144(hit->sourceId);
            }
            break;
        }
        case 9: {
            NoteMsg *note = (NoteMsg *)data;
            switch (note->kind) {
                case 1:
                    ovl0_func_800eb640(train->ai, note->u.waitTime, note->flag, note->flagValue, note->counter, note->count);
                    break;
                case 2:
                case 3:
                case 4:
                case 6:
                case 7:
                case 9:
                    break;
                case 10:
                    train->wreckWanted = 1;
                    break;
                case 5: {
                    if ((train->type == 0 || train->type == 3) && train->linked != 0) {
                        s32 i;
                        for (i = 0; i < train->numCars; i++) {
                            if (train->carAlive[i] == 1) {
                                func_80035cac(train->linkId[i], 9, note);
                            }
                        }
                    }
                    ovl0_func_800eb6bc(train->ai, note->count, *(s32 *)&note->counter, note->speed3, note->relative);
                    break;
                }
                case 8:
                    if (ovl0_func_800e3bd8(train->ai) > 0) {
                        func_80035ba0(train->sideNode, obj);
                        train->sideNode = func_80035a54(D_8012a130[note->u.side == 1 ? 0x17 : 0x16], obj);
                        func_80035ba0(train->groupNode, obj);
                        train->groupNode = func_80035a54(D_8012a130[note->u.side == 1 ? 7 : 9], obj);
                        if (train->radarNode != 0xFFFF) {
                            func_80035ba0(train->radarNode, obj);
                            if (train->actor->inRadarList != 0) {
                                train->radarNode = func_80035a54(D_8012a130[note->u.side == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        ovl0_func_800e431c(train->ai, note->u.side);
                    }
                    break;
                default:
                    break;
            }
            break;
        }
        case 7:
            ovl0_func_800e1840(obj, data);
            break;
        default:
            break;
    }
    return 1;
}
