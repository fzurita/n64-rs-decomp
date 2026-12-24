/* @rodata_base_mod8 4 */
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
    Vec3 vel;
} ObjBody;

typedef struct {
    u8 pad0[0x20];
    void *lod2;
    u8 pad24[0x10];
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
} AttackCraftShadowInfo;

typedef struct {
    void *swivel[2];
    void *barrel[2];
    void *slide[2];
    u8 pad18[0x48];
} AttackCraftNodeNames;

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
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 pathA0;
    f32 hoverHeight;
    s32 side;
    s32 inRadarList;
    s32 targetMode1;
    s32 targetMode2;
} CraftActor;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    ModelInst *inst;
    CraftActor *actor;
    s32 ai;
    void *swivel[2];
    void *barrel[2];
    void *slide[2];
    void *swivelInfo[2];
    void *barrelInfo[2];
    void *slideInfo[2];
    f32 radius;
    f32 scale;
    u8 pad74[0x10];
    f32 hoverPhase;
    f32 hoverRate;
    Shadow *shadow;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s8 farTicks;
    u8 kind;
    u8 state;
    u8 pad9B[5];
    f32 moveSpeed;
    f32 recoilTimer[2];
    f32 recoil[2];
    u8 engine[0x44];
    u8 engineOn;
    u8 engineVolume;
    u8 padFA[2];
    f32 wakeTimer;
    u8 glowsType;
    u8 glowsRest[0x37];
} AttackCraftVars;

typedef struct {
    u8 pad0[4];
    AttackCraftVars *data;
    AttackCraftVars *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} GameObj;

typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
} DrawMsgArgs;

