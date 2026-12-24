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
} ConvoyShadowInfo;

typedef struct {
    void *swivel[2];
    void *barrel[2];
    u8 pad10[0x40];
} ConvoyNodeNames;

typedef struct {
    u8 turnSound[0x46];
    u8 turnSoundOn;
    u8 pad47;
    u8 glowsType;
    u8 glowsRest[0x37];
} ConvoyAi;

typedef struct {
    u8 pad0[0x1A8];
    ConvoyAi *vars;
} AiRec;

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
    AiRec *ai;
    void *swivel[2];
    void *barrel[2];
    void *swivelInfo[2];
    void *barrelInfo[2];
    f32 radius;
    f32 scale;
    u8 pad64[0x10];
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    Shadow *shadow;
    f32 hoverPhase;
    f32 hoverRate;
    u8 engine[0x44];
    s16 enginePitch;
    u8 engineOn;
    u8 kind;
    s8 farTicks;
    u8 state;
    u8 padD2[6];
    f32 moveSpeed;
    f32 recoilTimer[2];
    f32 recoil[2];
} ConvoyVars;

typedef struct {
    u8 pad0[4];
    ConvoyVars *data;
    ConvoyVars *frame;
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
    u16 shooterId;
    u8 pad4[2];
    u16 damage;
} HitMsg;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
    u8 padC[0xC];
    u8 kind;
} NoteMsg;

