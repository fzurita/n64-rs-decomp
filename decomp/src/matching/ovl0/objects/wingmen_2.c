/* Merged Pure-C TU: ovl0/objects/wingmen_2 (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 unk0;
    u16 target_id;
    u8 pad4[8];
    f32 unkC;
    f32 unk10;
    u8 pad14[12];
} ShotMsg;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    s32 cfg;
    s32 ai;
    u8 pad3C[0x8A - 0x3C];
    s16 kind;
} ShipVars;
typedef struct {
    u8 pad0[4];
    ShipVars *vars;
} GameObj;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[8];
    void *unk38;
    u8 pad3C[0x84 - 0x3C];
    u16 unk84;
    u8 pad86;
    u8 state;
    u8 pad88[0x98 - 0x88];
    Vec3f axis;
    f32 ang_vel;
} FallingObj;
typedef struct {
    f32 m[9];
    f32 vx;
    f32 vy;
    f32 vz;
} Mat3x4_u2;
typedef struct {
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    u8 pad1C[0x04];
} Msg58;
typedef struct {
    u8 pad0[0xE4];
    s32 ammo[4];
} AiCfg;
typedef struct {
    u8 pad0[0x24];
    f32 vx;
    f32 vy;
    f32 vz;
    s32 model;
    AiCfg *cfg;
    void *unk38;
    u8 pad3C[0xA8 - 0x3C];
    f32 timer;
    f32 reload;
    f32 unkB0;
    f32 unkB4;
    s16 unkB8;
    u8 unkBA;
    u8 unkBB;
} AiObj;
typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[8];
    ObjAI *ai;
    u8 pad3C[4];
    s32 snd_handle;
    u8 pad44[0x86 - 0x44];
    u8 unk86;
    s8 state;
    u8 pad88[2];
    s16 kind;
    f32 radius;
    u8 pad90[8];
    Vec3f spin_axis;
    f32 spin_speed;
    u8 padA8[0xBC - 0xA8];
    s8 unkBC;
} ShipObj;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
} ObjPosFwd;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;
typedef struct {
    u8 pad0[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x20];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
} ShadowObj;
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
    s32 speed[3];
    u8 pad94[0];
} TieActorBase;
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
    s32 speed[1];
    s32 speedVariance;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 followFlag40;
    s32 followFlag80;
    s32 follow_ac;
    s32 follow_b0;
    s32 side;
    s32 in_radar;
    s32 targetMode;
} TieActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    u8 *name;
    AppearObj *appearObj;
    Vec3f *appearPos;
    TieActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 shooterId;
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
        u8 *str;
        struct {
            u16 sourceId;
            u16 damage;
        } hit;
    } u;
    f32 param1;
    f32 param2;
    f32 param3;
    f32 param4;
    f32 param5;
    u8 kind;
} NoteMsg;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    TieActor *actor;
    s32 ai;
    ShadowObj *shadow;
    s32 engine;
    u8 pad44[0x84 - 0x44];
    u16 enginePitch;
    u8 engineOn;
    u8 state;
    u8 pad88[2];
    s16 kind;
    f32 radius;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    u8 pad98[0xA8 - 0x98];
    f32 bombTimer;
    f32 bombPeriod;
    f32 bombDamage;
    f32 bombValue;
    s16 bombsLeft;
    s8 bombing;
    s8 bombsFall;
    u8 trailing;
    s8 farTicks;
} TieVars;
typedef struct {
    u8 pad0[4];
    TieVars *data;
    TieVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj_u4;
extern s32 ovl0_D_800fc528;
extern s32 D_801288b4;
extern f32 D_8012a30c;
extern s32 D_80128c28;
extern s32 ovl0_D_800fc520;
extern u8 D_80121709;
extern u16 D_8012a130[];
extern u16 D_8012a144;

extern u8 ovl0_func_800e3340(s32, Mat3x4 *, s32, s32);
extern u16 ovl0_func_800e44ec(s32);
extern void ai_set_weapon_sub_delay(s32, f32, s32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern u8 ovl0_func_800eb8f0(void *, f32, s32);
extern u8 ovl0_func_800e226c(void *);
extern void ovl0_func_800e4824(void *, f32, f32, s32);
extern f32 ovl0_func_800e4aa0(void *);
extern void ai_set_weapon_rate_scale(void *, f32);
extern f64 fabs(f64);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern Vec3f *func_80061320(s32);
extern u16 func_800613c4(s32);
extern void func_80063f90(u16, ShipObj *, f32, f32, f32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, ShipObj *, Vec3f *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(ShipObj *, u16, f32, f32, f32, f32);
extern void func_800686d8(ShipObj *, u16, f32, f32, s32, f32);
extern void fx_random_dir_toward_camera(void *, Vec3f *, f32, s32, s32, u8);
extern void sndFXVolume(s32, s32);
extern void heap_free(void *);
extern u16 func_80035a54(u16, GameObj_u4 *);
extern void func_80035ba0(u16, GameObj_u4 *);
extern void func_80036144(u16);
extern void *Actor_Find(u8 *);
extern s32 func_8003f0d0(TieVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(s32, ModelInst *, TieVars *, f32);
extern void pose_to_mtx34_scaled(Mat3x4 *, TieVars *, f32);
extern void pose_to_mtx34_vec_scale(Mat3x4 *, TieVars *, Vec3f *);
extern void func_800515d8(TieVars *, f32, f32, f32);
extern void func_80056438(Vec3f *);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern ShadowObj *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(s32, s32, TieVars *, ShadowObj *);
extern void func_80066f18(Vec3f *, s32, s32, f32, f32);
extern void Sfx_SpawnSmokePuff(Vec3f *, f32, f32);
extern void func_8006ad68(void *);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void sndFXPitchbend(u32, u16);
extern void ovl0_func_8009b9b0(TieVars *, f32, u8 *);
extern void ovl0_func_800de048(s32 *, s32, GameObj_u4 *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj_u4 *, void *);
extern void ovl0_func_800e18a0(s32, s32, s32, f32);
extern void Ai_OnDestroyed(s32, s32, TieActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4590(GameObj_u4 *);
extern void ovl0_func_800e4d4c(GameObj_u4 *);
extern void ovl0_func_800e75b0(s32, u8 *, f32, s32, s32);
extern void ai_path_attach_ex(s32, void *, s32, s32, f32, f32, f32);
extern void ovl0_func_800eb33c(s32, s32, f32, f32);
extern void AiMove_Update(s32, f32);
extern void ovl0_func_800eb67c(s32, u16, u16);
extern f32 ovl0_func_800eb774(s32);
extern void ai_path_apply_impulse(s32, Vec3f *);
extern s32 ovl0_func_800e3b5c();
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
void ovl0_func_800cdc38(void *arg0);

s32 ovl0_func_800cbe10(GameObj *arg0, s32 arg1) {
    extern void actor_send_msg(u16, s32, ShotMsg *);
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
    extern void sndAddEmitter(void *, ShipVars *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern u16 ovl0_func_800e4ab8(s32, s32, Mat3x4 *, void *, u8, f32, f32);

    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 tmp;
    ShotMsg msg;
    ShipVars *sv = arg0->vars;

    msg.unk0 = 0;
    msg.target_id = ovl0_func_800e44ec(sv->ai);
    msg.unkC = D_8012a30c;
    switch (sv->kind) {
    case 0:
    case 2:
    case 3:
        if (arg1 == 0) {
            ai_set_weapon_sub_delay(sv->ai, 1.0f / 30.0f, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 0, &m0, NULL, 0);
        } else {
            hob_inst_get_hardpoint(sv->model, "a_b", 1, &m0, NULL, 0);
        }
        msg.unk10 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)sv->cfg + 0xE0);
        if (ovl0_func_800e3340(sv->ai, &m0, 0, 0) == 1) {
            actor_send_msg(ovl0_func_800e4ab8(sv->ai, 4, &m0, &ovl0_D_800fc528, 1, 10.0f, -1.0f), 0xA, &msg);
            sndAddEmitter(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case 1:
        if (arg1 == 0) {
            ai_set_weapon_sub_delay(sv->ai, 1.0f / 6.0f, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 0, &m0, &tmp, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 1, &m1, &tmp, 1);
        } else {
            hob_inst_get_hardpoint(sv->model, "c_d", 0, &m0, &tmp, 0);
            hob_inst_get_hardpoint(sv->model, "c_d", 1, &m1, &tmp, 1);
        }
        msg.unk10 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)sv->cfg + 0xE0);
        if (ovl0_func_800e3340(sv->ai, &m0, 0, 0) == 1) {
            actor_send_msg(ovl0_func_800e4ab8(sv->ai, 4, &m0, &ovl0_D_800fc528, 1, 10.0f, -1.0f), 0xA, &msg);
            actor_send_msg(ovl0_func_800e4ab8(sv->ai, 4, &m1, &ovl0_D_800fc528, 1, 10.0f, -1.0f), 0xA, &msg);
            sndAddEmitter(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case 4:
        if (arg1 == 0) {
            ai_set_weapon_sub_delay(sv->ai, 1.0f / 15.0f, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 0, &m0, NULL, 0);
        } else {
            hob_inst_get_hardpoint(sv->model, "a_b", 1, &m0, NULL, 0);
        }
        if (ovl0_func_800e3340(sv->ai, &m0, 0, 0) == 1) {
            ovl0_func_800e4ab8(sv->ai, 0, &m0, &ovl0_D_800fc528, 1, 10.0f, -1.0f);
            sndAddEmitter(NULL, sv, &sv->vel, 15.0f, 0.2f, 0, 0x30, 0x6E, 0x3C);
        }
        break;
    }
    return 0;
}

void ovl0_func_800cc1a8(FallingObj *arg0, f32 arg1) {
    Quat q;
    Vec3f tmp;
    f32 ground_y;

    if (arg0->state == 2) {
        arg0->pos.x += arg0->vel.x * arg1;
        arg0->pos.y += arg0->vel.y * arg1;
        arg0->pos.z += arg0->vel.z * arg1;
        if (ovl0_func_800eb8f0(arg0->unk38, arg1, 100) == 1) {
            arg0->state = 3;
        }
        arg0->vel.y += arg1 * 2.2f;
        ground_y = World_GetHeight(arg0->pos.x, arg0->pos.z, &D_80128c28, NULL);
        if (ground_y < arg0->pos.y) {
            arg0->pos.y = ground_y;
            arg0->state = (World_GetSurfaceType(arg0->pos.x, arg0->pos.z, &D_80128c28) == 0) ? 3 : 4;
        }
        quat_from_unit_axis_angle(&q, &arg0->axis, -arg0->ang_vel);
        func_8001721c(&q, &arg0->fwd, &tmp);
        arg0->fwd = tmp;
        func_8001721c(&q, &arg0->up, &tmp);
        arg0->up = tmp;
        arg0->unk84 += (u32)(arg1 * 2497.561f);
        if (arg0->unk84 >= 0x4000) {
            arg0->unk84 = 0x3FFF;
        }
    }
}

void ovl0_func_800cc380(AiObj *arg0, f32 arg1) {
    extern void actor_send_msg(u16, s32, Msg58 *);
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4_u2 *, s32, s32);
    extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4_u2 *, void *, s32, f32, f32);
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    Mat3x4_u2 mat;
    Msg58 msg;
    f32 saved;
    u16 id;

    if (ovl0_func_800e226c(arg0->unk38) == 1) {
        ovl0_func_800e4824(arg0->unk38, arg1, 0.0f, 0);
    }
    if (arg0->unkBA != 0) {
        arg0->timer -= arg1;
        if (arg0->timer <= 0.0f) {
            s32 *base = arg0->cfg->ammo;
            s32 *ammo = (s32 *)((u32)(D_801288b4 * 4) + (u32)base);
            if (*ammo > 0) {
                (*ammo)--;
                arg0->timer = arg0->reload;
                hob_inst_get_hardpoint(arg0->model, "c", 0, &mat, 0, 0);
                if (arg0->unkBB == 1) {
                    mat.vx = 0.0f;
                    mat.vz = 0.0f;
                    mat.vy = 4.0f;
                } else {
                    mat.vx = arg0->vx;
                    mat.vy = arg0->vy + 4.0f;
                    mat.vz = arg0->vz;
                }
                saved = ovl0_func_800e4aa0(arg0->unk38);
                ai_set_weapon_rate_scale(arg0->unk38, arg0->unkB0);
                id = ovl0_func_800e4ab8(arg0->unk38, 9, &mat, NULL, 0, 0.0f, -1.0f);
                ai_set_weapon_rate_scale(arg0->unk38, saved);
                msg.f0 = 6;
                msg.f18 = arg0->unkB4;
                actor_send_msg(id, 10, &msg);
                sndAddEmitter(NULL, arg0, &arg0->vx, 14.0f, 0.8f, 0, 0x2F, 0x6E, 0x3C);
                arg0->unkB8--;
                if (arg0->unkB8 <= 0) {
                    arg0->unkBA = 0;
                }
            } else {
                arg0->unkBA = 0;
            }
        }
    }
}

void ovl0_func_800cc568(ShipObj *arg0, u16 arg1, u16 arg2, s32 arg3) {
    extern s32 func_80003b60(void);
    extern ObjPosFwd *Obj_GetFrame(u16);
    extern void ion_spark_spawn(ShipObj *, f32);
    extern s32 sndEmitterVoiceID(s32 *);
    extern void sndAddEmitter(void *, ShipObj *, Vec3f *, f32, f32, s32, s32, s32, s32);

    Vec3f v;
    Vec3f p;
    s32 mode = 1;

    if (arg3 == 0) {
        if (arg2 == func_800613c4(0)) {
            Vec3f *ppos = func_80061320(0);
            v.x = ppos->x - arg0->pos.x;
            v.y = ppos->y - arg0->pos.y;
            v.z = ppos->z - arg0->pos.z;
            if (vec3_length(&v) < 3.0f) {
                if (three_component_dot_product(&Obj_GetFrame(arg1)->fwd, &arg0->fwd) < -0.9396926f) {
                    mode = 0;
                }
            }
        }
    }
    if (arg3 == 0xC) {
        mode = 2;
    }
    switch (mode) {
    case 0:
        ion_spark_spawn(arg0, arg0->radius * 4.0f);
        fx_random_dir_toward_camera(NULL, &v, 0.0f, 0, 5, 1);
        func_80067184(1, arg0, &v, NULL, 0.1f, 0.7f, 0.15f, 1.0f);
        arg0->state = 5;
        if ((func_80003b60() & 1) != 0) {
            s32 count = ((s16)func_80003b60() % 2) + 3;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                func_80066b2c(&p, &v, arg0->radius * 0.5f, 0x87, 0, 0);
                p.x += arg0->pos.x;
                p.y += arg0->pos.y;
                p.z += arg0->pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 16.0);
                b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 106.666664f)) + (f64)0.9f);
                c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                func_80066e84(&p, &v, a, b, c);
            }
        }
        break;
    case 1:
        arg0->state = 2;
        arg0->unkBC = 1;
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
        arg0->unkBC = 1;
        break;
    }
    do {
        arg0->spin_axis.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.y = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
    } while (vec3_length(&arg0->spin_axis) == 0.0f);
    hal_VecNormalize(&arg0->spin_axis);
    arg0->spin_speed = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 6.4f)) + 8.0);
    if (arg0->kind != 4 && arg0->unk86 != 0) {
        sndAddEmitter(NULL, arg0, &arg0->vel, 24.0f, 0.8f, 0, 0, 0x7F, 0x50);
        sndFXVolume(sndEmitterVoiceID(&arg0->snd_handle), 0x7F);
    }
}

static __inline__ void start_tie_sfx(TieVars *tie, s16 variant) {
    if (variant != 4) {
        tie->engineOn = 1;
        tie->enginePitch = 0x2000;
        sndAddEmitterEx(&tie->engine, &tie->body.pos, &tie->body.vel, 21.0f, 0.6f, 0xF, 6, 1, 0x7F, 0x28);
    } else {
        tie->engineOn = 1;
        tie->enginePitch = 0x2000;
        sndAddEmitterEx(&tie->engine, &tie->body.pos, &tie->body.vel, 12.0f, 0.6f, 0xF, 0x50, 1, 0x7F, 0x3C);
    }
}

s32 AiMove_SetFlags(GameObj_u4 *arg0, u16 arg1, void *arg2) {
    extern s16 func_80003b60(void);
    extern void actor_send_msg(u16, s32, HitMsg *);
    extern Vec3f *Obj_GetFrame(u16);
    extern void ion_spark_spawn(Vec3f *, f32);
    extern u32 sndEmitterVoiceID(s32 *);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void Ai_SetMode(s32, s32);

    TieVars *tie = arg0->data;
    union {
        struct {
            Vec3f p;
            s32 pad;
            Vec3f v;
        } pv;
        Vec3f d;
        HitMsg hit;
    } u1;

    switch (arg1) {
    case 1:
    case 8: {
        TieActor *a = (TieActor *)arg2;
        SpawnAltParams *alt = (SpawnAltParams *)arg2;
        u8 *pathName;
        s16 variant;

        if (arg0->flags & 0x20) {
            a = alt->cloneParam;
            tie->actor = a;
        } else {
            tie->actor = a;
        }
        switch (a->baseType) {
        case 0x13:
            variant = 2;
            tie->inst = hob_inst_create("tie_bomber");
            break;
        case 0x12:
            variant = 1;
            tie->inst = hob_inst_create("tie_inter");
            break;
        case 0x29:
            variant = 3;
            tie->inst = hob_inst_create("tie_d");
            break;
        case 0x43:
            variant = 4;
            tie->inst = hob_inst_create("v_tcc_hi");
            break;
        case 0xC:
        default:
            variant = 0;
            tie->inst = hob_inst_create("tie_fighter");
            break;
        }
        tie->inst->lodDist = &ovl0_D_800fc520;
        if (arg1 == 1) {
            tie->body.pos.x = a->pos.x;
            tie->body.pos.y = a->pos.y;
            tie->body.pos.z = a->pos.z;
            pathName = (u8 *)((u32)a->path_off + (u32)a);
        } else if (alt->appearObj->noHealth == 3) {
            tie->body.pos = *alt->appearPos;
            pathName = alt->name;
        } else {
            pathName = (u8 *)((u32)a->path_off + (u32)a);
            if (pathName != NULL && pathName[0] == '+') {
                tie->body.pos = *alt->appearPos;
            } else {
                tie->body.pos.x = 0.0f;
                tie->body.pos.y = 0.0f;
                tie->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        func_800515d8(tie, a->rot.x, a->rot.y, a->rot.z);
        tie->body.vel.x = tie->body.vel.y = tie->body.vel.z = 0.0001f;
        pose_to_mtx34_vec_scale(&tie->inst->mat, tie, &a->scale);
        arg0->frame = tie;
        arg0->inst = tie->inst;
        tie->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
        tie->targetNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
        tie->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? (0xA / 2) : 0], arg0);
        if (a->in_radar != 0) {
            tie->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            tie->radarNode = 0xFFFF;
        }
        ovl0_func_800de048(&tie->ai, 0, arg0, ovl0_func_800cdc38, (arg1 != 1) ? (void *)alt : NULL);
        tie->kind = variant;
        tie->engineOn = 0;
        if (pathName[0] == '+') {
            u16 flags = 0;
            ovl0_func_800e75b0(tie->ai, pathName + 1,
                               *(f32 *)((u32)(D_801288b4 * 4) + (u32)tie->actor + 0x90),
                               tie->actor->follow_b0, tie->actor->follow_ac);
            if (tie->actor->followFlag40 != 0) {
                flags |= 0x40;
            }
            if (tie->actor->followFlag80 != 0) {
                flags |= 0x80;
            }
            ovl0_func_800eb67c(tie->ai, flags, (u16)~flags);
            start_tie_sfx(tie, variant);
        } else if (pathName[0] != '-') {
            ai_path_attach_ex(tie->ai, Actor_Find(pathName),
                               *(s32 *)((u32)(D_801288b4 * 4) + (u32)tie->actor + 0x90),
                               tie->actor->pathStart, tie->actor->liftDist, tie->actor->liftRoll, 2.0f);
            ovl0_func_800eb33c(tie->ai, tie->actor->speedVariance, 2.0f, 10.0f);
            start_tie_sfx(tie, variant);
        }
        switch (tie->kind) {
        case 1:
            tie->shadow = shadow_mesh_alloc(0.22f, 0.35f, 9);
            break;
        case 2:
            tie->shadow = shadow_mesh_alloc(0.35f, 0.23f, 0xD);
            break;
        case 3:
            tie->shadow = shadow_mesh_alloc(0.22f, 0.35f, 9);
            break;
        case 4:
            tie->shadow = NULL;
            break;
        case 0:
        default:
            tie->shadow = shadow_mesh_alloc(0.24f, 0.24f, 9);
            break;
        }
        if (tie->shadow != NULL) {
            tie->shadow->fadeHeight = 7.0f;
            tie->shadow->heightShift = 1.0f;
        }
        tie->farTicks = 0;
        tie->radius = tie->inst->def->sphereScale * tie->actor->scale.x;
        break;
    }
    case 2:
        Ai_OnDestroyed(tie->ai, ovl0_func_800e3bd8(tie->ai) <= 0, tie->actor, 0, tie->actor->destroyed);
        if (tie->engineOn != 0) {
            func_800868bc(&tie->engine);
        }
        if (tie->shadow != NULL) {
            heap_free(tie->shadow);
        }
        ovl0_func_800de144(&tie->ai);
        hob_inst_destroy(tie->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        ovl0_func_8009b9b0(tie, dt, tie->actor->zones);
        switch (tie->state) {
        case 0:
            tie->state = 1;
        case 1:
            AiMove_Update(tie->ai, dt);
            ovl0_func_800e18a0(tie->ai, tie->actor->targetMode, 6, dt);
            ovl0_func_800cc380(tie, dt);
            break;
        case 2:
            ovl0_func_800cc1a8(tie, dt);
            break;
        case 3: {
            if (tie->trailing != 0) {
                s32 count = (s16)(func_80003b60() % 2) + 3;
                s32 i;
                for (i = 0; i < count; i++) {
                    f32 spin;
                    f32 life;
                    f32 scale;
                    func_80066b2c(&u1.pv.p, &u1.pv.v, tie->radius * 0.5f, 0x5A, 0, 0);
                    u1.pv.p.x += tie->body.pos.x;
                    u1.pv.p.y += tie->body.pos.y;
                    u1.pv.p.z += tie->body.pos.z;
                    vec3_scale_random_range(&u1.pv.v, 3.0f, 4.0f);
                    spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 27.0);
                    life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 160.0f)) + 0.5);
                    scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + 0.2f);
                    func_80066e84(&u1.pv.p, &u1.pv.v, spin, life, scale);
                }
            }
            func_80066f18(&tie->body.pos, 0, 0, 1.0f, 1.0f);
            ion_spark_spawn(&tie->body.pos, tie->radius * 4.0f);
            func_80056438(&tie->body.pos);
            sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 24.0f, 0.8f, 0, 0x20, 0x7F, 0x50);
            func_80036144(arg0->id);
            return 1;
        }
        case 5:
            func_80036144(arg0->id);
            return 1;
        case 4: {
            s32 count = (s16)(func_80003b60() % 3) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                Vec3f p;
                Vec3f v;
                f32 spin;
                f32 life;
                f32 scale;
                func_80066b2c(&p, &v, tie->radius * 0.5f, 0x50, 0, 0);
                p.x += tie->body.pos.x;
                p.y += tie->body.pos.y;
                p.z += tie->body.pos.z;
                vec3_scale_random_range(&v, 1.5f, 3.5f);
                spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f)) + 1.0);
                scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                func_80066e84(&p, &v, spin, life, scale);
                Sfx_SpawnSmokePuff(&p, 0.1f, 0.4f);
            }
            water_splash_spawn(&tie->body.pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
            func_80056438(&tie->body.pos);
            sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 20.0f, 0.8f, 0, 0x72, 0x7F, 0x50);
            func_80036144(arg0->id);
            return 1;
        }
        default:
            break;
        }
        if (tie->actor->removeWhenFar == 0 || func_8003f0d0(tie) != 0) {
            tie->farTicks = 0;
        } else {
            tie->farTicks++;
            if (tie->farTicks > 0x14) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        ovl0_func_800de180(tie->ai);
        break;
    }
    case 7:
        ovl0_func_800e1840(arg0, arg2);
        return 1;
    case 4: {
        DrawArg *args = (DrawArg *)arg2;
        if (tie->state == 2) {
            pose_to_mtx34_scaled(&tie->inst->mat, tie, tie->actor->scale.x);
            if (tie->engineOn != 0) {
                sndUpdateEmitter(&tie->engine, &tie->body.pos, &tie->body.vel, 0x7F);
                sndFXPitchbend(sndEmitterVoiceID(&tie->engine), tie->enginePitch);
            }
        } else if (tie->state != 3) {
            pose_to_mtx34_scaled(&tie->inst->mat, tie, tie->actor->scale.x);
            if (tie->engineOn != 0) {
                sndUpdateEmitter(&tie->engine, &tie->body.pos, &tie->body.vel, 0x7F);
            }
        }
        Model_Draw(args->f0, tie->inst, tie, tie->radius);
        if (tie->shadow != NULL) {
            shadow_mesh_submit(args->f8, args->f0, tie, tie->shadow);
        }
        break;
    }
    case 6: {
        u16 *who = (u16 *)arg2;
        if (*who != 0xFFFF) {
            Vec3f *other = Obj_GetFrame(*who);
            f32 len;
            u1.d.x = tie->body.pos.x - other->x;
            u1.d.y = tie->body.pos.y - other->y;
            u1.d.z = tie->body.pos.z - other->z;
            len = vec3_length(&u1.d);
            if (len > 0.0f) {
                u1.d.x = (u1.d.x / len) * 0.5f;
                u1.d.y = (u1.d.y / len) * 0.5f;
                u1.d.z = (u1.d.z / len) * 0.5f;
                ai_path_apply_impulse(tie->ai, &u1.d);
            }
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (ovl0_func_800e3bd8(tie->ai) > 0) {
            func_8006ad68(hit);
            if (tie->kind != 4) {
                sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x5A);
            } else {
                sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 12.0f, 0.5f, 0, 0x29, 0x6E, 0x50);
            }
            if (ovl0_func_800e4368(tie->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(tie->ai, hit->damage) <= 0) {
                func_80035ba0(tie->objNode, arg0);
                func_80035ba0(tie->targetNode, arg0);
                func_80035ba0(tie->sideNode, arg0);
                if (tie->radarNode != 0xFFFF) {
                    func_80035ba0(tie->radarNode, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                ovl0_func_800cc568(tie, hit->sourceId, hit->shooterId, hit->type);
                func_8005a334(tie->actor->destroyed[2], tie->actor->destroyed[3], tie->actor->destroyed[0],
                              tie->actor->destroyed[1], tie->actor->destroyed[4], tie->actor->destroyed[5]);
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
        NoteMsg *note = (NoteMsg *)arg2;
        switch (note->kind) {
        case 0:
            if (note->u.i == 0 && tie->kind == 2) {
                tie->bombing = 1;
                if (note->param3 == 0.0f) {
                    tie->bombsFall = 1;
                } else {
                    tie->bombsFall = 0;
                }
                tie->bombTimer = 0.0f;
                tie->bombPeriod = note->param2;
                tie->bombsLeft = (s16)note->param1;
                tie->bombDamage = note->param4;
                tie->bombValue = note->param5;
            }
            break;
        case 6: {
            u1.hit.sourceId = note->u.hit.sourceId;
            u1.hit.shooterId = 0xFFFF;
            u1.hit.type = 7;
            u1.hit.damage = note->u.hit.damage;
            u1.hit.pos = NULL;
            actor_send_msg(arg0->id, 5, &u1.hit);
            break;
        }
        case 7: {
            u8 *name = note->u.str;
            if (name[0] == '+') {
                u16 flags = 0;
                ovl0_func_800e75b0(tie->ai, name + 1, ovl0_func_800eb774(tie->ai),
                                   tie->actor->follow_b0, tie->actor->follow_ac);
                if (tie->actor->followFlag40 != 0) {
                    flags |= 0x40;
                }
                if (tie->actor->followFlag80 != 0) {
                    flags |= 0x80;
                }
                ovl0_func_800eb67c(tie->ai, flags, (u16)~flags);
            }
            break;
        }
        case 8:
            if (ovl0_func_800e3bd8(tie->ai) > 0) {
                func_80035ba0(tie->targetNode, arg0);
                tie->targetNode = func_80035a54(D_8012a130[(note->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(tie->sideNode, arg0);
                tie->sideNode = func_80035a54(D_8012a130[(note->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (tie->radarNode != 0xFFFF) {
                    func_80035ba0(tie->radarNode, arg0);
                    if (tie->actor->in_radar != 0) {
                        tie->radarNode = func_80035a54(D_8012a130[(note->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                Ai_SetMode(tie->ai, note->u.i);
            }
            break;
        default:
            break;
        }
        break;
    }
    default:
        break;
    }
    return 1;
}

void ovl0_func_800cdc38(void *arg0) {
    extern void Ai_SetMode();

    u8 *temp_s0 = *(u8 **)((s8 *)arg0 + 4);
    u8 *temp_a2 = *(u8 **)(temp_s0 + 0x34);
    u8 *temp_v0;

    *(s8 *)(temp_s0 + 0x87) = 0;
    *(s8 *)(temp_s0 + 0xBA) = 0;
    *(s16 *)(temp_s0 + 0x88) = 0;
    ovl0_func_800e3b5c(*(s32 *)(temp_s0 + 0x38), *(u8 **)(temp_s0 + 0x34) + 0x6C, *(u8 **)(temp_s0 + 0x34));
    temp_v0 = (u8 *)((s32)D_801288b4 * 4 + (u32)temp_a2);
    ai_target_cone_init(*(s32 *)(temp_s0 + 0x38), *(s32 *)(temp_v0 + 0xC0), *(s32 *)(temp_v0 + 0xC4), *(s32 *)(temp_v0 + 0xC8), *(f32 *)(temp_v0 + 0xCC));
    Ai_SetMode(*(s32 *)(temp_s0 + 0x38), *(s32 *)(*(u8 **)(temp_s0 + 0x34) + 0xB4));
    ovl0_func_800e4674(*(s32 *)(temp_s0 + 0x38), *(s32 *)(temp_a2 + 0xD0), *(s32 *)(temp_a2 + 0xD4), *(s32 *)(temp_a2 + 0xD8), *(f32 *)(temp_a2 + 0xDC), &ovl0_func_800cbe10, 0, 10.0f, 15.0f, 0.0f);
}
