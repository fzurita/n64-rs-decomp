/* @rodata_base_mod8 4 */
extern float fabsf(float);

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
    u8 pad8[0x10];
    void *rootNode;
    u8 pad1C[0xC];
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
    u8 pad0[4];
    f32 offsFwd;
    u8 pad8[8];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} ShadowObj;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x6C - 0x34];
    s32 health[1];
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 side;
    s32 in_radar;
    s32 wreck;
    s32 targetMode1;
    s32 targetMode2;
} AtstActor;

typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;

typedef struct {
    u8 *name;
    AppearObj *appearObj;
    Vec3f *appearPos;
    AtstActor *cloneParam;
} SpawnAltParams;

typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
    Vec3f *pos;
} HitMsg;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DrawArg;

typedef struct {
    union {
        s32 i;
        f32 f;
    } u;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;

typedef struct {
    u8 pad0[0x28];
    Mat3x4 view;
} ViewportCam;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    AtstActor *actor;
    s32 ai;
    ModelNode *tnode_Body;
    ModelNode *tnode_Guns;
    NodeInfo *headInfo;
    NodeInfo *gunsInfo;
    ShadowObj *shadow;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    u8 pad60[4];
    f32 flash;
    f32 recoil;
    f32 gunHeight;
    u16 objNode;
    u16 targetNode;
    u16 pad74;
    u16 sideNode;
    u16 radarNode;
    u16 center;
    u16 pad7C;
    s16 clip;
    void *animData[3];
    s32 animObj;
    s32 animTrack;
    f32 phase;
    f32 clipLength;
    f32 stride;
    f32 waitTime;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 request;
    f32 soundPhase;
    f32 nextSound;
    s32 turnSound;
    u8 padB8[0xF8 - 0xB8];
    u8 turnSoundOn;
    u8 farTicks;
    u8 state;
    s8 soundIndex;
} AtstVars;