typedef struct {
    u16 sourceId;
    u8 pad2[4];
    u16 damage;
} HitMsg;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
    s32 fC;
    u8 f10;
    u8 pad11[7];
    u8 kind;
} NoteMsg;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s32 func_80003b60(void);
extern void func_80013e38(Mat34 *, Vec3 *, Vec3 *);
extern void func_80017e4c(Mat34 *, f32, f32, f32);
extern void func_80017edc(Mat34 *, f32);
extern void func_80017f78(Mat34 *, f32);
extern void func_80018014(Mat34 *, f32);
extern void func_800180f0(Mat34 *, f32, f32, f32);
extern f32 __sinf(f32);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern void *func_8003eed8(u8 *);
extern s32 func_8003f0d0(AttackCraftVars *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(void *, ModelInst *, AttackCraftVars *, f32);
extern void func_8004fbc4(ModelInst *, const char *, s32, ObjBody *, Mat34 *, s32);
extern void *func_80050c98(ModelInst *, void *, void **);
extern void func_800513b0(Mat34 *, AttackCraftVars *, f32);
extern void func_800515d8(AttackCraftVars *, f32, f32, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern Shadow *func_80060798(f32, f32, u16);
extern void func_80060948(void *, void *, AttackCraftVars *, Shadow *);
extern void func_80065e08(void *, ModelInst *);
extern void func_80066428(void *, ModelInst *, void *);
extern void func_800675f8(void *, ModelInst *);
extern void func_800676e0(void *, ModelInst *, f32);
extern void func_8006ad68(void *);
extern void func_8006c4e4(u16, void *, f32, f32, f32, f32, f32, Vec3 *, f32);
extern void func_800864bc(s32, AttackCraftVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, AttackCraftVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void sndUpdateEmitter(void *, AttackCraftVars *, Vec3 *, u8);
extern void ovl0_func_8009b9b0(AttackCraftVars *, f32, u8 *);
extern void ovl0_func_800d5ed0(GameObj *);
extern void ovl0_func_800d6600(AttackCraftVars *, f32);
extern void ovl0_func_800d6810(AttackCraftVars *, f32);
extern void ovl0_func_800d70fc(AttackCraftVars *, f32);
extern void ovl0_func_800d7588(AttackCraftVars *);
extern void ovl0_func_800de048(s32 *, s32, GameObj *, void (*)(GameObj *), s32);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern s32 ovl0_func_800e18a0(s32, s32, s32, f32);
extern void ovl0_func_800e3968(s32, s32, CraftActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eb004(s32, void *, f32, s32, f32, f32, s32);
extern void ovl0_func_800eb37c(s32, s32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb640(s32, f32, u8, u8, u8, s32);
extern void ovl0_func_800eb67c(s32, s32, s32);
extern void ovl0_func_800eb6bc(s32, f32, f32, f32, u8);

extern u8 D_80121709;
extern u8 D_80121733;
extern s32 D_80121740;
extern u16 D_8012a130[];
extern s32 ovl0_D_800fcb50;
extern s32 ovl0_D_800fcb54;
extern AttackCraftShadowInfo ovl0_D_800fcb68[];
extern AttackCraftNodeNames ovl0_D_800fcbe0[];

static inline void AttackCraft_UpdateSpin(AttackCraftVars *acraft, f32 dt) {
    Mat34 m;
    Vec3 ofs;
    Vec3 out;

    acraft->hoverPhase += dt * acraft->hoverRate;
    if (acraft->hoverPhase > 1.0f) {
        acraft->hoverPhase -= 2.0f;
    }
    func_800513b0(&m, acraft, 1.0f);
    m.m[11] = 0.0f;
    m.m[10] = 0.0f;
    m.m[9] = 0.0f;
    ofs.z = 0.0f;
    ofs.x = 0.0f;
    ofs.y = __sinf(acraft->hoverPhase * 3.1415927f) * acraft->actor->hoverHeight * 0.25f;
    func_80013e38(&m, &ofs, &out);
    acraft->pos.x += out.x;
    acraft->pos.y += out.y;
    acraft->pos.z += out.z;
}

s32 ovl0_func_800d7bc4(GameObj *obj, u16 msg, void *data) {
    AttackCraftVars *acraft = obj->data;

    switch (msg) {
        case 1: {
            CraftActor *a = (CraftActor *)data;
            const char *modelName = NULL;
            f32 inv;
            s32 i;
            u8 *pathName;
            AttackCraftShadowInfo *si;

            acraft = (AttackCraftVars *)func_800020c0(0x138, 0);
            obj->data = acraft;
            acraft->actor = a;
            switch (a->baseType) {
                case 0x3E:
                    acraft->kind = 0;
                    modelName = "assault_boat";
                    break;
                case 0x40:
                    acraft->kind = 1;
                    modelName = "waveskimmer";
                    break;
                default:
                    break;
            }
            acraft->inst = func_8004e714(modelName);
            acraft->inst->lodDist = acraft->inst->def->lod2 == NULL ? &ovl0_D_800fcb50 : &ovl0_D_800fcb54;
            acraft->pos.x = a->pos.x;
            acraft->pos.y = a->pos.y;
            acraft->pos.z = a->pos.z;
            func_800515d8(acraft, a->euler.x, a->euler.y, a->euler.z);
            acraft->vel.x = acraft->vel.y = acraft->vel.z = 0.0f;
            inv = 1.0f / acraft->inst->def->radius;
            acraft->scale = inv * a->scale.x;
            func_800180f0(&acraft->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            func_80017edc(&acraft->inst->local, a->euler.x);
            func_80017f78(&acraft->inst->local, a->euler.y);
            func_80018014(&acraft->inst->local, a->euler.z);
            func_80017e4c(&acraft->inst->local, acraft->pos.x, acraft->pos.y, acraft->pos.z);
            acraft->radius = acraft->inst->def->sphereScale * acraft->scale;
            obj->frame = acraft;
            obj->inst = acraft->inst;
            acraft->farTicks = 0;
            acraft->hoverPhase = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.064064f;
            acraft->hoverRate = 1.0f;
            acraft->wakeTimer = 0.0f;
            for (i = 0; i < 2; i++) {
                if (ovl0_D_800fcbe0[acraft->kind].swivel[i] != NULL) {
                    acraft->swivel[i] = func_80050c98(acraft->inst, ovl0_D_800fcbe0[acraft->kind].swivel[i], &acraft->swivelInfo[i]);
                } else {
                    acraft->swivel[i] = NULL;
                }
                if (ovl0_D_800fcbe0[acraft->kind].barrel[i] != NULL) {
                    acraft->barrel[i] = func_80050c98(acraft->inst, ovl0_D_800fcbe0[acraft->kind].barrel[i], &acraft->barrelInfo[i]);
                } else {
                    acraft->barrel[i] = NULL;
                }
                if (ovl0_D_800fcbe0[acraft->kind].slide[i] != NULL) {
                    acraft->slide[i] = func_80050c98(acraft->inst, ovl0_D_800fcbe0[acraft->kind].slide[i], &acraft->slideInfo[i]);
                } else {
                    acraft->slide[i] = NULL;
                }
            }
            acraft->objNode = func_80035a54(D_8012a130[0xE], obj);
            acraft->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 0x17 : 0x16], obj);
            acraft->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                acraft->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                acraft->radarNode = 0xFFFF;
            }
            ovl0_func_800de048(&acraft->ai, 0, obj, ovl0_func_800d5ed0, 0);
            acraft->engineOn = 0;
            pathName = (u8 *)(a->pathNameOfs + (u32)a);
            if (*pathName != '-') {
                ovl0_func_800eb004(acraft->ai, func_8003eed8(pathName), acraft->moveSpeed, acraft->actor->pathStart, acraft->actor->liftDist, acraft->actor->liftRoll, 0);
                ovl0_func_800eb67c(acraft->ai, 0x14, 0);
                ovl0_func_800eb37c(acraft->ai, acraft->actor->pathA0);
                switch (acraft->kind) {
                    case 0:
                        acraft->engineOn = 1;
                        acraft->engineVolume = 0x78;
                        func_800866c0(acraft->engine, acraft, &acraft->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    case 1:
                        acraft->engineOn = 1;
                        acraft->engineVolume = 0x78;
                        func_800866c0(acraft->engine, acraft, &acraft->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    default:
                        break;
                }
            }
            si = ovl0_D_800fcb68;
            if (si[acraft->kind].fadeHeight != 0.0f) {
                acraft->shadow = func_80060798(si[acraft->kind].halfWidth * acraft->scale, si[acraft->kind].halfLength * acraft->scale, si[acraft->kind].type);
                acraft->shadow->fadeHeight = si[acraft->kind].fadeHeight;
                acraft->shadow->offsFwd = si[acraft->kind].offsFwd * acraft->scale;
                acraft->shadow->heightShift = si[acraft->kind].heightShift;
                acraft->shadow->maxAlpha = si[acraft->kind].maxAlpha;
            } else {
                acraft->shadow = NULL;
            }
            func_80065e08(&acraft->glowsType, acraft->inst);
            break;
        }
        case 2: {
            if (acraft->engineOn == 1) {
                acraft->engineOn = 0;
                func_800868bc(acraft->engine);
            }
            if (acraft->shadow != NULL) {
                func_8000227c(acraft->shadow);
            }
            ovl0_func_800e3968(acraft->ai, ovl0_func_800e3bd8(acraft->ai) <= 0, acraft->actor, 0, &acraft->actor->ev70);
            ovl0_func_800de144(&acraft->ai);
            func_800675f8(&acraft->glowsType, acraft->inst);
            func_8004f000(acraft->inst);
            break;
        }
        case 3: {
            f32 dt = *(f32 *)data;
            s32 i;
            f32 step;

            step = dt * 4.0f;
            for (i = 0; i < 2; i++) {
                if (acraft->recoilTimer[i] < 1.0f) {
                    acraft->recoilTimer[i] += step;
                    if (acraft->recoilTimer[i] > 1.0f) {
                        acraft->recoilTimer[i] = 1.0f;
                        acraft->recoil[i] = 0.0f;
                    } else if (acraft->recoilTimer[i] < 0.2f) {
                        acraft->recoil[i] = acraft->recoilTimer[i] * 5.0f;
                    } else {
                        acraft->recoil[i] = 1.0f - (acraft->recoilTimer[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (acraft->state) {
                case 0:
                    acraft->state = 1;
                case 1: {
                    Vec3 vel;

                    ovl0_func_8009b9b0(acraft, dt, acraft->actor->zones);
                    ovl0_func_800eb59c(acraft->ai, dt);
                    AttackCraft_UpdateSpin(acraft, dt);
                    ovl0_func_800d70fc(acraft, dt);
                    switch (acraft->kind) {
                        case 0:
                            ovl0_func_800e18a0(acraft->ai, acraft->actor->targetMode1, acraft->actor->targetMode2, dt);
                            ovl0_func_800d6810(acraft, dt);
                            ovl0_func_800d6600(acraft, dt);
                            acraft->wakeTimer -= dt;
                            if (acraft->wakeTimer <= 0.0f) {
                                if (D_80121740 == 3 && D_80121733 == 0) {
                                    acraft->wakeTimer = 0.2f;
                                } else {
                                    acraft->wakeTimer = 0.1f;
                                }
                                vel.x = 0.0f;
                                vel.y = 0.0f;
                                vel.z = (acraft->scale / 0.05f) * -0.7f;
                                func_8006c4e4(obj->id, acraft, (acraft->scale / 0.05f) * 0.5f, 8.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.05f) * 0.8f);
                            }
                            break;
                        case 1: {
                            ovl0_func_800e18a0(acraft->ai, acraft->actor->targetMode1, acraft->actor->targetMode2, dt);
                            ovl0_func_800d6810(acraft, dt);
                            ovl0_func_800d6600(acraft, dt);
                            acraft->wakeTimer -= dt;
                            if (acraft->wakeTimer <= 0.0f) {
                                ObjBody f0;
                                ObjBody f1;
                                Mat34 m;

                                acraft->wakeTimer = 0.1f;
                                func_8004fbc4(acraft->inst, "wk1", 0, &f0, &m, 0);
                                func_8004fbc4(acraft->inst, "wk1", 1, &f1, &m, 1);
                                f0.vel = acraft->vel;
                                f1.vel = acraft->vel;
                                f0.pos.y -= 0.1f;
                                f1.pos.y -= 0.1f;
                                vel.x = (acraft->scale / 0.0375f) * -1.52f;
                                vel.y = -0.1f;
                                vel.z = (acraft->scale / 0.0375f) * -0.8f;
                                func_8006c4e4(obj->id, &f0, (acraft->scale / 0.0375f) * 0.35f, 12.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.0375f) * 0.8f);
                                vel.x = (acraft->scale / 0.0375f) * 1.52f;
                                vel.y = -0.1f;
                                vel.z = (acraft->scale / 0.0375f) * -0.8f;
                                func_8006c4e4(obj->id, &f1, (acraft->scale / 0.0375f) * 0.35f, 12.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.0375f) * 0.8f);
                            }
                            break;
                        }
                        default:
                            break;
                    }
                    break;
                }
                case 2:
                    ovl0_func_800d7588(acraft);
                    func_80036144(obj->id);
                    return 1;
                default:
                    break;
            }
            if (acraft->actor->removeWhenFar == 0 || func_8003f0d0(acraft) != 0) {
                acraft->farTicks = 0;
            } else {
                acraft->farTicks++;
                if (acraft->farTicks > 0x14) {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            ovl0_func_800de180(acraft->ai);
            if (acraft->glowsType != 0xFF) {
                func_800676e0(&acraft->glowsType, acraft->inst, *(f32 *)data);
            }
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (acraft->engineOn != 0) {
                sndUpdateEmitter(acraft->engine, acraft, &acraft->vel, acraft->engineVolume);
            }
            if (func_8004f4f0(args->view, acraft->inst, acraft, acraft->radius) != 0 && acraft->glowsType != 0xFF) {
                func_80066428(&acraft->glowsType, acraft->inst, data);
            }
            if (acraft->shadow != NULL) {
                func_80060948(args->drawList, args->view, acraft, acraft->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (ovl0_func_800e3bd8(acraft->ai) > 0) {
                func_8006ad68(data);
                switch (acraft->kind) {
                    case 0:
                        func_800864bc(0, acraft, &acraft->vel, 20.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                        break;
                    case 1:
                        func_800864bc(0, acraft, &acraft->vel, 24.0f, 0.4f, 0, 0x29, 0x7D, 0x50);
                        break;
                    default:
                        break;
                }
                if (ovl0_func_800e4368(acraft->ai) == 1 && D_80121709 == 0) {
                    ovl0_func_800e182c(0x1F4);
                }
                if (ovl0_func_800e3c0c(acraft->ai, hit->damage) <= 0) {
                    acraft->state = 2;
                    func_80035ba0(acraft->objNode, obj);
                    if (acraft->radarNode != 0xFFFF) {
                        func_80035ba0(acraft->radarNode, obj);
                    }
                    func_8005a334(acraft->actor->ev78, acraft->actor->ev7C, acraft->actor->ev70, acraft->actor->ev74, acraft->actor->ev80, acraft->actor->ev84);
                    ovl0_func_800e4d4c(obj);
                    ovl0_func_800e4510(acraft->ai);
                    ovl0_func_800e4590(obj);
                    if (acraft->engineOn == 1) {
                        acraft->engineOn = 0;
                        func_800868bc(acraft->engine);
                    }
                }
            }
            if (hit->sourceId != 0xFFFF) {
                func_80036144(hit->sourceId);
            }
            break;
        }
        case 9: {
            NoteMsg *note = (NoteMsg *)data;
            switch (note->kind) {
                case 1:
                    ovl0_func_800eb640(acraft->ai, *(f32 *)&note->f0, note->f9, note->fA, note->f8, note->f4);
                    break;
                case 2:
                case 3:
                case 4:
                case 6:
                case 7:
                    break;
                case 5:
                    ovl0_func_800eb6bc(acraft->ai, *(f32 *)&note->f4, *(f32 *)&note->f8, *(f32 *)&note->fC, note->f10);
                    break;
                case 8:
                    if (ovl0_func_800e3bd8(acraft->ai) > 0) {
                        func_80035ba0(acraft->targetNode, obj);
                        acraft->targetNode = func_80035a54(D_8012a130[note->f0 == 1 ? 0x17 : 0x16], obj);
                        func_80035ba0(acraft->sideNode, obj);
                        acraft->sideNode = func_80035a54(D_8012a130[note->f0 == 1 ? 7 : 9], obj);
                        if (acraft->radarNode != 0xFFFF) {
                            func_80035ba0(acraft->radarNode, obj);
                            if (acraft->actor->inRadarList != 0) {
                                acraft->radarNode = func_80035a54(D_8012a130[note->f0 == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        ovl0_func_800e431c(acraft->ai, note->f0);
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