extern void func_8000227c(void *);
extern s32 func_80003b60(void);
extern void c_memcpy(void *, void *, s32);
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
extern s32 func_8003f0d0(ConvoyVars *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(void *, ModelInst *, ConvoyVars *, f32);
extern void *func_80050c98(ModelInst *, void *, void **);
extern void func_800513b0(Mat34 *, ConvoyVars *, f32);
extern void func_800515d8(ConvoyVars *, f32, f32, f32);
extern void func_80058ba0(ConvoyVars *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_8005b934(s32, s32, s32, f32);
extern Shadow *func_80060798(f32, f32, u16);
extern void func_80060948(void *, void *, ConvoyVars *, Shadow *);
extern void func_80061124(ConvoyVars *, f32, f32, s32);
extern u16 func_800613c4(s32);
extern void func_80065e08(void *, ModelInst *);
extern void func_80066428(void *, ModelInst *, void *);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_800672c0(s32, ObjBody *, s32, f32, f32, f32);
extern void func_800675f8(void *, ModelInst *);
extern void func_800676e0(void *, ModelInst *, f32);
extern void func_80068250(ConvoyVars *, s32, f32, f32, f32, f32);
extern void func_8006ad68(void *);
extern void func_800864bc(s32, ConvoyVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, ConvoyVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void sndUpdateEmitter(void *, ConvoyVars *, Vec3 *, s32);
extern void ovl0_func_8009b9b0(ConvoyVars *, f32, u8 *);
extern void ovl0_func_800cecf0(GameObj *);
extern void ovl0_func_800cf490(ConvoyVars *, f32);
extern void ovl0_func_800cf610(ConvoyVars *, f32);
extern void ovl0_func_800cff0c(ConvoyVars *, f32);
extern void ovl0_func_800de048(AiRec **, s32, GameObj *, void (*)(GameObj *), s32);
extern void ovl0_func_800de144(AiRec **);
extern void ovl0_func_800de180(AiRec *);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern s32 ovl0_func_800e18a0(AiRec *, s32, s32, f32);
extern void ovl0_func_800e3968(AiRec *, s32, CraftActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(AiRec *);
extern s32 ovl0_func_800e3c0c(AiRec *, u16);
extern void ovl0_func_800e431c(AiRec *, s32);
extern s32 ovl0_func_800e4368(AiRec *);
extern void ovl0_func_800e4510(AiRec *);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eb004(AiRec *, void *, f32, s32, f32, f32, s32);
extern void ovl0_func_800eb37c(AiRec *, s32);
extern void ovl0_func_800eb59c(AiRec *, f32);
extern void ovl0_func_800eb640(AiRec *, f32, u8, u8, u8, s32);
extern void ovl0_func_800eb67c(AiRec *, s32, s32);

extern u8 D_80121709;
extern s32 D_80121740;
extern f32 D_80121774;
extern u16 D_8012a130[];
extern s32 ovl0_D_800fc550;
extern ConvoyShadowInfo ovl0_D_800fc560[];
extern ConvoyNodeNames ovl0_D_800fc5f4[];
extern f32 ovl0_D_800fdc90;

static inline void Convoy_UpdateSpin(ConvoyVars *convoy, f32 dt) {
    Mat34 m;
    Vec3 ofs;
    Vec3 out;

    convoy->hoverPhase += dt * convoy->hoverRate;
    if (convoy->hoverPhase > 1.0f) {
        convoy->hoverPhase -= 2.0f;
    }
    func_800513b0(&m, convoy, 1.0f);
    m.m[11] = 0.0f;
    m.m[10] = 0.0f;
    m.m[9] = 0.0f;
    ofs.z = 0.0f;
    ofs.x = 0.0f;
    ofs.y = __sinf(convoy->hoverPhase * 3.1415927f) * convoy->actor->hoverHeight * 0.25f;
    func_80013e38(&m, &ofs, &out);
    convoy->pos.x += out.x;
    convoy->pos.y += out.y;
    convoy->pos.z += out.z;
}

s32 ovl0_func_800d022c(GameObj *obj, u16 msg, void *data) {
    ConvoyVars *convoy = obj->data;

    switch (msg) {
        case 1: {
            CraftActor *a = (CraftActor *)data;
            const char *modelName = NULL;
            ConvoyAi *block;
            f32 inv;
            s32 i;
            u8 *pathName;
            ConvoyShadowInfo *si;

            convoy->actor = a;
            switch (a->baseType) {
                case 0x2B:
                    convoy->kind = 0;
                    modelName = "reb_transport";
                    break;
                case 0x2D:
                    convoy->kind = 1;
                    modelName = "cargo_v01";
                    break;
                case 0x2E:
                    convoy->kind = 2;
                    modelName = "r_combat";
                    break;
                default:
                    break;
            }
            convoy->inst = func_8004e714(modelName);
            convoy->inst->lodDist = &ovl0_D_800fc550;
            convoy->pos.x = a->pos.x;
            convoy->pos.y = a->pos.y;
            convoy->pos.z = a->pos.z;
            func_800515d8(convoy, a->euler.x, a->euler.y, a->euler.z);
            convoy->vel.x = convoy->vel.y = convoy->vel.z = 0.0f;
            inv = 1.0f / convoy->inst->def->radius;
            convoy->scale = inv * a->scale.x;
            func_800180f0(&convoy->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            func_80017edc(&convoy->inst->local, a->euler.x);
            func_80017f78(&convoy->inst->local, a->euler.y);
            func_80018014(&convoy->inst->local, a->euler.z);
            func_80017e4c(&convoy->inst->local, convoy->pos.x, convoy->pos.y, convoy->pos.z);
            convoy->radius = convoy->inst->def->sphereScale * convoy->scale;
            obj->frame = convoy;
            obj->inst = convoy->inst;
            convoy->objNode = func_80035a54(D_8012a130[0xE], obj);
            convoy->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 0x17 : 0x16], obj);
            convoy->farTicks = 0;
            convoy->hoverPhase = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.064064f;
            convoy->hoverRate = 1.0f;
            for (i = 0; i < 2; i++) {
                if (ovl0_D_800fc5f4[convoy->kind].swivel[i] != NULL) {
                    convoy->swivel[i] = func_80050c98(convoy->inst, ovl0_D_800fc5f4[convoy->kind].swivel[i], &convoy->swivelInfo[i]);
                } else {
                    convoy->swivel[i] = NULL;
                }
                if (ovl0_D_800fc5f4[convoy->kind].barrel[i] != NULL) {
                    convoy->barrel[i] = func_80050c98(convoy->inst, ovl0_D_800fc5f4[convoy->kind].barrel[i], &convoy->barrelInfo[i]);
                } else {
                    convoy->barrel[i] = NULL;
                }
            }
            convoy->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                convoy->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                convoy->radarNode = 0xFFFF;
            }
            ovl0_func_800de048(&convoy->ai, 0x80, obj, ovl0_func_800cecf0, 0);
            block = convoy->ai->vars;
            block->turnSoundOn = 0;
            convoy->engineOn = 0;
            pathName = (u8 *)(a->pathNameOfs + (u32)a);
            if (*pathName != '-') {
                ovl0_func_800eb004(convoy->ai, func_8003eed8(pathName), convoy->moveSpeed, convoy->actor->pathStart, convoy->actor->liftDist, convoy->actor->liftRoll, 0);
                ovl0_func_800eb37c(convoy->ai, convoy->actor->pathA0);
                ovl0_func_800eb67c(convoy->ai, 0x17, 0);
                convoy->engineOn = 1;
                convoy->enginePitch = 0x2000;
                switch (convoy->kind) {
                    case 0:
                        func_800866c0(convoy->engine, convoy, &convoy->vel, 5.0f, 0.4f, 0xF, 0x4B, 1, 0x50, 0);
                        break;
                    case 1:
                        func_800866c0(convoy->engine, convoy, &convoy->vel, 5.0f, 0.1f, 0xF, 0x4B, 1, 0x50, 0);
                        break;
                    case 2:
                        func_800866c0(convoy->engine, convoy, &convoy->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    default:
                        break;
                }
            }
            si = ovl0_D_800fc560;
            convoy->shadow = func_80060798(si[convoy->kind].halfWidth * convoy->scale, si[convoy->kind].halfLength * convoy->scale, si[convoy->kind].type);
            convoy->shadow->fadeHeight = si[convoy->kind].fadeHeight;
            convoy->shadow->offsFwd = si[convoy->kind].offsFwd * convoy->scale;
            convoy->shadow->heightShift = si[convoy->kind].heightShift;
            convoy->shadow->maxAlpha = si[convoy->kind].maxAlpha;
            func_80065e08(&block->glowsType, convoy->inst);
            break;
        }
        case 2: {
            ConvoyAi *block = convoy->ai->vars;
            if (block->turnSoundOn == 1) {
                block->turnSoundOn = 0;
                func_800868bc(block->turnSound);
            }
            if (convoy->engineOn == 1) {
                convoy->engineOn = 0;
                func_800868bc(convoy->engine);
            }
            func_800675f8(&block->glowsType, convoy->inst);
            if (convoy->shadow != NULL) {
                func_8000227c(convoy->shadow);
            }
            ovl0_func_800e3968(convoy->ai, ovl0_func_800e3bd8(convoy->ai) <= 0, convoy->actor, 0, &convoy->actor->ev70);
            ovl0_func_800de144(&convoy->ai);
            func_8004f000(convoy->inst);
            break;
        }
        case 3: {
            f32 dt = *(f32 *)data;
            ConvoyAi *block = convoy->ai->vars;
            s32 i;
            f32 step;

            step = dt * 4.0f;
            for (i = 0; i < 2; i++) {
                if (convoy->recoilTimer[i] < 1.0f) {
                    convoy->recoilTimer[i] += step;
                    if (convoy->recoilTimer[i] > 1.0f) {
                        convoy->recoilTimer[i] = 1.0f;
                        convoy->recoil[i] = 0.0f;
                    } else if (convoy->recoilTimer[i] < 0.2f) {
                        convoy->recoil[i] = convoy->recoilTimer[i] * 5.0f;
                    } else {
                        convoy->recoil[i] = 1.0f - (convoy->recoilTimer[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (convoy->state) {
                case 0:
                    convoy->state = 1;
                case 1:
                    ovl0_func_8009b9b0(convoy, dt, convoy->actor->zones);
                    ovl0_func_800eb59c(convoy->ai, dt);
                    Convoy_UpdateSpin(convoy, dt);
                    ovl0_func_800cff0c(convoy, dt);
                    ovl0_func_800e18a0(convoy->ai, convoy->actor->targetMode1, convoy->actor->targetMode2, dt);
                    ovl0_func_800cf610(convoy, dt);
                    ovl0_func_800cf490(convoy, dt);
                    break;
                case 2: {
                    Vec3 pos;
                    Vec3 vel;
                    ObjBody sw;
                    s32 j;

                    ovl0_func_800cff0c(convoy, dt);
                    switch (convoy->kind) {
                        case 0:
                        case 1: {
                            s32 pieces = (func_80003b60() & 1) + 2;

                            for (j = 0; j < pieces; j++) {
                                func_80066b2c(&pos, &vel, convoy->radius * 0.5f, 0x5A, 0, 0);
                                pos.x += convoy->pos.x + (convoy->fwd.x * convoy->radius) / 1.5f;
                                pos.y += convoy->pos.y + (convoy->fwd.y * convoy->radius) / 1.5f;
                                pos.z += convoy->pos.z + (convoy->fwd.z * convoy->radius) / 1.5f;
                                func_80066e00(&vel, 3.0f, 4.0f);
                                func_80066e84(&pos, &vel, 30.0f, 0.8f, 0.3f);
                                func_80066b2c(&pos, &vel, convoy->radius * 0.5f, 0x5A, 0, 0);
                                pos.x += convoy->pos.x - (convoy->fwd.x * convoy->radius) / 1.5f;
                                pos.y += convoy->pos.y - (convoy->fwd.y * convoy->radius) / 1.5f;
                                pos.z += convoy->pos.z - (convoy->fwd.z * convoy->radius) / 1.5f;
                                func_80066e00(&vel, 3.0f, 4.0f);
                                func_80066e84(&pos, &vel, 30.0f, 0.8f, 0.3f);
                            }
                            func_80068250(convoy, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
                            c_memcpy(&sw, convoy, 0x30);
                            sw.vel.x = convoy->radius * 0.4f;
                            sw.vel.y = convoy->radius * 0.4f;
                            sw.vel.z = convoy->radius * 0.9f;
                            func_800672c0(2, &sw, 0, convoy->radius, convoy->radius * 1.5f, 0.35f);
                            func_80061124(convoy, ovl0_D_800fc560[convoy->kind].halfWidth * convoy->scale * 4.0f, ovl0_D_800fc560[convoy->kind].halfLength * convoy->scale * 1.5f, 0xC);
                            break;
                        }
                        default: {
                            s16 r = func_80003b60();
                            s32 pieces = (s16)(r % 3) + 3;

                            for (j = 0; j < pieces; j++) {
                                func_80066b2c(&pos, &vel, convoy->radius * 0.5f, 0x5A, 0, 0);
                                pos.x += convoy->pos.x;
                                pos.y += convoy->pos.y;
                                pos.z += convoy->pos.z;
                                func_80066e00(&vel, 3.0f, 4.0f);
                                func_80066e84(&pos, &vel, 30.0f, 0.8f, 0.3f);
                            }
                            func_80068250(convoy, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
                            c_memcpy(&sw, convoy, 0x30);
                            sw.vel.x = convoy->radius * 0.8f;
                            sw.vel.y = convoy->radius * 0.4f;
                            sw.vel.z = convoy->radius * 0.8f;
                            func_800672c0(2, &sw, 0, convoy->radius, convoy->radius * 1.5f, 0.35f);
                            func_80061124(convoy, ovl0_D_800fc560[convoy->kind].halfWidth * convoy->scale * 2.5f, ovl0_D_800fc560[convoy->kind].halfLength * convoy->scale * 1.5f, 0xC);
                            break;
                        }
                    }
                    func_80058ba0(convoy, convoy->radius * 5.0f);
                    switch (convoy->kind) {
                        case 0:
                            func_800864bc(0, convoy, &convoy->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
                            break;
                        case 1:
                            func_800864bc(0, convoy, &convoy->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
                            break;
                        case 2:
                            func_800864bc(0, convoy, &convoy->vel, 24.0f, 0.5f, 0, 0x21, 0x7D, 0x50);
                            break;
                        default:
                            break;
                    }
                    func_80036144(obj->id);
                    return 1;
                }
                default:
                    break;
            }
            if (func_8003f0d0(convoy) != 0 || convoy->actor->removeWhenFar == 0) {
                convoy->farTicks = 0;
            } else {
                convoy->farTicks++;
                if (convoy->farTicks > 0x14) {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            ovl0_func_800de180(convoy->ai);
            if (block->glowsType != 0xFF) {
                func_800676e0(&block->glowsType, convoy->inst, *(f32 *)data);
            }
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            ConvoyAi *block = convoy->ai->vars;

            if (block->turnSoundOn != 0) {
                sndUpdateEmitter(block->turnSound, convoy, &convoy->vel, 0x7F);
            }
            if (convoy->engineOn != 0) {
                sndUpdateEmitter(convoy->engine, convoy, &convoy->vel, 0x7F);
            }
            if (func_8004f4f0(args->view, convoy->inst, convoy, convoy->radius) != 0 && block->glowsType != 0xFF) {
                func_80066428(&block->glowsType, convoy->inst, data);
            }
            if (convoy->shadow != NULL) {
                func_80060948(args->drawList, args->view, convoy, convoy->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (ovl0_func_800e3bd8(convoy->ai) > 0) {
                func_8006ad68(data);
                switch (convoy->kind) {
                    case 0:
                        func_800864bc(0, convoy, &convoy->vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
                        break;
                    case 1:
                        func_800864bc(0, convoy, &convoy->vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
                        break;
                    case 2:
                        func_800864bc(0, convoy, &convoy->vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
                        break;
                    default:
                        break;
                }
                if (ovl0_func_800e4368(convoy->ai) == 1 && D_80121709 == 0) {
                    ovl0_func_800e182c(0x1F4);
                }
                if (ovl0_func_800e3c0c(convoy->ai, hit->damage) <= 0) {
                    ConvoyAi *block;
                    convoy->state = 2;
                    func_80035ba0(convoy->objNode, obj);
                    func_80035ba0(convoy->targetNode, obj);
                    func_80035ba0(convoy->sideNode, obj);
                    if (convoy->radarNode != 0xFFFF) {
                        func_80035ba0(convoy->radarNode, obj);
                    }
                    func_80035a54(D_8012a130[0xA], obj);
                    func_8005a334(convoy->actor->ev78, convoy->actor->ev7C, convoy->actor->ev70, convoy->actor->ev74, convoy->actor->ev80, convoy->actor->ev84);
                    ovl0_func_800e4d4c(obj);
                    ovl0_func_800e4510(convoy->ai);
                    ovl0_func_800e4590(obj);
                    block = convoy->ai->vars;
                    if (block->turnSoundOn == 1) {
                        block->turnSoundOn = 0;
                        func_800868bc(block->turnSound);
                    }
                    if (convoy->engineOn == 1) {
                        convoy->engineOn = 0;
                        func_800868bc(convoy->engine);
                    }
                } else if (D_80121740 != 0x14 && hit->shooterId != 0xFFFF && ovl0_func_800e4368(convoy->ai) == 0 && hit->shooterId == (func_800613c4(0) & 0xFFFF) && ovl0_D_800fdc90 < D_80121774) {
                    ovl0_D_800fdc90 = D_80121774 + 20.0f;
                    func_8005b934(0x217, 0x73, 0, 0.0f);
                }
            }
            if (hit->sourceId != 0xFFFF) {
                func_80036144(hit->sourceId);
            }
            break;
        }
        case 9: {
            NoteMsg *note = (NoteMsg *)data;
            AiRec *ai = convoy->ai;
            switch (note->kind) {
                case 1:
                    ovl0_func_800eb640(convoy->ai, *(f32 *)&note->f0, note->f9, note->fA, note->f8, note->f4);
                    break;
                case 2:
                case 3:
                    break;
                case 8:
                    if (ovl0_func_800e3bd8(ai) > 0) {
                        func_80035ba0(convoy->targetNode, obj);
                        convoy->targetNode = func_80035a54(D_8012a130[note->f0 == 1 ? 0x17 : 0x16], obj);
                        func_80035ba0(convoy->sideNode, obj);
                        convoy->sideNode = func_80035a54(D_8012a130[note->f0 == 1 ? 7 : 9], obj);
                        if (convoy->radarNode != 0xFFFF) {
                            func_80035ba0(convoy->radarNode, obj);
                            if (convoy->actor->inRadarList != 0) {
                                convoy->radarNode = func_80035a54(D_8012a130[note->f0 == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        ovl0_func_800e431c(convoy->ai, note->f0);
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
