/* Merged Pure-C TU: ovl0/objects/stormtrooper (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 m[12];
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
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} Shadow;
typedef struct {
    u8 pad0[0x198];
    u16 myId;
} AiRec;
typedef struct {
    u16 baseType;
    u8 pad2[0xE];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x2C];
    s32 condFlag;
    s32 condCounter;
    s32 condCount;
    u8 pad6C[4];
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
    s32 pathNameOfs;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 side;
    s32 inRadarList;
    s32 targetMode;
} TrooperActor;
typedef struct {
    u8 *name;
    u8 *appearObj;
    Vec3 *appearPos;
    TrooperActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u8 pad0[2];
    u8 shape;
    u8 pad3[0xD];
    Vec3 pos;
    f32 radius;
    u8 pad20[8];
    f32 sizeX;
    u8 pad2C[4];
    f32 sizeZ;
} AreaActor;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    u8 pad18[0xC];
    Vec3 vel;
    ModelInst *inst;
    TrooperActor *actor;
    AiRec *ai;
    Shadow *shadow;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    f32 moveSpeed;
    u8 pad5C[4];
    s16 kind;
    s16 animFrame;
    s16 state;
    u8 hasShot;
    s8 farTicks;
    f32 dustTimer;
} TrooperVars;
typedef struct {
    u8 pad0[4];
    TrooperVars *data;
    TrooperVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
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
    u8 padC[0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x24];
} Transform_800da2b0;
typedef struct {
    Transform_800da2b0 tf;
    u8 pad30[8];
    void *unk38;
    u8 pad3C[8];
    f32 unk44;
} Obj_800da2b0;
typedef struct {
    u8 pad0[4];
    Obj_800da2b0 *unk4;
} Wrapper_800da2b0;
typedef struct {
    u8 pad0[0x6C];
    u8 unk6C[0x24];
    f32 unk90;
    u8 pad94[0x0C];
    s32 unkA0;
    u8 padA4[0x08];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    f32 unkB8;
} Sub_800da3d0;
typedef struct {
    u8 pad0[0x34];
    Sub_800da3d0 *unk34;
    s32 unk38;
    u8 pad3C[0x1C];
    f32 unk58;
    f32 unk5C;
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
} Obj_800da3d0;
typedef struct {
    u8 pad0[4];
    Obj_800da3d0 *unk4;
} Wrapper_800da3d0;

extern u8 D_80121709;
extern u8 D_80121733;
extern s32 D_80121740;
extern u8 D_80128c28;
extern s32 D_80128c30[];
extern u8 D_80129470[];
extern u16 D_8012a130[];
extern u16 D_8012a588[];
extern s32 ovl0_D_800fccac;
extern s32 D_801288b4;

extern void heap_free(void *);
extern s32 func_80003b60(void);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void func_80017edc(Mat34 *, f32);
extern void func_80017f78(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 vec3_length(Vec3 *);
extern void hal_VecNormalize(Vec3 *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern GameObj *Obj_Get(u16);
extern AreaActor *Actor_Find(const u8 *);
extern s32 func_8003f0d0(TrooperVars *);
extern void func_8004c3a0(u16, f32);
extern s16 func_8004c418(u16);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, TrooperVars *, f32);
extern void pose_to_mtx34_scaled(Mat34 *, TrooperVars *, f32);
extern void func_800515d8(TrooperVars *, f32, f32, f32);
extern void ion_spark_spawn(TrooperVars *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern f32 World_GetHeight(f32, f32, void *, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, TrooperVars *, Shadow *);
extern void shadow_spawn_static_decal(TrooperVars *, f32, f32, s32);
extern void ovl0_func_8009b9b0(TrooperVars *, f32, u8 *);
extern void ovl0_func_800d8c40(TrooperVars *, f32);
extern void ovl0_func_800d8e00(TrooperVars *, f32);
extern void ovl0_func_800de048(AiRec **, s32, GameObj *, void (*)(GameObj *), void *);
extern void ovl0_func_800de144(AiRec **);
extern void ovl0_func_800de180(AiRec *);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern u8 ovl0_func_800e18a0(AiRec *, s32, s32, f32);
extern u8 ovl0_func_800e217c(AiRec *);
extern u8 ovl0_func_800e226c(AiRec *);
extern void Ai_OnDestroyed(AiRec *, s32, TrooperActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(AiRec *);
extern s32 ovl0_func_800e3c0c(AiRec *, u16);
extern s32 ovl0_func_800e4368(AiRec *);
extern void ovl0_func_800e4510(AiRec *);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4824(AiRec *, f32, f32, s32);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ai_path_attach_ex(AiRec *, AreaActor *, f32, s32, f32, f32, s32);
extern void ovl0_func_800eb3a4(AiRec *, AreaActor *, f32, f32);
extern void ovl0_func_800eb454(AiRec *, f32, f32, f32, f32, f32);
extern void ovl0_func_800eb4a0(AiRec *, AreaActor *, f32, f32);
extern void ovl0_func_800eb550(AiRec *, f32, f32, f32, f32, f32);
extern void AiMove_Update(AiRec *, f32);
extern void ovl0_func_800eb640(AiRec *, f32, u8, u8, u8, s32);
extern void ovl0_func_800eb67c(AiRec *, s32, s32);
extern f64 fabs(f64);
extern void ovl0_func_800e2a60(void *, void *, f32, f32);
extern s32 ovl0_func_800e3340(void *, void *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, void *, void *, s32, f32, f32);
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
s32 ovl0_func_800da2b0(Wrapper_800da2b0 *arg0);
void ovl0_func_800da3d0(Wrapper_800da3d0 *arg0);

static __inline__ void call_4674(TrooperVars *obj, f32 a, f32 b, f32 c, f32 d, s32 (*fn)(GameObj *), s32 e, f32 f, f32 g, f32 k) {
    extern void ovl0_func_800e4674(AiRec *, f32, f32, f32, f32, s32 (*)(GameObj *), s32, f32, f32, f32);

    ovl0_func_800e4674(obj->ai, a, b, c, d, fn, e, f, g, k);
}

static __inline__ void call_4824(TrooperVars *obj, f32 t, f32 x, s32 y) {
    ovl0_func_800e4824(obj->ai, t, x, y);
}

static inline void Trooper_SwapModel(TrooperVars *trooper, s32 run) {
    hob_inst_destroy(trooper->inst);
    trooper->inst = hob_inst_create(run ? "gt_strun" : "gt_stsht");
    Obj_Get(trooper->ai->myId)->inst = trooper->inst;
    pose_to_mtx34_scaled(&trooper->inst->local, trooper, trooper->scale);
}

s32 Trooper_Handler(GameObj *obj, u16 msg, void *data) {
    extern void sndAddEmitter(s32, TrooperVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void Ai_SetMode(AiRec *, s32);

    TrooperVars *trooper = obj->data;

    switch (msg) {
        case 1:
        case 8: {
            TrooperActor *a = (TrooperActor *)data;
            SpawnAltParams *alt = (SpawnAltParams *)data;
            void *altData = (void *)((u32)data | (((u32)data << 1) & 1U));
            const u8 *pathName;
            const char *modelName;
            f32 animRate;
            f32 inv;

            obj->flags |= 0x100;
            {
                u8 fast = D_80121733;
                do {
                    if (fast != 0) {
                        animRate = 12.0f;
                    } else {
                        animRate = 2.4f;
                    }
                } while (0);
            }
            if ((obj->flags & 0x20) == 0) {
                trooper->actor = a;
                trooper->pos.x = a->pos.x;
                trooper->pos.y = a->pos.y;
                trooper->pos.z = a->pos.z;
                pathName = (u8 *)(a->pathNameOfs + (u32)a);
            } else {
                a = alt->cloneParam;
                trooper->actor = a;
                switch (alt->appearObj[2]) {
                    case 3:
                    case 6:
                    case 7:
                        trooper->pos = *alt->appearPos;
                        pathName = alt->name;
                        break;
                    default:
                        trooper->pos.x = 0.0f;
                        trooper->pos.y = 0.0f;
                        trooper->pos.z = 0.0f;
                        pathName = (const u8 *)"-";
                        break;
                }
            }
            switch (a->baseType) {
                case 0x3B:
                    trooper->kind = 0;
                    modelName = "gt_strun";
                    func_8004c3a0(D_8012a588[0], animRate * a->splineSpeed);
                    func_8004c3a0(D_8012a588[1], animRate * a->splineSpeed);
                    break;
                case 0x3C:
                    trooper->kind = 1;
                    modelName = "gt_rprun";
                    func_8004c3a0(D_8012a588[2], animRate * a->splineSpeed);
                    break;
                case 0x3D:
                default:
                    trooper->kind = 2;
                    modelName = "gt_civrun";
                    func_8004c3a0(D_8012a588[4], animRate * a->splineSpeed);
                    break;
                case 0x50:
                    trooper->kind = 3;
                    modelName = "gt_iburun";
                    func_8004c3a0(D_8012a588[6], animRate * a->splineSpeed);
                    break;
            }
            trooper->inst = hob_inst_create(modelName);
            func_800515d8(trooper, a->euler.x, a->euler.y, a->euler.z);
            trooper->vel.x = trooper->vel.y = trooper->vel.z = 0.0f;
            inv = 1.0f / trooper->inst->def->radius;
            trooper->scale = inv * a->scale.x;
            hal_MtxSetScale(&trooper->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            func_80017edc(&trooper->inst->local, a->euler.x);
            func_80017f78(&trooper->inst->local, a->euler.y);
            rot_matrix_angle_fill(&trooper->inst->local, a->euler.z);
            vec3_add_inplace(&trooper->inst->local, trooper->pos.x, trooper->pos.y, trooper->pos.z);
            obj->frame = trooper;
            obj->inst = trooper->inst;
            trooper->objNode = func_80035a54(D_8012a130[0xE], obj);
            trooper->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 0x17 : 0x16], obj);
            trooper->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                trooper->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                trooper->radarNode = 0xFFFF;
            }
            func_80035a54(D_8012a130[0x11], obj);
            trooper->radius = trooper->inst->def->sphereScale * trooper->scale;
            trooper->yaw = 0.0f;
            trooper->pitch = 0.0f;
            trooper->animFrame = 0;
            trooper->farTicks = 0;
            trooper->dustTimer = 0.0f;
            ovl0_func_800de048(&trooper->ai, 0, obj, ovl0_func_800da3d0, msg != 1 ? altData : NULL);
            if (*pathName != '-') {
                AreaActor *linkObj = Actor_Find(pathName);
                switch (linkObj->shape) {
                    case 3:
                        ai_path_attach_ex(trooper->ai, linkObj, trooper->moveSpeed, trooper->actor->pathStart, trooper->actor->liftDist, trooper->actor->liftRoll, 0);
                        ovl0_func_800eb67c(trooper->ai, 4, 0);
                        break;
                    case 7:
                        ovl0_func_800eb3a4(trooper->ai, linkObj, trooper->moveSpeed, 5.0f);
                        ovl0_func_800eb454(trooper->ai, 4.0f, 3.0f, 22.5f, 180.0f, 1.0f);
                        if (obj->flags & 0x20) {
                            Vec3 off;
                            f32 len;

                            trooper->pos.x = linkObj->pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / linkObj->radius));
                            trooper->pos.y = linkObj->pos.y;
                            trooper->pos.z = linkObj->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / linkObj->radius));
                            off.x = trooper->pos.x - linkObj->pos.x;
                            off.y = trooper->pos.y - linkObj->pos.y;
                            off.z = trooper->pos.z - linkObj->pos.z;
                            len = vec3_length(&off);
                            if (len > linkObj->radius) {
                                trooper->pos.x = linkObj->pos.x + (off.x * (linkObj->radius / len));
                                trooper->pos.z = linkObj->pos.z + (off.z * (linkObj->radius / len));
                            }
                            trooper->pos.y = World_GetHeight(trooper->pos.x, trooper->pos.z, &D_80128c28, 0);
                            trooper->fwd.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
                            trooper->fwd.y = 0.0f;
                            trooper->fwd.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
                            hal_VecNormalize(&trooper->fwd);
                        }
                        break;
                    case 6:
                        ovl0_func_800eb4a0(trooper->ai, linkObj, trooper->moveSpeed, 5.0f);
                        ovl0_func_800eb550(trooper->ai, 4.0f, 3.0f, 22.5f, 180.0f, 1.0f);
                        if (obj->flags & 0x20) {
                            trooper->pos.x = (f32)((f64)linkObj->pos.x + fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / linkObj->sizeX))));
                            trooper->pos.z = (f32)((f64)linkObj->pos.z + fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / linkObj->sizeZ))));
                            trooper->pos.y = World_GetHeight(trooper->pos.x, trooper->pos.z, &D_80128c28, 0);
                            trooper->fwd.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
                            trooper->fwd.y = 0.0f;
                            trooper->fwd.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
                            hal_VecNormalize(&trooper->fwd);
                        }
                        break;
                    default:
                        break;
                }
                ovl0_func_800eb67c(trooper->ai, 4, 0);
            }
            trooper->shadow = shadow_mesh_alloc(trooper->scale, trooper->scale, 0xA);
            trooper->shadow->fadeHeight = 1.0f;
            trooper->shadow->heightShift = 0.0f;
            trooper->shadow->maxAlpha = 0.8f;
            break;
        }
        case 2: {
            if (trooper->shadow != NULL) {
                heap_free(trooper->shadow);
            }
            Ai_OnDestroyed(trooper->ai, ovl0_func_800e3bd8(trooper->ai) <= 0, trooper->actor, 0, &trooper->actor->ev70);
            ovl0_func_800de144(&trooper->ai);
            hob_inst_destroy(trooper->inst);
            break;
        }
        case 3: {
            f32 dt = *(f32 *)data;
            if (D_80121740 == 0x14) {
                TrooperActor *a = trooper->actor;
                if ((a->condFlag != 0 && D_80129470[a->condFlag - 1] == 0) || (a->condCounter != 0 && D_80128c30[a->condCounter - 1] < a->condCount)) {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            switch (trooper->state) {
                case 0:
                    trooper->state = 1;
                case 1:
                    trooper->animFrame = func_8004c418(D_8012a588[trooper->kind * 2]);
                    ovl0_func_8009b9b0(trooper, dt, trooper->actor->zones);
                    AiMove_Update(trooper->ai, dt);
                    if (trooper->kind == 0) {
                        if (D_80121733 != 0) {
                            if (trooper->animFrame >= 2) {
                                if (ovl0_func_800e18a0(trooper->ai, trooper->actor->targetMode, 6, dt) != 0) {
                                    trooper->state = 1;
                                }
                                ovl0_func_800d8e00(trooper, dt);
                                ovl0_func_800d8c40(trooper, dt);
                            }
                        } else {
                            trooper->dustTimer += dt;
                            if (trooper->dustTimer >= 1.0f) {
                                trooper->dustTimer -= 1.0f;
                                if (ovl0_func_800e18a0(trooper->ai, trooper->actor->targetMode, 6, dt) != 0) {
                                    trooper->state = 1;
                                }
                                ovl0_func_800d8e00(trooper, dt);
                                ovl0_func_800d8c40(trooper, dt);
                            }
                        }
                    }
                    break;
                case 3:
                    trooper->animFrame = func_8004c418(D_8012a588[0]);
                    if (trooper->animFrame == 0) {
                        Trooper_SwapModel(trooper, 0);
                        trooper->state = 4;
                        trooper->hasShot = 0;
                    } else {
                        ovl0_func_8009b9b0(trooper, dt, trooper->actor->zones);
                        AiMove_Update(trooper->ai, dt);
                    }
                    break;
                case 4:
                    trooper->animFrame = func_8004c418(D_8012a588[1]);
                    if (trooper->animFrame == 0 && trooper->hasShot == 1) {
                        Trooper_SwapModel(trooper, 1);
                        trooper->state = 1;
                    } else if (trooper->animFrame == 4) {
                        if (ovl0_func_800e217c(trooper->ai) == 1 && ovl0_func_800e226c(trooper->ai) == 1) {
                            call_4674(trooper, 1.0f, 0.0f, 1.0f, 0.0f, ovl0_func_800da2b0, 0, 10.0f, 15.0f, 0.0f);
                            call_4824(trooper, dt, 0.0f, 0);
                        }
                        trooper->hasShot = 1;
                    }
                    break;
                case 2:
                    ion_spark_spawn(trooper, trooper->radius * 3.0f);
                    sndAddEmitter(0, trooper, &trooper->vel, 24.0f, 0.5f, 0, 0x4D, 0x78, 0x3C);
                    func_80036144(obj->id);
                    return 1;
                default:
                    break;
            }
            if (trooper->actor->removeWhenFar == 0 || func_8003f0d0(trooper) != 0) {
                trooper->farTicks = 0;
            } else {
                trooper->farTicks++;
                if (trooper->farTicks > 0x14) {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            ovl0_func_800de180(trooper->ai);
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            pose_to_mtx34_scaled(&trooper->inst->local, trooper, trooper->scale);
            Model_Draw(args->view, trooper->inst, trooper, trooper->radius);
            if (trooper->shadow != NULL) {
                shadow_mesh_submit(args->drawList, args->view, trooper, trooper->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (ovl0_func_800e3bd8(trooper->ai) > 0) {
                sndAddEmitter(0, trooper, &trooper->vel, 24.0f, 0.5f, 0, 0xB, 0x78, 0x3C);
                if (ovl0_func_800e4368(trooper->ai) == 1 && D_80121709 == 0) {
                    ovl0_func_800e182c(0x1F4);
                }
                if (ovl0_func_800e3c0c(trooper->ai, hit->damage) <= 0) {
                    trooper->state = 2;
                    func_80035ba0(trooper->objNode, obj);
                    func_80035ba0(trooper->targetNode, obj);
                    func_80035ba0(trooper->sideNode, obj);
                    if (trooper->radarNode != 0xFFFF) {
                        func_80035ba0(trooper->radarNode, obj);
                    }
                    func_80035a54(D_8012a130[0xA], obj);
                    func_8005a334(trooper->actor->ev78, trooper->actor->ev7C, trooper->actor->ev70, trooper->actor->ev74, trooper->actor->ev80, trooper->actor->ev84);
                    ovl0_func_800e4d4c(obj);
                    ovl0_func_800e4510(trooper->ai);
                    ovl0_func_800e4590(obj);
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
                    ovl0_func_800eb640(trooper->ai, *(f32 *)&note->f0, note->f9, note->fA, note->f8, note->f4);
                    break;
                case 8:
                    if (ovl0_func_800e3bd8(trooper->ai) > 0) {
                        func_80035ba0(trooper->targetNode, obj);
                        trooper->targetNode = func_80035a54(D_8012a130[note->f0 == 1 ? 0x17 : 0x16], obj);
                        func_80035ba0(trooper->sideNode, obj);
                        trooper->sideNode = func_80035a54(D_8012a130[note->f0 == 1 ? 7 : 9], obj);
                        if (trooper->radarNode != 0xFFFF) {
                            func_80035ba0(trooper->radarNode, obj);
                            if (trooper->actor->inRadarList != 0) {
                                trooper->radarNode = func_80035a54(D_8012a130[note->f0 == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(trooper->ai, note->f0);
                    }
                    break;
                case 9:
                    sndAddEmitter(0, trooper, &trooper->vel, 24.0f, 0.5f, 0, 0x4D, 0x78, 0x3C);
                    func_8005a334(trooper->actor->ev78, trooper->actor->ev7C, trooper->actor->ev70, trooper->actor->ev74, trooper->actor->ev80, trooper->actor->ev84);
                    shadow_spawn_static_decal(trooper, trooper->scale, trooper->scale, 0xC);
                    func_80036144(obj->id);
                    return 1;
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

s32 ovl0_func_800da2b0(Wrapper_800da2b0 *arg0) {
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);

    Obj_800da2b0 *s0 = arg0->unk4;
    Transform_800da2b0 sp28;
    f32 sp58;
    u8 res;

    sp28 = s0->tf;
    sp28.y -= s0->unk44 * 2.4f;
    ovl0_func_800e2a60(s0->unk38, &sp28, 10.0f, 45.0f);
    res = ovl0_func_800e3340(s0->unk38, &sp28, 0, &sp58);
    if (res == 1) {
        ovl0_func_800e4ab8(s0->unk38, 6, &sp28, &ovl0_D_800fccac, res, 10.0f, sp58);
        sndAddEmitter(0, s0, (u8 *)s0 + 0x24, 12.0f, 0.8f, 0, 0x1C, 0x6E, 0x28);
    }
    return 0;
}

void ovl0_func_800da3d0(Wrapper_800da3d0 *arg0) {
    extern void Ai_SetMode(s32, s32);
    extern s32 ovl0_func_800e4674(s32, f32, f32, f32, f32, void *, s32, f32, f32, f32);

    Obj_800da3d0 *s0 = arg0->unk4;

    s0->unk64 = 0;
    s0->unk58 = s0->unk34->unk90;
    s0->unk5C = 10.0f;
    ovl0_func_800e3b5c(s0->unk38, s0->unk34->unk6C, s0->unk34);
    Ai_SetMode(s0->unk38, s0->unk34->unkA0);
    if (s0->unk60 == 0) {
        Sub_800da3d0 *p = (Sub_800da3d0 *)((u32)(D_801288b4 * 4) + (u32)s0->unk34);
        ai_target_cone_init(s0->unk38, p->unkAC, p->unkB0, p->unkB4, p->unkB8);
        ovl0_func_800e4674(s0->unk38, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&ovl0_func_800da2b0, 0, 10.0f, 15.0f, 0.0f);
    }
}