typedef struct {
    u8 pad0[4];
    AtstVars *data;
    AtstVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern void func_8000227c(void *);
extern s16 func_80003b60(void);
extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);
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
extern void c_memcpy(void *, void *, s32);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern u16 func_80036ab4(u16, Vec3f *);
extern void *func_8003eed8(u8 *);
extern s32 func_8003f0d0(AtstVars *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(s32, ModelInst *, AtstVars *, f32);
extern s32 func_80050c70(s32, ModelInst *, AtstVars *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, NodeInfo **);
extern void func_800511d4(ModelInst *);
extern void func_800513b0(Mat3x4 *, AtstVars *, f32);
extern void func_800515d8(AtstVars *, f32, f32, f32);
extern void func_80058ba0(Vec3f *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern s32 func_8005d7a0(Vec3f *, Vec3f *, void *, s32);
extern ShadowObj *func_80060798(f32, f32, s32);
extern void func_80060948(s32, s32, AtstVars *, ShadowObj *);
extern void func_8006ad68(void *);
extern void func_8006c0a0(Vec3f *, u16, f32, s32);
extern s32 func_8007a540(void *, void *);
extern void func_8007a73c(s32);
extern s32 func_8007a858(s32, s32);
extern void func_8007a8e0(s32);
extern void func_8007aa48(s32, f32);
extern void func_8007ac98(s32, f32);
extern void func_8007aea8(s32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void ovl0_func_8009b9b0(AtstVars *, f32, u8 *);
extern void ovl0_func_800c0870(AtstVars *, f32, s32);
extern void ovl0_func_800c0b5c(AtstVars *, f32);
extern void ovl0_func_800c11e8(AtstVars *);
extern void ovl0_func_800c1670(AtstVars *);
extern void ovl0_func_800c44cc(void);
extern void ovl0_func_800de048(s32 *, s32, GameObj *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern u8 ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e226c(s32);
extern void ovl0_func_800e3968(s32, s32, AtstActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4824(s32, f32, f32, s32);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eb004(s32, void *, f32, s32, f32, f32, f32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb640(s32, f32, u8, u8, s32, s32);
extern void ovl0_func_800eb67c(s32, s32, s32);
extern void *ovl0_func_800eba00(const char *);

extern const char ovl0_D_80098170[];
extern s32 ovl0_D_800fc270;
extern s32 ovl0_D_800fc278;
extern f32 ovl0_D_800fc294[];
extern u8 D_80121709;
extern u8 D_80121733[1];
extern s32 D_801288b4;
extern s32 D_80128c28;
extern ViewportCam *D_801298ec;
extern u16 D_8012a130[];
extern u16 D_8012a144;

static __inline__ void update_timers(AtstVars *atst, f32 step) {
    if (atst->flash < 1.0f) {
        atst->flash += step;
        if (atst->flash > 1.0f) {
            atst->flash = 1.0f;
            atst->recoil = 0.0f;
        } else if (atst->flash < 0.2f) {
            atst->recoil = atst->flash * 5.0f;
        } else {
            atst->recoil = 1.0f - (atst->flash - 0.2f) * 1.25f;
        }
    }
}

static __inline__ s32 update_follow(AtstVars *atst) {
    s32 ret = 0;
    if (ovl0_func_800e217c(atst->ai) == 1) {
        ObjBody saved;
        Mat3x4 m;
        saved = atst->body;
        func_80018128(&m, atst->pitch);
        func_80017f78(&m, atst->yaw);
        func_80013e38(&m, &saved.fwd, &atst->body.fwd);
        func_80013e38(&m, &saved.up, &atst->body.up);
        if (ovl0_func_800e226c(atst->ai) == 1) {
            ret = 1;
        }
        atst->body = saved;
    }
    return ret;
}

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

s32 ovl0_func_800c17e0(GameObj *arg0, u16 arg1, void *arg2) {
    AtstVars *atst = arg0->data;

    switch (arg1) {
    case 1:
    case 8: {
        AtstActor *a = (AtstActor *)arg2;
        SpawnAltParams *alt = (SpawnAltParams *)arg2;
        u8 *pathName;
        s32 health;
        f32 inv;

        arg0->flags |= 0x100;
        if ((arg0->flags & 0x20) == 0) {
            atst->actor = a;
            atst->body.pos.x = a->pos.x;
            atst->body.pos.y = a->pos.y;
            atst->body.pos.z = a->pos.z;
            pathName = (u8 *)((u32)a->path_off + (u32)a);
        } else {
            a = alt->cloneParam;
            atst->actor = a;
            if (alt->appearObj->noHealth == 3) {
                atst->body.pos = *alt->appearPos;
                pathName = alt->name;
            } else {
                atst->body.pos.x = 0.0f;
                atst->body.pos.y = 0.0f;
                atst->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        health = *(s32 *)((u32)(D_801288b4 * 4) + (u32)atst->actor + 0x6C);
        atst->inst = func_8004e714((health > 0) ? "atst" : ovl0_D_80098170);
        atst->inst->lodDist = (D_80121733[0] != 0) ? (void *)&ovl0_D_800fc270 : (void *)&ovl0_D_800fc278;
        func_800515d8(atst, a->rot.x, a->rot.y, a->rot.z);
        atst->body.vel.x = atst->body.vel.y = atst->body.vel.z = 0.0f;
        inv = 1.0f / atst->inst->def->radius;
        atst->scale = inv * a->scale.x;
        atst->gunHeight = (atst->scale / 0.25f) * -0.520477f;
        func_800180f0(&atst->inst->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&atst->inst->mat, a->rot.x);
        func_80017f78(&atst->inst->mat, a->rot.y);
        func_80018014(&atst->inst->mat, a->rot.z);
        func_80017e4c(&atst->inst->mat, atst->body.pos.x, atst->body.pos.y, atst->body.pos.z);
        arg0->frame = atst;
        arg0->inst = atst->inst;
        if (health > 0) {
            Vec3f off;
            atst->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
            atst->targetNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
            atst->tnode_Body = func_80050c98(atst->inst, "atst_hed", &atst->headInfo);
            atst->tnode_Guns = func_80050c98(atst->inst, "atst_chn", &atst->gunsInfo);
            atst->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
            if (a->in_radar != 0) {
                atst->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
            } else {
                atst->radarNode = 0xFFFF;
            }
            off.x = 0.0f * atst->scale;
            off.y = -1.8f * atst->scale;
            off.z = 0.0f * atst->scale;
            atst->center = func_80036ab4(arg0->id, &off);
        } else {
            func_80035a54(D_8012a130[0x14 / 2], arg0);
            atst->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
            atst->center = 0xFFFF;
        }
        atst->radius = atst->inst->def->sphereScale * atst->scale;
        atst->yaw = 0.0f;
        atst->pitch = 0.0f;
        atst->farTicks = 0;
        atst->turnSoundOn = 0;
        atst->shadow = func_80060798(atst->scale * 0.7f, atst->scale * 0.9f, 0xA);
        atst->shadow->fadeHeight = 1.0f;
        atst->shadow->offsFwd = atst->scale * -0.65f;
        atst->shadow->heightShift = 0.0f;
        atst->shadow->maxAlpha = 0.6f;
        ovl0_func_800de048(&atst->ai, 0, arg0, ovl0_func_800c44cc, (arg1 != 1) ? (void *)alt : NULL);
        if (health > 0) {
            if (*pathName != '-') {
                ovl0_func_800eb004(atst->ai, func_8003eed8(pathName), atst->actor->splineSpeed, atst->actor->pathStart,
                                   atst->actor->liftDist, atst->actor->liftRoll, 0.0f);
                ovl0_func_800eb67c(atst->ai, 7, 0);
            }
            atst->clip = 0;
            atst->stride = 0.5f / atst->scale;
            atst->soundPhase = 0.0f;
            atst->nextSound = ovl0_D_800fc294[0];
            atst->soundIndex = 0;
            atst->request = 0;
            atst->animData[0] = ovl0_func_800eba00("imp_stuff/atst_walk");
            atst->animData[1] = ovl0_func_800eba00("imp_stuff/atst_start");
            atst->animData[2] = ovl0_func_800eba00("imp_stuff/atst_stop");
            atst->animObj = func_8007a540(atst->inst->rootNode, atst->animData[atst->clip]);
            atst->animTrack = func_8007a858(atst->animObj, 0);
            atst->phase = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f);
            atst->clipLength = 1.0f / (atst->actor->splineSpeed * atst->stride);
            func_8007ac98(atst->animObj, atst->clipLength);
            func_8007aa48(atst->animObj, 0.0f);
        } else {
            atst->animData[2] = NULL;
            atst->animData[1] = NULL;
            atst->animData[0] = NULL;
        }
        break;
    }
    case 2:
        if (atst->animData[0] != NULL) {
            atst->animData[0] = NULL;
            func_8007a8e0(atst->animTrack);
            func_8007a73c(atst->animObj);
        }
        if (atst->turnSoundOn == 1) {
            atst->turnSoundOn = 0;
            func_800868bc(&atst->turnSound);
        }
        if (atst->shadow != NULL) {
            func_8000227c(atst->shadow);
        }
        if (atst->center != 0xFFFF) {
            func_80036144(atst->center);
            atst->center = 0xFFFF;
        }
        if ((arg0->flags & 0x20) == 0) {
            ovl0_func_800e3968(atst->ai, atst->actor->wreck != 0, atst->actor, 0, atst->actor->destroyed);
        } else {
            ovl0_func_800e3968(atst->ai, ovl0_func_800e3bd8(atst->ai) <= 0, atst->actor, 0, atst->actor->destroyed);
        }
        ovl0_func_800de144(&atst->ai);
        func_8004f000(atst->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        update_timers(atst, dt * 4.0f);
        switch (atst->state) {
        case 0:
            atst->state = 1;
        case 1:
            switch (atst->clip) {
            case 0:
                ovl0_func_8009b9b0(atst, dt, atst->actor->zones);
                ovl0_func_800eb59c(atst->ai, dt);
                atst->phase += dt / atst->clipLength;
                if (atst->phase > 1.0f) {
                    atst->phase -= 1.0f;
                    if (atst->request != 0) {
                        ovl0_func_800c1670(atst);
                    }
                }
                ovl0_func_800c0870(atst, dt, 0);
                break;
            case 1:
                ovl0_func_8009b9b0(atst, dt, atst->actor->zones);
                ovl0_func_800eb59c(atst->ai, dt);
                atst->phase += dt / atst->clipLength;
                if (atst->phase > 1.0f) {
                    atst->phase -= 1.0f;
                    atst->request = 3;
                    ovl0_func_800c1670(atst);
                }
                ovl0_func_800c0870(atst, dt, 0);
                break;
            case 2:
                if (atst->phase < 1.0f) {
                    atst->phase += dt / atst->clipLength;
                    if (atst->phase >= 1.0f) {
                        atst->phase = 1.0f;
                        ovl0_func_800eb640(atst->ai, atst->waitTime, atst->waitFlag, atst->waitFlagValue,
                                           atst->waitCounter, atst->waitCount);
                    } else if (atst->phase < 0.25f) {
                        ovl0_func_8009b9b0(atst, dt, atst->actor->zones);
                        ovl0_func_800eb59c(atst->ai, dt);
                        ovl0_func_800c0870(atst, dt, 0);
                    }
                } else {
                    ovl0_func_800eb59c(atst->ai, dt);
                    if (atst->request != 0) {
                        ovl0_func_800c1670(atst);
                    }
                }
                break;
            default:
                break;
            }
            func_8007aa48(atst->animObj, atst->phase * atst->clipLength);
            if (ovl0_func_800e18a0(atst->ai, atst->actor->targetMode1, atst->actor->targetMode2, dt) != 0) {
                atst->state = 1;
            }
            ovl0_func_800c0b5c(atst, dt);
            if (update_follow(atst) == 1) {
                ovl0_func_800e4824(atst->ai, dt, 0.0f, 0);
            }
            break;
        case 3:
            func_80036144(arg0->id);
            return 1;
        case 2:
        default:
            break;
        }
        if (atst->actor->removeWhenFar == 0 || func_8003f0d0(atst) != 0) {
            atst->farTicks = 0;
        } else {
            atst->farTicks++;
            if (atst->farTicks > 0x14) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        ovl0_func_800de180(atst->ai);
        break;
    }
    case 4: {
        DrawArg *args = (DrawArg *)arg2;
        if (func_80050c70(args->f0, atst->inst, atst, atst->radius) != 0) {
            if (atst->state != 2) {
                Mat3x4 rot;
                Mat3x4 node;
                Vec3f target;
                Vec3f from;
                Vec3f delta;
                Mat3x4 *m;
                NodeInfo *info;

                target.x = atst->body.pos.x - (atst->body.fwd.x * atst->scale * 0.3f);
                target.y = atst->body.pos.y - (atst->scale * 2.6f);
                target.z = atst->body.pos.z - (atst->body.fwd.z * atst->scale * 0.3f);
                m = &D_801298ec->view;
                from.x = m->m[9];
                from.y = m->m[10];
                from.z = m->m[11];
                delta.x = target.x - from.x;
                delta.y = target.y - from.y;
                delta.z = target.z - from.z;
                if (func_8005d7a0(&from, &delta, &D_80128c28, 0) == 0) {
                    func_8007aea8(atst->animObj);
                }
                m = &atst->tnode_Body->mat;
                func_80018128(&rot, -atst->pitch);
                func_80017f78(&rot, atst->yaw);
                c_memcpy(&node, m, 0x30);
                func_80013c14(&node, &rot, m);

                m = &atst->tnode_Guns->mat;
                info = atst->gunsInfo;
                node_mtx_begin(m, info);
                func_80017e4c(m, 0.0f, 0.0f, atst->recoil * 8.0f);
                node_mtx_end(m, info);
            }
            if (atst->turnSoundOn != 0) {
                sndUpdateEmitter(&atst->turnSound, &atst->body.pos, &atst->body.vel, 0x64);
            }
            func_800513b0(&atst->inst->mat, atst, atst->scale);
            func_8004f4f0(args->f0, atst->inst, atst, atst->radius);
        } else {
            if (atst->turnSoundOn != 0) {
                sndUpdateEmitter(&atst->turnSound, &atst->body.pos, &atst->body.vel, 0x64);
            }
            func_800511d4(atst->inst);
            func_800513b0(&atst->inst->mat, atst, atst->scale);
        }
        if (atst->shadow != NULL) {
            func_80060948(args->f8, args->f0, atst, atst->shadow);
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (atst->state == 2) {
            if (hit->pos != NULL) {
                f32 size = 0.15f;
                if (hit->type != 0xC) {
                    func_80058ba0(hit->pos, size);
                } else {
                    func_8006c0a0(hit->pos, 0xFFFF, size, 0);
                }
            }
        } else {
            func_8006ad68(hit);
        }
        if (ovl0_func_800e3bd8(atst->ai) > 0) {
            func_800864bc(0, &atst->body.pos, &atst->body.vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            if (ovl0_func_800e4368(atst->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(atst->ai, hit->damage) <= 0) {
                ovl0_func_800c11e8(atst);
                if (atst->shadow != NULL) {
                    func_8000227c(atst->shadow);
                }
                atst->shadow = NULL;
                func_80035ba0(atst->targetNode, arg0);
                func_80035ba0(atst->sideNode, arg0);
                if (atst->radarNode != 0xFFFF) {
                    func_80035ba0(atst->radarNode, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(atst->actor->destroyed[2], atst->actor->destroyed[3], atst->actor->destroyed[0],
                              atst->actor->destroyed[1], atst->actor->destroyed[4], atst->actor->destroyed[5]);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4510(atst->ai);
                ovl0_func_800e4590(arg0);
                if (atst->center != 0xFFFF) {
                    func_80036144(atst->center);
                    atst->center = 0xFFFF;
                }
                if (atst->turnSoundOn == 1) {
                    atst->turnSoundOn = 0;
                    func_800868bc(&atst->turnSound);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 9: {
        NoteMsg *ev = (NoteMsg *)arg2;
        switch (ev->kind) {
        case 1:
            atst->waitFlag = ev->f9;
            atst->waitFlagValue = ev->fA;
            atst->waitCounter = ev->f8;
            atst->waitCount = ev->f4;
            atst->waitTime = ev->u.f;
            atst->request = 1;
            break;
        case 2:
            atst->clipLength = 1.0f / (ev->u.f * atst->stride);
            func_8007ac98(atst->animObj, atst->clipLength);
            break;
        case 3:
            atst->request = 2;
            break;
        case 8:
            if (ovl0_func_800e3bd8(atst->ai) > 0) {
                func_80035ba0(atst->targetNode, arg0);
                atst->targetNode = func_80035a54(D_8012a130[(ev->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(atst->sideNode, arg0);
                atst->sideNode = func_80035a54(D_8012a130[(ev->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (atst->radarNode != 0xFFFF) {
                    func_80035ba0(atst->radarNode, arg0);
                    if (atst->actor->in_radar != 0) {
                        atst->radarNode = func_80035a54(D_8012a130[(ev->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                ovl0_func_800e431c(atst->ai, ev->u.i);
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
