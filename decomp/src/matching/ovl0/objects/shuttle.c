/* Merged Pure-C TU: ovl0/objects/shuttle (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x6C];
    u8 f6C[0x50];
    f32 fBC;
    u8 padC0[8];
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 fE0;
    u8 padE4[0xF0 - 0xE4];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} Cfg;
typedef struct {
    u8 pad0[0x34];
    Cfg *cfg;
    void *ai;
    u8 pad3C[0x5C - 0x3C];
    s16 f5C;
    s16 f5E;
    u8 pad60[0xC5 - 0x60];
    u8 type;
} EnemyData;
typedef struct {
    u32 pad0;
    EnemyData *data;
} GameObj;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *unk38;
    u8 pad3C[0x5C - 0x3C];
    s16 unk5C;
    s16 pad5E;
    f32 unk60;
} AiObj;
typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *unk38;
    u8 pad3C[0x5C - 0x3C];
    s16 unk5C;
    s16 pad5E;
    f32 unk60;
    u8 pad64[0xC5 - 0x64];
    u8 unkC5;
} AiObj_u2;
typedef struct {
    s32 pad0;
    AiObj_u2 *obj;
} AiWrap_u2;
typedef struct {
    s16 f0;
    s16 f2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s8 f14;
    u8 pad15[0x0B];
} Msg58;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;
typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;
typedef struct {
    Vec3f pos;
    u8 padC[0x2C];
    ObjAI *ai;
    u8 pad3C[0x10];
    f32 radius;
    u8 pad50[0xE];
    s16 state;
    u8 pad60[0x10];
    Vec3f spin_axis;
    f32 spin_speed;
    u8 pad80[0xC5 - 0x80];
    u8 unkC5;
} ShipObj;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DrawArg;
typedef struct {
    f32 q[4];
} Quat;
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
    u16 flags;
    u8 padA[0x28 - 0xA];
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
    u16 baseType;
    u8 pad2[0xE];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x70 - 0x34];
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 followFlag40;
    s32 followFlag80;
    s32 follow_a8;
    s32 follow_ac;
    s32 wingsOpen;
    s32 resetBlend;
    s32 pathFlag;
    s32 side;
    s32 in_radar;
    s32 targetMode;
    s32 targetMode2;
    u8 padCC[0xE8 - 0xCC];
    f32 shellRange[1];
    f32 shellCone[1];
} ShuttleActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    u8 *name;
    AppearObj *appearObj;
    Vec3f *appearPos;
    ShuttleActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    Vec3f *pos;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
        u8 *str;
        struct {
            u16 sourceId;
            u16 damage;
        } hit;
    } u;
    union {
        s32 i;
        f32 f;
    } p1;
    union {
        f32 f;
        struct {
            u8 f8;
            u8 f9;
            u8 fA;
        } w;
    } p2;
    u8 padC[0x18 - 0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    ShuttleActor *actor;
    s32 ai;
    ModelNode *tnode_Wing1;
    ModelNode *tnode_Wing2;
    NodeInfo *wing1Info;
    NodeInfo *wing2Info;
    f32 radius;
    f32 scale;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    u16 pad5C;
    s16 state;
    f32 wingAngle;
    f32 wingPhase;
    f32 wingRate;
    s32 farTicks;
    Vec3f tumbleAxis;
    f32 tumbleRate;
    s32 engine;
    u8 pad84[0xC4 - 0x84];
    u8 engineOn;
    u8 kind;
    u8 padC6[2];
    u8 glows;
} ShuttleVars;
typedef struct {
    u8 pad0[4];
    ShuttleVars *data;
    ShuttleVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj_u5;

extern s32 D_801288b4;
extern s32 ovl0_D_800fc440;
extern s32 ovl0_D_800fc44c;
extern s32 ovl0_D_800fc458;
extern s32 ovl0_D_800fc464;
extern u8 D_80121709;
extern s32 D_80128c28;
extern u16 D_8012a130[];
extern u16 D_8012a144;

extern s32 ovl0_func_800e3b5c(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ovl0_func_800e4674(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern s16 ovl0_func_800e44ec(void *);
extern f64 fabs(f64);
extern void c_memcpy(void *, void *, s32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern void func_80063f90(u16, ShipObj *, f32, f32, f32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_800686d8(ShipObj *, u16, f32, f32, s32, f32);
extern f32 __cosf(f32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern u16 func_80035a54(u16, GameObj_u5 *);
extern void func_80035ba0(u16, GameObj_u5 *);
extern void func_80036144(u16);
extern Vec3f *Obj_GetFrame(u16);
extern void *Actor_Find(u8 *);
extern s32 func_8003f0d0(ShuttleVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(s32, ModelInst *, ShuttleVars *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, NodeInfo **);
extern void pose_to_mtx34_scaled(Mat3x4 *, ShuttleVars *, f32);
extern void func_800515d8(ShuttleVars *, f32, f32, f32);
extern void explosion_spawn_tiny(Vec3f *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern f32 World_GetHeight(f32, f32, void *, s32);
extern void func_80065e08(u8 *, ModelInst *);
extern void func_80066428(u8 *, ModelInst *, void *);
extern void func_80066f18(Vec3f *, s32, s32, f32, f32);
extern void Sfx_FreeGlows(u8 *, ModelInst *);
extern void func_800676e0(u8 *, ModelInst *, f32);
extern void Sfx_SpawnSmokePuff(Vec3f *, f32, f32);
extern void func_8006c2b4(Vec3f *, s32, Vec3f *, f32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void ovl0_func_8009b9b0(ShuttleVars *, f32, u8 *);
extern void ovl0_func_800de048(s32 *, s32, GameObj_u5 *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj_u5 *, void *);
extern void ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e226c(s32);
extern u8 ovl0_func_800e2664(s32, f32, f32);
extern void Ai_OnDestroyed(s32, s32, ShuttleActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4590(GameObj_u5 *);
extern void ovl0_func_800e4824(s32, f32, f32, s32);
extern void ovl0_func_800e4d4c(GameObj_u5 *);
extern void ovl0_func_800e75b0(s32, u8 *, f32, s32, s32);
extern void ai_path_attach_ex(s32, void *, f32, s32, f32, f32, f32);
extern void AiMove_Update(s32, f32);
extern void ovl0_func_800eb640(s32, f32, u8, u8, s32, s32);
extern void ovl0_func_800eb67c(s32, u16, u16);
extern void ai_path_trigger_pitch_up(s32);
extern f32 ovl0_func_800eb774(s32);
extern void ai_path_apply_impulse(s32, Vec3f *);
extern u8 ovl0_func_800eb8f0(s32, f32, s32);
s32 ovl0_func_800c4850(AiWrap *arg0, s32 arg1);
s32 ovl0_func_800c49ec(AiWrap_u2 *arg0, s32 arg1);
s32 ovl0_func_800c4bb0(AiWrap *arg0);

void ovl0_func_800c4610(GameObj *arg0) {
    extern void Ai_SetMode(void *, f32);

    EnemyData *s = arg0->data;
    Cfg *cfg = s->cfg;
    Cfg *dcfg;

    s->f5E = 0;
    s->f5C = 0;
    ovl0_func_800e3b5c(s->ai, cfg->f6C, cfg);
    Ai_SetMode(s->ai, s->cfg->fBC);

    switch (s->type) {
        case 0:
            dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)cfg);
            ai_target_cone_init(s->ai, dcfg->fC8, dcfg->fCC, dcfg->fC8, dcfg->fCC);
            ovl0_func_800e4674(s->ai, cfg->fD0, cfg->fD4, cfg->fD8, cfg->fDC, ovl0_func_800c4850, 0, 10.0f, 15.0f, 0.0f);
            break;
        case 1:
            dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)cfg);
            ai_target_cone_init(s->ai, dcfg->fC8, dcfg->fCC, dcfg->fC8, dcfg->fCC);
            ovl0_func_800e4674(s->ai, cfg->fD0, cfg->fD4, cfg->fD8, cfg->fDC, ovl0_func_800c49ec, 0, 10.0f, 15.0f, 0.0f);
            break;
        case 2:
            dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)cfg);
            ai_target_cone_init(s->ai, dcfg->fCC, dcfg->fD0, dcfg->fCC, dcfg->fD0);
            ovl0_func_800e4674(s->ai, cfg->fD4, cfg->fD8, cfg->fDC, cfg->fE0, ovl0_func_800c49ec, 0, 10.0f, 15.0f, 0.0f);
            ovl0_func_800e4674(s->ai, cfg->fF0, cfg->fF4, cfg->fF8, cfg->fFC, ovl0_func_800c4bb0, 1, 5.0f, 50.0f, 0.0f);
            break;
    }
}

s32 ovl0_func_800c4850(AiWrap *arg0, s32 arg1) {
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    Mat3x4 mat;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    if (obj->unk60 < 90.0f) {
        return 0;
    }
    if (obj->unk5C == 0) {
        if (arg1 == 0) {
            hob_inst_get_hardpoint(obj->model, "a_c", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(obj->unk38, 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(obj->model, "a_c", 1, &mat, 0, 0);
            obj->unk5C ^= 1;
        }
    } else {
        if (arg1 == 0) {
            hob_inst_get_hardpoint(obj->model, "b_d", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(obj->unk38, 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(obj->model, "b_d", 1, &mat, 0, 0);
            obj->unk5C ^= 1;
        }
    }
    val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xE0);
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, 10.0f, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc440, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x47, 0x6E, 0x28);
        return 0;
    }
    return 0;
}

s32 ovl0_func_800c49ec(AiWrap_u2 *arg0, s32 arg1) {
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    Mat3x4 mat;
    f32 spd;
    AiObj_u2 *obj = arg0->obj;
    f32 val;

    if (obj->unk60 < 70.0f) {
        return 0;
    }
    if (obj->unk5C == 0) {
        if (arg1 == 0) {
            hob_inst_get_hardpoint(obj->model, "a_b", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(obj->unk38, 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(obj->model, "a_b", 1, &mat, 0, 0);
            obj->unk5C ^= 1;
        }
    } else {
        if (arg1 == 0) {
            hob_inst_get_hardpoint(obj->model, "c_d", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(obj->unk38, 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(obj->model, "c_d", 1, &mat, 0, 0);
            obj->unk5C ^= 1;
        }
    }
    if (obj->unkC5 == 1) {
        val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xE0);
    } else {
        val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0x100);
    }
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, 10.0f, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc44c, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x47, 0x6E, 0x28);
        return 0;
    }
    return 0;
}

s32 ovl0_func_800c4bb0(AiWrap *arg0) {
    extern void actor_send_msg(u16, s32, Msg58 *);
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    Mat3x4 mat;
    Msg58 msg;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;
    u16 id;

    if (obj->unk60 < 70.0f) {
        return 0;
    }
    hob_inst_get_hardpoint(obj->model, "scnd", obj->unk5C, &mat, 0, 0);
    obj->unk5C ^= 1;
    val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0x100);
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, 5.0f, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 1, &spd) == 1) {
        id = ovl0_func_800e4ab8(obj->unk38, 11, &mat, &ovl0_D_800fc458, 0, 5.0f, spd);
        msg.f0 = 0;
        msg.f4 = 0.0f;
        msg.f8 = 0.0f;
        msg.fC = 0.0f;
        msg.f14 = 1;
        msg.f10 = -1.0f;
        msg.f2 = ovl0_func_800e44ec(obj->unk38);
        actor_send_msg(id, 10, &msg);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x2F, 0x78, 0x50);
    }
    return 0;
}

void ovl0_func_800c4d3c(ShipObj *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80003b60(void);
    extern void ion_spark_spawn(ShipObj *, f32);
    extern void func_800672c0(s32, ObjFrame *, s32, f32, f32, f32);
    extern u16 dust_cloud_emitter_spawn(ShipObj *, u16, f32, f32, f32, f32);

    Vec3f v;
    Vec3f p;
    ObjFrame frame;
    s32 mode = 0;

    if (arg3 == 0xC) {
        mode = 2;
    }
    switch (mode) {
    case 0:
        ion_spark_spawn(arg0, arg0->radius * 4.0f);
        arg0->state = 4;
        c_memcpy(&frame, arg0, 0x30);
        if (arg0->unkC5 == 0) {
            frame.vel.x = arg0->radius;
            frame.vel.y = arg0->radius;
            frame.vel.z = arg0->radius;
        } else {
            frame.vel.x = arg0->radius * 0.6f;
            frame.vel.y = arg0->radius * 0.6f;
            frame.vel.z = arg0->radius * 0.6f;
        }
        func_800672c0(2, &frame, 0, arg0->radius * 0.8f, arg0->radius * 1.2f, 0.5f);
        dust_cloud_emitter_spawn(arg0, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
        {
            s32 count = ((s16)func_80003b60() % 5) + 5;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                func_80066b2c(&p, &v, arg0->radius * 0.5f, 0x87, 0, 0);
                p.x += arg0->pos.x;
                p.y += arg0->pos.y;
                p.z += arg0->pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f * 5.0f)) + 40.0);
                b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 1.0);
                c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                func_80066e84(&p, &v, a, b, c);
            }
        }
        break;
    case 1:
        arg0->state = 2;
        switch ((s16)func_80003b60() % 3) {
        case 0:
            dust_cloud_emitter_spawn(arg0, arg0->ai->obj_id, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case 1:
            func_80063f90(arg0->ai->obj_id, arg0, 0.6f, 20.0f, 3.0f);
            break;
        case 2:
            func_800686d8(arg0, arg0->ai->obj_id, 1.0f, 0.5f, 0, 5.0f);
            break;
        }
        break;
    case 2:
    default:
        arg0->state = 2;
        break;
    }
    do {
        arg0->spin_axis.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.y = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
    } while (vec3_length(&arg0->spin_axis) == 0.0f);
    hal_VecNormalize(&arg0->spin_axis);
    arg0->spin_speed = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.0625f)) + 4.0);
}

static __inline__ void update_wings(ShuttleVars *shuttle, f32 dt) {
    if (shuttle->wingRate > 0.0f) {
        shuttle->wingPhase += shuttle->wingRate * dt;
        if (shuttle->wingPhase > 1.0f) {
            shuttle->wingPhase = 1.0f;
            shuttle->wingRate = 0.0f;
        }
        shuttle->wingAngle = (1.0f - (__cosf(shuttle->wingPhase * 3.1415927f) + 1.0f) * 0.5f) * 110.0f;
    } else if (shuttle->wingRate < 0.0f) {
        shuttle->wingPhase += shuttle->wingRate * dt;
        if (shuttle->wingPhase < 0.0f) {
            shuttle->wingPhase = 0.0f;
            shuttle->wingRate = 0.0f;
        }
        shuttle->wingAngle = (1.0f - (__cosf(shuttle->wingPhase * 3.1415927f) + 1.0f) * 0.5f) * 110.0f;
    }
}

static __inline__ void node_mtx_begin(Mat3x4 *m, NodeInfo *info) {
    hal_MtxIdentity(m);
    if (info->flags & 1) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        quat_to_matrix_convert_b(m, info->quat);
    }
}

static __inline__ void node_mtx_end(Mat3x4 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 Shuttle_Handler(GameObj_u5 *arg0, u16 arg1, void *arg2) {
    extern s16 func_80003b60(void);
    extern void actor_send_msg(u16, s32, HitMsg *);
    extern void ion_spark_spawn(Vec3f *, f32);
    extern void func_800672c0(s32, ObjBody *, s32, f32, f32, f32);
    extern void dust_cloud_emitter_spawn(Vec3f *, u16, f32, f32, f32, f32);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void Ai_SetMode(s32, s32);

    ShuttleVars *shuttle = arg0->data;
    union {
        Quat q;
        Vec3f v;
    } u28;
    union {
        Vec3f v;
        HitMsg hit;
    } u38;
    ObjBody frame;

    switch (arg1) {
    case 1:
    case 8: {
        ShuttleActor *a = (ShuttleActor *)arg2;
        SpawnAltParams *alt = (SpawnAltParams *)arg2;
        u8 *pathName;
        u32 kind = 0;
        f32 inv;

        if ((arg0->flags & 0x20) == 0) {
            shuttle->actor = a;
            shuttle->body.pos.x = a->pos.x;
            shuttle->body.pos.y = a->pos.y;
            shuttle->body.pos.z = a->pos.z;
            pathName = (u8 *)((u32)a->path_off + (u32)a);
        } else {
            a = alt->cloneParam;
            shuttle->actor = a;
            if (alt->appearObj->noHealth == 3) {
                shuttle->body.pos = *alt->appearPos;
                pathName = alt->name;
            } else {
                shuttle->body.pos.x = 0.0f;
                shuttle->body.pos.y = 0.0f;
                shuttle->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        switch (a->baseType) {
        case 0x24:
            kind = 0;
            shuttle->inst = hob_inst_create("imp_shuttle");
            break;
        case 0x2C:
            kind = 1;
            shuttle->inst = hob_inst_create("v_hls_hi");
            break;
        case 0x48:
            kind = 2;
            shuttle->inst = hob_inst_create("mshuttle");
            break;
        case 0x4D:
            kind = 3;
            shuttle->inst = hob_inst_create("raptor");
            break;
        default:
            break;
        }
        shuttle->inst->flags |= 0x40;
        shuttle->inst->lodDist = &ovl0_D_800fc464;
        shuttle->kind = kind;
        func_800515d8(shuttle, a->rot.x, a->rot.y, a->rot.z);
        shuttle->body.vel.x = shuttle->body.vel.y = shuttle->body.vel.z = 0.0001f;
        inv = 1.0f / shuttle->inst->def->radius;
        shuttle->scale = inv * a->scale.x;
        hal_MtxSetScale(&shuttle->inst->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&shuttle->inst->mat, a->rot.x);
        func_80017f78(&shuttle->inst->mat, a->rot.y);
        rot_matrix_angle_fill(&shuttle->inst->mat, a->rot.z);
        vec3_add_inplace(&shuttle->inst->mat, shuttle->body.pos.x, shuttle->body.pos.y, shuttle->body.pos.z);
        if (shuttle->kind != 3) {
            shuttle->tnode_Wing1 = func_80050c98(shuttle->inst, "wngrot_a", &shuttle->wing1Info);
            shuttle->tnode_Wing2 = func_80050c98(shuttle->inst, "wngrot_b", &shuttle->wing2Info);
        }
        arg0->frame = shuttle;
        arg0->inst = shuttle->inst;
        shuttle->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
        shuttle->targetNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x32 / 2) : (0x30 / 2)], arg0);
        shuttle->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? (0xA / 2) : 0], arg0);
        if (a->in_radar != 0) {
            shuttle->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            shuttle->radarNode = 0xFFFF;
        }
        shuttle->radius = shuttle->inst->def->sphereScale * shuttle->actor->scale.x;
        ovl0_func_800de048(&shuttle->ai, 0, arg0, ovl0_func_800c4610, (arg1 != 1) ? (void *)alt : NULL);
        if (pathName[0] == '+') {
            u16 flags = 0;
            ovl0_func_800e75b0(shuttle->ai, pathName + 1, shuttle->actor->splineSpeed,
                               shuttle->actor->follow_ac, shuttle->actor->follow_a8);
            if (shuttle->actor->followFlag40 != 0) {
                flags |= 0x40;
            }
            if (shuttle->actor->followFlag80 != 0) {
                flags |= 0x80;
            }
            ovl0_func_800eb67c(shuttle->ai, flags, (u16)~flags);
        } else if (pathName[0] != '-') {
            ai_path_attach_ex(shuttle->ai, Actor_Find(pathName), shuttle->actor->splineSpeed,
                               shuttle->actor->pathStart, shuttle->actor->liftDist, shuttle->actor->liftRoll, 0.5f);
            shuttle->state = 1;
            ovl0_func_800eb67c(shuttle->ai, (shuttle->actor->pathFlag != 0) ? 0xA : 2, 0);
            if (a->resetBlend != 0) {
                ai_path_trigger_pitch_up(shuttle->ai);
            }
        }
        shuttle->farTicks = 0;
        if (a->wingsOpen == 0) {
            shuttle->wingAngle = 0.0f;
            shuttle->wingPhase = 0.0f;
        } else {
            shuttle->wingAngle = 110.0f;
            if (((u32)shuttle << 1) & 1U) {
                shuttle->farTicks = 0;
            }
            shuttle->wingPhase = 1.0f;
        }
        shuttle->wingRate = 0.0f;
        if (shuttle->kind != 3) {
            shuttle->engineOn = 1;
            sndAddEmitterEx(&shuttle->engine, &shuttle->body.pos, &shuttle->body.vel, 14.0f, 0.4f, 0xF, 0x38, 1, 0x78, 0x28);
        } else {
            shuttle->engineOn = 1;
            sndAddEmitterEx(&shuttle->engine, &shuttle->body.pos, &shuttle->body.vel, 18.0f, 0.6f, 0xF, 0x52, 1, 0x7F, 0x28);
        }
        func_80065e08(&shuttle->glows, shuttle->inst);
        if ((kind << 1) & 1U) {
            shuttle->farTicks = 0;
        }
        break;
    }
    case 2:
        if (shuttle->engineOn == 1) {
            func_800868bc(&shuttle->engine);
        }
        Ai_OnDestroyed(shuttle->ai, ovl0_func_800e3bd8(shuttle->ai) <= 0, shuttle->actor, 0, shuttle->actor->destroyed);
        ovl0_func_800de144(&shuttle->ai);
        Sfx_FreeGlows(&shuttle->glows, shuttle->inst);
        hob_inst_destroy(shuttle->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        ovl0_func_8009b9b0(shuttle, dt, shuttle->actor->zones);
        switch (shuttle->state) {
        case 0:
            update_wings(shuttle, dt);
            break;
        case 1:
            AiMove_Update(shuttle->ai, dt);
            update_wings(shuttle, dt);
            switch (shuttle->kind) {
            case 0:
            case 1:
                ovl0_func_800e18a0(shuttle->ai, shuttle->actor->targetMode, 6, dt);
                if (ovl0_func_800e226c(shuttle->ai) == 1) {
                    ovl0_func_800e4824(shuttle->ai, dt, 0.0f, 0);
                }
                break;
            case 2: {
                ShuttleActor *a = shuttle->actor;
                ovl0_func_800e18a0(shuttle->ai, a->targetMode, a->targetMode2, dt);
                if (ovl0_func_800e226c(shuttle->ai) == 1) {
                    ovl0_func_800e4824(shuttle->ai, dt, 0.0f, 0);
                }
                if (ovl0_func_800e2664(shuttle->ai,
                                       *(f32 *)((u32)(D_801288b4 * 4) + (u32)a + 0xEC),
                                       *(f32 *)((u32)(D_801288b4 * 4) + (u32)a + 0xE8)) == 1) {
                    ovl0_func_800e4824(shuttle->ai, dt, 0.0f, 1);
                }
                break;
            }
            default:
                break;
            }
            break;
        case 2:
            if (shuttle->state == 2) {
                f32 gy;
                shuttle->body.pos.x += shuttle->body.vel.x * dt;
                shuttle->body.pos.y += shuttle->body.vel.y * dt;
                shuttle->body.pos.z += shuttle->body.vel.z * dt;
                if (ovl0_func_800eb8f0(shuttle->ai, dt, 0x64) == 1) {
                    shuttle->state = 3;
                }
                shuttle->body.vel.y += dt * 2.2f;
                gy = World_GetHeight(shuttle->body.pos.x, shuttle->body.pos.z, &D_80128c28, 0);
                if (gy < shuttle->body.pos.y) {
                    shuttle->body.pos.y = gy;
                    shuttle->state = 3;
                }
                quat_from_unit_axis_angle(&u28.q, &shuttle->tumbleAxis, -shuttle->tumbleRate);
                func_8001721c(&u28.q, &shuttle->body.fwd, &u38.v);
                shuttle->body.fwd = u38.v;
                func_8001721c(&u28.q, &shuttle->body.up, (Vec3f *)((u8 *)&frame - (16U | (((u32)shuttle << 1) & 1U))));
                shuttle->body.up = u38.v;
            }
            break;
        case 3: {
            s32 count = (s16)(func_80003b60() % 5) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                f32 spin;
                f32 life;
                f32 scale;
                func_80066b2c(&u28.v, &u38.v, shuttle->radius * 0.5f, 0x5A, 0, 0);
                u28.v.x += shuttle->body.pos.x;
                u28.v.y += shuttle->body.pos.y;
                u28.v.z += shuttle->body.pos.z;
                vec3_scale_random_range(&u38.v, 3.0f, 4.0f);
                spin = (f32)(fabs((f64)((((f32)(func_80003b60() & 0x7F) - 64.0f) / 32.0f) * 5.0f)) + 40.0);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 1.0);
                scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                func_80066e84(&u28.v, &u38.v, spin, life, scale);
            }
            dust_cloud_emitter_spawn(&shuttle->body.pos, 0xFFFF, 2.0f, 1.5f, 1.2f, 0.8f);
            func_80066f18(&shuttle->body.pos, 0, 0, 2.5f, 1.0f);
            c_memcpy(&frame, &shuttle->body, 0x30);
            if (shuttle->kind == 0) {
                frame.vel.x = shuttle->radius;
                frame.vel.y = shuttle->radius;
                frame.vel.z = shuttle->radius;
            } else {
                frame.vel.x = shuttle->radius * 0.6f;
                frame.vel.y = shuttle->radius * 0.6f;
                frame.vel.z = shuttle->radius * 0.6f;
            }
            func_800672c0(2, &frame, 0, shuttle->radius * 0.8f, shuttle->radius * 1.2f, 0.5f);
            ion_spark_spawn(&shuttle->body.pos, shuttle->radius * 4.0f);
            if (shuttle->kind != 3) {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 24.0f, 0.3f, 0, 0x21, 0x7D, 0x50);
            } else {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 24.0f, 0.8f, 0, 0x21, 0x7F, 0x50);
            }
            func_80036144(arg0->id);
            return 1;
        }
        case 4:
            func_80036144(arg0->id);
            return 1;
        default:
            break;
        }
        if (shuttle->actor->removeWhenFar == 0 || func_8003f0d0(shuttle) != 0) {
            shuttle->farTicks = 0;
        } else {
            shuttle->farTicks++;
            if (shuttle->farTicks > 0x14) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        ovl0_func_800de180(shuttle->ai);
        if (shuttle->glows != 0xFF) {
            func_800676e0(&shuttle->glows, shuttle->inst, *(f32 *)arg2);
        }
        break;
    }
    case 4: {
        DrawArg *args = (DrawArg *)arg2;
        if (shuttle->kind != 3) {
            Mat3x4 *m = &shuttle->tnode_Wing1->mat;
            NodeInfo *info = shuttle->wing1Info;
            node_mtx_begin(m, info);
            rot_matrix_angle_fill(m, shuttle->wingAngle);
            node_mtx_end(m, info);

            m = &shuttle->tnode_Wing2->mat;
            info = shuttle->wing2Info;
            node_mtx_begin(m, info);
            rot_matrix_angle_fill(m, -shuttle->wingAngle);
            node_mtx_end(m, info);
        }
        pose_to_mtx34_scaled(&shuttle->inst->mat, shuttle, shuttle->scale);
        if (Model_Draw(args->f0, shuttle->inst, shuttle, shuttle->radius) != 0 && shuttle->glows != 0xFF) {
            func_80066428(&shuttle->glows, shuttle->inst, args);
        }
        if (shuttle->engineOn == 1) {
            sndUpdateEmitter(&shuttle->engine, &shuttle->body.pos, &shuttle->body.vel, 0x6E);
        }
        break;
    }
    case 6: {
        u16 *who = (u16 *)arg2;
        if (*who != 0xFFFF) {
            Vec3f *other = Obj_GetFrame(*who);
            f32 len;
            u28.v.x = shuttle->body.pos.x - other->x;
            u28.v.y = shuttle->body.pos.y - other->y;
            u28.v.z = shuttle->body.pos.z - other->z;
            len = vec3_length(&u28.v);
            if (len > 0.0f) {
                u28.v.x = (u28.v.x / len) * 0.2f;
                u28.v.y = (u28.v.y / len) * 0.2f;
                u28.v.z = (u28.v.z / len) * 0.2f;
                ai_path_apply_impulse(shuttle->ai, &u28.v);
            }
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (ovl0_func_800e3bd8(shuttle->ai) > 0) {
            if (hit->pos != NULL) {
                func_8006c2b4(hit->pos, 0, &u28.v, 0.2f);
                if (hit->type != 0xC) {
                    Sfx_SpawnSmokePuff(&u28.v, 0.05f, 0.2f);
                    ion_spark_spawn(&u28.v, 0.2f);
                } else {
                    explosion_spawn_tiny(&u28.v, 0.4f);
                }
            }
            if (shuttle->kind != 3) {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 18.0f, 0.1f, 0, 0x4E, 0x78, 0x50);
            } else {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 20.0f, 0.3f, 0, 0x4E, 0x78, 0x50);
            }
            if (ovl0_func_800e4368(shuttle->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(shuttle->ai, hit->damage) <= 0) {
                ovl0_func_800c4d3c(shuttle, hit->sourceId, hit->shooterId, hit->type);
                func_80035ba0(shuttle->objNode, arg0);
                func_80035ba0(shuttle->targetNode, arg0);
                func_80035ba0(shuttle->sideNode, arg0);
                if (shuttle->radarNode != 0xFFFF) {
                    func_80035ba0(shuttle->radarNode, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(shuttle->actor->destroyed[2], shuttle->actor->destroyed[3], shuttle->actor->destroyed[0],
                              shuttle->actor->destroyed[1], shuttle->actor->destroyed[4], shuttle->actor->destroyed[5]);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4590(arg0);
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
        case 0:
            if (ev->u.i == 1) {
                if ((s32)ev->p1.f == 0) {
                    shuttle->wingRate = -1.0f / ev->p2.f;
                    if (shuttle->kind != 3) {
                        sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 10.0f, 0.1f, 0, 0x4F, 0x78, 0x28);
                    }
                } else {
                    shuttle->wingRate = 1.0f / ev->p2.f;
                    if (shuttle->kind != 3) {
                        sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 10.0f, 0.1f, 0, 0x4F, 0x78, 0x28);
                    }
                }
            }
            break;
        case 1:
            ovl0_func_800eb640(shuttle->ai, ev->u.f, ev->p2.w.f9, ev->p2.w.fA, ev->p2.w.f8, ev->p1.i);
            break;
        case 6:
            if (shuttle->kind != 2) {
                u38.hit.sourceId = ev->u.hit.sourceId;
                u38.hit.shooterId = 0xFFFF;
                u38.hit.type = 7;
                u38.hit.damage = ev->u.hit.damage;
                u38.hit.pos = NULL;
                actor_send_msg(arg0->id, 5, &u38.hit);
            }
            break;
        case 7: {
            u8 *name = ev->u.str;
            if (name[0] == '+') {
                u16 flags = 0;
                ovl0_func_800e75b0(shuttle->ai, name + 1, ovl0_func_800eb774(shuttle->ai),
                                   shuttle->actor->follow_ac, shuttle->actor->follow_a8);
                if (shuttle->actor->followFlag40 != 0) {
                    flags |= 0x40;
                }
                if (shuttle->actor->followFlag80 != 0) {
                    flags |= 0x80;
                }
                ovl0_func_800eb67c(shuttle->ai, flags, (u16)~flags);
            }
            break;
        }
        case 8:
            if (ovl0_func_800e3bd8(shuttle->ai) > 0) {
                func_80035ba0(shuttle->targetNode, arg0);
                shuttle->targetNode = func_80035a54(D_8012a130[(ev->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(shuttle->sideNode, arg0);
                shuttle->sideNode = func_80035a54(D_8012a130[(ev->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (shuttle->radarNode != 0xFFFF) {
                    func_80035ba0(shuttle->radarNode, arg0);
                    if (shuttle->actor->in_radar != 0) {
                        shuttle->radarNode = func_80035a54(D_8012a130[(ev->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                Ai_SetMode(shuttle->ai, ev->u.i);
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
