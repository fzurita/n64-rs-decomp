/* Merged Pure-C TU: ovl0/objects/tie_fighter (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum TieKind {
    TIE_FIGHTER     = 0,
    TIE_INTERCEPTOR = 1,
    TIE_BOMBER      = 2,
    TIE_DEFENDER    = 3,
    TIE_TCC         = 4
} TieKind;

typedef enum TieState {
    TIE_NEW      = 0,
    TIE_FLYING   = 1,
    TIE_FALLING  = 2,
    TIE_ON_LAND  = 3,
    TIE_IN_WATER = 4,
    TIE_VANISH   = 5
} TieState;

typedef enum TieDeathMode {
    TIE_DEATH_INSTANT = 0,
    TIE_DEATH_TRAIL   = 1,
    TIE_DEATH_ION     = 2
} TieDeathMode;

typedef enum TieTrailFx {
    TIE_TRAIL_DUST   = 0,
    TIE_TRAIL_DEBRIS = 1,
    TIE_TRAIL_SMOKE  = 2
} TieTrailFx;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 type;
    u16 target_id;
    u8 pad4[8];
    f32 scriptVal;
    f32 shotTurn;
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
    void *ai;
    u8 pad3C[0x84 - 0x3C];
    u16 enginePitch;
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
} BombLaunchMtx;
typedef struct {
    s16 type;
    u8 pad2[0x16];
    f32 value;
    u8 pad1C[0x04];
} BombInitMsg;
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
    void *ai;
    u8 pad3C[0xA8 - 0x3C];
    f32 timer;
    f32 reload;
    f32 bombDamage;
    f32 bombValue;
    s16 bombsLeft;
    u8 bombing;
    u8 bombsFall;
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
    u8 engineOn;
    s8 state;
    u8 pad88[2];
    s16 kind;
    f32 radius;
    u8 pad90[8];
    Vec3f spin_axis;
    f32 spin_speed;
    u8 padA8[0xBC - 0xA8];
    s8 trailing;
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
    u8 zones[0x6C - 0x34];
    s32 health;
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
    s32 cone;
    s32 range;
    s32 playerCone;
    f32 playerRange;
    s32 gunPeriod;
    s32 gunPause;
    s32 gunShots;
    f32 gunVariance;
    f32 shotTurn;
    s32 bombs;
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
    s16 resetFlags;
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
} TieGameObj;
extern s32 kTieSpread;
extern s32 g_Difficulty;
extern f32 g_ScriptValue;
extern s32 g_HeightCache;
extern s32 g_tie_fighter_lod_dist;
extern u8 g_InFrontend;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;

extern u8 ai_check_line_of_fire(s32, Mat3x4 *, s32, s32);
extern u16 ai_get_target_id(s32);
extern void ai_set_weapon_sub_delay(s32, f32, s32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern u8 Ai_FindTargetNear(void *, f32, s32);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 ai_get_weapon_rate_scale(void *);
extern void ai_set_weapon_rate_scale(void *, f32);
extern f64 fabs(f64);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern Vec3f *Player_GetFrame(s32);
extern u16 Player_GetObjId(s32);
extern void debris_trail_emitter_create(u16, ShipObj *, f32, f32, f32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, ShipObj *, Vec3f *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(ShipObj *, u16, f32, f32, f32, f32);
extern void smoke_trail_emitter_spawn(ShipObj *, u16, f32, f32, s32, f32);
extern void fx_random_dir_toward_camera(void *, Vec3f *, f32, s32, s32, u8);
extern void sndFXVolume(s32, s32);
extern void heap_free(void *);
extern u16 actor_list_add(u16, TieGameObj *);
extern void actor_list_remove(u16, TieGameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(TieVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(s32, ModelInst *, TieVars *, f32);
extern void pose_to_mtx34_scaled(Mat3x4 *, TieVars *, f32);
extern void pose_to_mtx34_vec_scale(Mat3x4 *, TieVars *, Vec3f *);
extern void pose_set_euler(TieVars *, f32, f32, f32);
extern void Shockwave_Spawn(Vec3f *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern ShadowObj *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(s32, s32, TieVars *, ShadowObj *);
extern void shockwave_spawn_flat(Vec3f *, s32, s32, f32, f32);
extern void Sfx_SpawnSmokePuff(Vec3f *, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void _sndRemoveEmitter(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void sndFXPitchbend(u32, u16);
extern void L3d_CheckZone(TieVars *, f32, u8 *);
extern void actor_ai_create(s32 *, s32, TieGameObj *, void (*)(void), void *);
extern void actor_ai_destroy(s32 *);
extern void actor_ai_despawn_if_flagged(s32);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(TieGameObj *, void *);
extern void ai_acquire_target(s32, s32, s32, f32);
extern void Ai_OnDestroyed(s32, s32, TieActor *, s32, s32 *);
extern s32 ai_get_hp(s32);
extern s32 ai_sub_hp(s32, u16);
extern s32 ai_get_faction(s32);
extern void actor_entry_mark_dead(TieGameObj *);
extern void Ai_CountMode1(TieGameObj *);
extern void AiMove_StartFollow(s32, u8 *, f32, s32, s32);
extern void ai_path_attach_ex(s32, void *, s32, s32, f32, f32, f32);
extern void ai_path_set_turbulence(s32, s32, f32, f32);
extern void AiMove_Update(s32, f32);
extern void ai_path_update_flags(s32, u16, u16);
extern f32 ai_path_get_speed(s32);
extern void ai_path_apply_impulse(s32, Vec3f *);
extern s32 Ai_InitHealth();
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
extern s32 ai_set_weapon_slot(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
void Tie_OnAiReset(void *arg0);

s32 Tie_AimGun(GameObj *arg0, s32 arg1) {
    extern void actor_send_msg(u16, s32, ShotMsg *);
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
    extern void sndAddEmitter(void *, ShipVars *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern u16 ai_fire_projectile(s32, s32, Mat3x4 *, void *, u8, f32, f32);

    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 tmp;
    ShotMsg msg;
    ShipVars *sv = arg0->vars;

    msg.type = 0;
    msg.target_id = ai_get_target_id(sv->ai);
    msg.scriptVal = g_ScriptValue;
    switch (sv->kind) {
    case TIE_FIGHTER:
    case TIE_BOMBER:
    case TIE_DEFENDER:
        if (arg1 == 0) {
            ai_set_weapon_sub_delay(sv->ai, 1.0f / 30.0f, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 0, &m0, NULL, 0);
        } else {
            hob_inst_get_hardpoint(sv->model, "a_b", 1, &m0, NULL, 0);
        }
        msg.shotTurn = *(f32 *)((u32)(g_Difficulty * 4) + (u32)sv->cfg + 0xE0);
        if (ai_check_line_of_fire(sv->ai, &m0, 0, 0) == 1) {
            actor_send_msg(ai_fire_projectile(sv->ai, 4, &m0, &kTieSpread, 1, 10.0f, -1.0f), 0xA, &msg);
            sndAddEmitter(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case TIE_INTERCEPTOR:
        if (arg1 == 0) {
            ai_set_weapon_sub_delay(sv->ai, 1.0f / 6.0f, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 0, &m0, &tmp, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 1, &m1, &tmp, 1);
        } else {
            hob_inst_get_hardpoint(sv->model, "c_d", 0, &m0, &tmp, 0);
            hob_inst_get_hardpoint(sv->model, "c_d", 1, &m1, &tmp, 1);
        }
        msg.shotTurn = *(f32 *)((u32)(g_Difficulty * 4) + (u32)sv->cfg + 0xE0);
        if (ai_check_line_of_fire(sv->ai, &m0, 0, 0) == 1) {
            actor_send_msg(ai_fire_projectile(sv->ai, 4, &m0, &kTieSpread, 1, 10.0f, -1.0f), 0xA, &msg);
            actor_send_msg(ai_fire_projectile(sv->ai, 4, &m1, &kTieSpread, 1, 10.0f, -1.0f), 0xA, &msg);
            sndAddEmitter(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case TIE_TCC:
        if (arg1 == 0) {
            ai_set_weapon_sub_delay(sv->ai, 1.0f / 15.0f, 0);
            hob_inst_get_hardpoint(sv->model, "a_b", 0, &m0, NULL, 0);
        } else {
            hob_inst_get_hardpoint(sv->model, "a_b", 1, &m0, NULL, 0);
        }
        if (ai_check_line_of_fire(sv->ai, &m0, 0, 0) == 1) {
            ai_fire_projectile(sv->ai, 0, &m0, &kTieSpread, 1, 10.0f, -1.0f);
            sndAddEmitter(NULL, sv, &sv->vel, 15.0f, 0.2f, 0, 0x30, 0x6E, 0x3C);
        }
        break;
    }
    return 0;
}

void Tie_UpdateDying(FallingObj *arg0, f32 arg1) {
    Quat q;
    Vec3f tmp;
    f32 ground_y;

    if (arg0->state == 2) {
        arg0->pos.x += arg0->vel.x * arg1;
        arg0->pos.y += arg0->vel.y * arg1;
        arg0->pos.z += arg0->vel.z * arg1;
        if (Ai_FindTargetNear(arg0->ai, arg1, 100) == 1) {
            arg0->state = 3;
        }
        arg0->vel.y += arg1 * 2.2f;
        ground_y = World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, NULL);
        if (ground_y < arg0->pos.y) {
            arg0->pos.y = ground_y;
            arg0->state = (World_GetSurfaceType(arg0->pos.x, arg0->pos.z, &g_HeightCache) == 0) ? 3 : 4;
        }
        quat_from_unit_axis_angle(&q, &arg0->axis, -arg0->ang_vel);
        quat_rotate_vector(&q, &arg0->fwd, &tmp);
        arg0->fwd = tmp;
        quat_rotate_vector(&q, &arg0->up, &tmp);
        arg0->up = tmp;
        arg0->enginePitch += (u32)(arg1 * 2497.561f);
        if (arg0->enginePitch >= 0x4000) {
            arg0->enginePitch = 0x3FFF;
        }
    }
}

void Tie_UpdateGuns(AiObj *arg0, f32 arg1) {
    extern void actor_send_msg(u16, s32, BombInitMsg *);
    extern void hob_inst_get_hardpoint(s32, void *, s32, BombLaunchMtx *, s32, s32);
    extern u16 ai_fire_projectile(void *, s32, BombLaunchMtx *, void *, s32, f32, f32);
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    BombLaunchMtx mat;
    BombInitMsg msg;
    f32 saved;
    u16 id;

    if (ai_is_target_in_alt_cone(arg0->ai) == 1) {
        ai_update_weapon(arg0->ai, arg1, 0.0f, 0);
    }
    if (arg0->bombing != 0) {
        arg0->timer -= arg1;
        if (arg0->timer <= 0.0f) {
            s32 *base = arg0->cfg->ammo;
            s32 *ammo = (s32 *)((u32)(g_Difficulty * 4) + (u32)base);
            if (*ammo > 0) {
                (*ammo)--;
                arg0->timer = arg0->reload;
                hob_inst_get_hardpoint(arg0->model, "c", 0, &mat, 0, 0);
                if (arg0->bombsFall == 1) {
                    mat.vx = 0.0f;
                    mat.vz = 0.0f;
                    mat.vy = 4.0f;
                } else {
                    mat.vx = arg0->vx;
                    mat.vy = arg0->vy + 4.0f;
                    mat.vz = arg0->vz;
                }
                saved = ai_get_weapon_rate_scale(arg0->ai);
                ai_set_weapon_rate_scale(arg0->ai, arg0->bombDamage);
                id = ai_fire_projectile(arg0->ai, 9, &mat, NULL, 0, 0.0f, -1.0f);
                ai_set_weapon_rate_scale(arg0->ai, saved);
                msg.type = 6;
                msg.value = arg0->bombValue;
                actor_send_msg(id, 10, &msg);
                sndAddEmitter(NULL, arg0, &arg0->vx, 14.0f, 0.8f, 0, 0x2F, 0x6E, 0x3C);
                arg0->bombsLeft--;
                if (arg0->bombsLeft <= 0) {
                    arg0->bombing = 0;
                }
            } else {
                arg0->bombing = 0;
            }
        }
    }
}

void Tie_SpawnEffects(ShipObj *arg0, u16 arg1, u16 arg2, s32 arg3) {
    extern s32 Rand_Next(void);
    extern ObjPosFwd *Obj_GetFrame(u16);
    extern void ion_spark_spawn(ShipObj *, f32);
    extern s32 sndEmitterVoiceID(s32 *);
    extern void sndAddEmitter(void *, ShipObj *, Vec3f *, f32, f32, s32, s32, s32, s32);

    Vec3f v;
    Vec3f p;
    s32 mode = 1;

    if (arg3 == 0) {
        if (arg2 == Player_GetObjId(0)) {
            Vec3f *ppos = Player_GetFrame(0);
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
    case TIE_DEATH_INSTANT:
        ion_spark_spawn(arg0, arg0->radius * 4.0f);
        fx_random_dir_toward_camera(NULL, &v, 0.0f, 0, 5, 1);
        shockwave_spawn(1, arg0, &v, NULL, 0.1f, 0.7f, 0.15f, 1.0f);
        arg0->state = 5;
        if ((Rand_Next() & 1) != 0) {
            s32 count = ((s16)Rand_Next() % 2) + 3;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                random_cone_dir(&p, &v, arg0->radius * 0.5f, 0x87, 0, 0);
                p.x += arg0->pos.x;
                p.y += arg0->pos.y;
                p.z += arg0->pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 16.0);
                b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 106.666664f)) + (f64)0.9f);
                c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                Sfx_SpawnDebris(&p, &v, a, b, c);
            }
        }
        break;
    case TIE_DEATH_TRAIL:
        arg0->state = 2;
        arg0->trailing = 1;
        switch ((s16)Rand_Next() % 3) {
        case TIE_TRAIL_DUST:
            dust_cloud_emitter_spawn(arg0, arg0->ai->obj_id, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case TIE_TRAIL_DEBRIS:
            debris_trail_emitter_create(arg0->ai->obj_id, arg0, 0.6f, 20.0f, 3.0f);
            break;
        case TIE_TRAIL_SMOKE:
            smoke_trail_emitter_spawn(arg0, arg0->ai->obj_id, 1.0f, 0.5f, 0, 5.0f);
            break;
        }
        break;
    case TIE_DEATH_ION:
    default:
        arg0->state = 2;
        arg0->trailing = 1;
        break;
    }
    do {
        arg0->spin_axis.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.y = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
    } while (vec3_length(&arg0->spin_axis) == 0.0f);
    hal_VecNormalize(&arg0->spin_axis);
    arg0->spin_speed = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 6.4f)) + 8.0);
    if (arg0->kind != 4 && arg0->engineOn != 0) {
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

s32 AiMove_SetFlags(TieGameObj *arg0, u16 arg1, void *arg2) {
    extern s16 Rand_Next(void);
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
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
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
        case ACTORTYPE_TIE_BOMBER:
            variant = 2;
            tie->inst = hob_inst_create("tie_bomber");
            break;
        case ACTORTYPE_TIE_INTERCEPTOR:
            variant = 1;
            tie->inst = hob_inst_create("tie_inter");
            break;
        case ACTORTYPE_TIE_D:
            variant = 3;
            tie->inst = hob_inst_create("tie_d");
            break;
        case ACTORTYPE_CLOUD_CAR:
            variant = 4;
            tie->inst = hob_inst_create("v_tcc_hi");
            break;
        case ACTORTYPE_TIE_FIGHTER:
        default:
            variant = 0;
            tie->inst = hob_inst_create("tie_fighter");
            break;
        }
        tie->inst->lodDist = &g_tie_fighter_lod_dist;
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
        pose_set_euler(tie, a->rot.x, a->rot.y, a->rot.z);
        tie->body.vel.x = tie->body.vel.y = tie->body.vel.z = 0.0001f;
        pose_to_mtx34_vec_scale(&tie->inst->mat, tie, &a->scale);
        arg0->frame = tie;
        arg0->inst = tie->inst;
        tie->objNode = actor_list_add(g_ObjListIds[0x1C / 2], arg0);
        tie->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
        tie->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xA / 2) : 0], arg0);
        if (a->in_radar != 0) {
            tie->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            tie->radarNode = 0xFFFF;
        }
        actor_ai_create(&tie->ai, 0, arg0, Tie_OnAiReset, (arg1 != 1) ? (void *)alt : NULL);
        tie->kind = variant;
        tie->engineOn = 0;
        if (pathName[0] == '+') {
            u16 flags = 0;
            AiMove_StartFollow(tie->ai, pathName + 1,
                               *(f32 *)((u32)(g_Difficulty * 4) + (u32)tie->actor + 0x90),
                               tie->actor->follow_b0, tie->actor->follow_ac);
            if (tie->actor->followFlag40 != 0) {
                flags |= 0x40;
            }
            if (tie->actor->followFlag80 != 0) {
                flags |= 0x80;
            }
            ai_path_update_flags(tie->ai, flags, (u16)~flags);
            start_tie_sfx(tie, variant);
        } else if (pathName[0] != '-') {
            ai_path_attach_ex(tie->ai, Actor_Find(pathName),
                               *(s32 *)((u32)(g_Difficulty * 4) + (u32)tie->actor + 0x90),
                               tie->actor->pathStart, tie->actor->liftDist, tie->actor->liftRoll, 2.0f);
            ai_path_set_turbulence(tie->ai, tie->actor->speedVariance, 2.0f, 10.0f);
            start_tie_sfx(tie, variant);
        }
        switch (tie->kind) {
        case TIE_INTERCEPTOR:
            tie->shadow = shadow_mesh_alloc(0.22f, 0.35f, 9);
            break;
        case TIE_BOMBER:
            tie->shadow = shadow_mesh_alloc(0.35f, 0.23f, 0xD);
            break;
        case TIE_DEFENDER:
            tie->shadow = shadow_mesh_alloc(0.22f, 0.35f, 9);
            break;
        case TIE_TCC:
            tie->shadow = NULL;
            break;
        case TIE_FIGHTER:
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
    case MSG_DESTROY:
        Ai_OnDestroyed(tie->ai, ai_get_hp(tie->ai) <= 0, tie->actor, 0, tie->actor->destroyed);
        if (tie->engineOn != 0) {
            _sndRemoveEmitter(&tie->engine);
        }
        if (tie->shadow != NULL) {
            heap_free(tie->shadow);
        }
        actor_ai_destroy(&tie->ai);
        hob_inst_destroy(tie->inst);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)arg2;
        L3d_CheckZone(tie, dt, tie->actor->zones);
        switch (tie->state) {
        case TIE_NEW:
            tie->state = 1;
        case TIE_FLYING:
            AiMove_Update(tie->ai, dt);
            ai_acquire_target(tie->ai, tie->actor->targetMode, 6, dt);
            Tie_UpdateGuns(tie, dt);
            break;
        case TIE_FALLING:
            Tie_UpdateDying(tie, dt);
            break;
        case TIE_ON_LAND: {
            if (tie->trailing != 0) {
                s32 count = (s16)(Rand_Next() % 2) + 3;
                s32 i;
                for (i = 0; i < count; i++) {
                    f32 spin;
                    f32 life;
                    f32 scale;
                    random_cone_dir(&u1.pv.p, &u1.pv.v, tie->radius * 0.5f, 0x5A, 0, 0);
                    u1.pv.p.x += tie->body.pos.x;
                    u1.pv.p.y += tie->body.pos.y;
                    u1.pv.p.z += tie->body.pos.z;
                    vec3_scale_random_range(&u1.pv.v, 3.0f, 4.0f);
                    spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 27.0);
                    life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 160.0f)) + 0.5);
                    scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + 0.2f);
                    Sfx_SpawnDebris(&u1.pv.p, &u1.pv.v, spin, life, scale);
                }
            }
            shockwave_spawn_flat(&tie->body.pos, 0, 0, 1.0f, 1.0f);
            ion_spark_spawn(&tie->body.pos, tie->radius * 4.0f);
            Shockwave_Spawn(&tie->body.pos);
            sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 24.0f, 0.8f, 0, 0x20, 0x7F, 0x50);
            actor_destroy(arg0->id);
            return 1;
        }
        case TIE_VANISH:
            actor_destroy(arg0->id);
            return 1;
        case TIE_IN_WATER: {
            s32 count = (s16)(Rand_Next() % 3) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                Vec3f p;
                Vec3f v;
                f32 spin;
                f32 life;
                f32 scale;
                random_cone_dir(&p, &v, tie->radius * 0.5f, 0x50, 0, 0);
                p.x += tie->body.pos.x;
                p.y += tie->body.pos.y;
                p.z += tie->body.pos.z;
                vec3_scale_random_range(&v, 1.5f, 3.5f);
                spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f)) + 1.0);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                Sfx_SpawnDebris(&p, &v, spin, life, scale);
                Sfx_SpawnSmokePuff(&p, 0.1f, 0.4f);
            }
            water_splash_spawn(&tie->body.pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
            Shockwave_Spawn(&tie->body.pos);
            sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 20.0f, 0.8f, 0, 0x72, 0x7F, 0x50);
            actor_destroy(arg0->id);
            return 1;
        }
        default:
            break;
        }
        if (tie->actor->removeWhenFar == 0 || level_obj_in_despawn_range(tie) != 0) {
            tie->farTicks = 0;
        } else {
            tie->farTicks++;
            if (tie->farTicks > 0x14) {
                actor_destroy(arg0->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(tie->ai);
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(arg0, arg2);
        return 1;
    case MSG_DRAW: {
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
    case MSG_CONTACT: {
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
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)arg2;
        if (ai_get_hp(tie->ai) > 0) {
            weapon_hit_fx_spawn(hit);
            if (tie->kind != 4) {
                sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x5A);
            } else {
                sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 12.0f, 0.5f, 0, 0x29, 0x6E, 0x50);
            }
            if (ai_get_faction(tie->ai) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(tie->ai, hit->damage) <= 0) {
                actor_list_remove(tie->objNode, arg0);
                actor_list_remove(tie->targetNode, arg0);
                actor_list_remove(tie->sideNode, arg0);
                if (tie->radarNode != 0xFFFF) {
                    actor_list_remove(tie->radarNode, arg0);
                }
                actor_list_add(g_ObjListMisc, arg0);
                Tie_SpawnEffects(tie, hit->sourceId, hit->shooterId, hit->type);
                Actor_ApplyFlags(tie->actor->destroyed[2], tie->actor->destroyed[3], tie->actor->destroyed[0],
                              tie->actor->destroyed[1], tie->actor->destroyed[4], tie->actor->destroyed[5]);
                Ai_CountMode1(arg0);
                actor_entry_mark_dead(arg0);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        NoteMsg *note = (NoteMsg *)arg2;
        switch (note->kind) {
        case NOTE_USER:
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
        case NOTE_RELAY_HIT: {
            u1.hit.sourceId = note->u.hit.sourceId;
            u1.hit.shooterId = 0xFFFF;
            u1.hit.type = 7;
            u1.hit.damage = note->u.hit.damage;
            u1.hit.pos = NULL;
            actor_send_msg(arg0->id, 5, &u1.hit);
            break;
        }
        case NOTE_FOLLOW: {
            u8 *name = note->u.str;
            if (name[0] == '+') {
                u16 flags = 0;
                AiMove_StartFollow(tie->ai, name + 1, ai_path_get_speed(tie->ai),
                                   tie->actor->follow_b0, tie->actor->follow_ac);
                if (tie->actor->followFlag40 != 0) {
                    flags |= 0x40;
                }
                if (tie->actor->followFlag80 != 0) {
                    flags |= 0x80;
                }
                ai_path_update_flags(tie->ai, flags, (u16)~flags);
            }
            break;
        }
        case NOTE_SIDE:
            if (ai_get_hp(tie->ai) > 0) {
                actor_list_remove(tie->targetNode, arg0);
                tie->targetNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                actor_list_remove(tie->sideNode, arg0);
                tie->sideNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (tie->radarNode != 0xFFFF) {
                    actor_list_remove(tie->radarNode, arg0);
                    if (tie->actor->in_radar != 0) {
                        tie->radarNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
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

void Tie_OnAiReset(void *arg0) {
    extern void Ai_SetMode();

    TieVars *tie = ((TieGameObj *)arg0)->data;
    TieActor *actor = tie->actor;
    TieActor *diff_actor;

    tie->state = 0;
    tie->bombing = 0;
    tie->resetFlags = 0;
    Ai_InitHealth(tie->ai, &tie->actor->health, tie->actor);
    diff_actor = (TieActor *)((s32)g_Difficulty * 4 + (u32)actor);
    ai_target_cone_init(tie->ai, diff_actor->cone, diff_actor->range, diff_actor->playerCone, diff_actor->playerRange);
    Ai_SetMode(tie->ai, tie->actor->side);
    ai_set_weapon_slot(tie->ai, actor->gunPeriod, actor->gunPause, actor->gunShots, actor->gunVariance, &Tie_AimGun, 0, 10.0f, 15.0f, 0.0f);
}
