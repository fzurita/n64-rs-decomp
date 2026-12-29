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
    F5_PTR_CELL(void) model;
    s32 cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x8A - 0x3C];
    s16 kind;
} ShipVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ShipVars) vars;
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
    F5_PTR_CELL(void) ai;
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
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(AiCfg) cfg;
    F5_PTR_CELL(void) ai;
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
    F5_PTR_CELL(ObjAI) ai;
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
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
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
    f32 speedVariance;
    f32 liftDist;
    f32 liftRoll;
    f32 pathStart;
    s32 followFlag40;
    s32 followFlag80;
    s32 followSkill;
    f32 followTurnRate;
    s32 side;
    s32 in_radar;
    s32 targetMode;
    f32 cone;
    f32 range;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    f32 shotTurn;
    s32 bombs;
} TieActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    F5_PTR_CELL(u8) name;
    F5_PTR_CELL(AppearObj) appearObj;
    F5_PTR_CELL(Vec3f) appearPos;
    F5_PTR_CELL(TieActor) cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    F5_PTR_CELL(Vec3f) pos;
} HitMsg;
typedef struct {
    F5_PTR_CELL(void) view;
    s32 pad4;
    F5_PTR_CELL(void) drawList;
} DrawArg;
typedef struct {
    union {
        s32 i;
        F5_PTR_CELL(u8) str;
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
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(TieActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ShadowObj) shadow;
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
    F5_PTR_CELL(TieVars) data;
    F5_PTR_CELL(TieVars) frame;
    F5_PTR_CELL(ModelInst) inst;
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

extern u8 ai_check_line_of_fire(void *, Mat3x4 *, void *, f32 *);
extern s32 ai_get_target_id(void *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern u8 Ai_FindTargetNear(void *, f32, s32);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 ai_get_weapon_rate_scale(void *);
extern s32 ai_set_weapon_rate_scale(void *, f32);
extern f64 fabs(f64);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern Vec3f *Player_GetFrame(s32);
extern u16 Player_GetObjId(s32);
extern u16 debris_trail_emitter_create(u16, void *, f32, f32, f32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, ShipObj *, Vec3f *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(ShipObj *, u16, f32, f32, f32, f32);
extern u16 smoke_trail_emitter_spawn(void *, u16, f32, f32, f32, f32);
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
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_to_mtx34_scaled(Mat3x4 *, TieVars *, f32);
extern void pose_to_mtx34_vec_scale(Mat3x4 *, TieVars *, Vec3f *);
extern void pose_set_euler(TieVars *, f32, f32, f32);
extern void Shockwave_Spawn(Vec3f *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern ShadowObj *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern void shockwave_spawn_flat(void *, void *, void *, f32, f32);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern void sndFXPitchbend(u32, u16);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void actor_entry_mark_dead(TieGameObj *);
extern void Ai_CountMode1(TieGameObj *);
extern s32 AiMove_StartFollow(void *, const u8 *, f32, f32, s32);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern s32 ai_path_set_turbulence(void *, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern void ai_path_update_flags(void *, s32, s32);
extern f32 ai_path_get_speed(void *);
extern void ai_path_apply_impulse(void *, void *);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 actor_send_msg(u16, u32, void *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern u16 ai_fire_projectile(void *, s32, void *, void *, u8, f32, f32);
extern s16 Rand_Next(void);
extern void *Obj_GetFrame(u16);
extern void ion_spark_spawn(void *, f32);
extern s32 sndEmitterVoiceID(s32 *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
void Tie_OnAiReset(void *obj);

s32 Tie_AimGun(GameObj *obj, s32 barrelStep) {
    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 localMtx;
    ShotMsg msg;
    ShipVars *sv = F5_PTR_GET(obj->vars, ShipVars);

    msg.type = 0;
    msg.target_id = ai_get_target_id(F5_PTR_GET(sv->ai, void));
    msg.scriptVal = g_ScriptValue;
    switch (sv->kind) {
    case TIE_FIGHTER:
    case TIE_BOMBER:
    case TIE_DEFENDER:
        if (barrelStep == 0) {
            ai_set_weapon_sub_delay(F5_PTR_GET(sv->ai, void), 1.0f / 30.0f, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "a_b", 0, &m0, NULL, 0);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "a_b", 1, &m0, NULL, 0);
        }
        msg.shotTurn = *F5_PTR(f32, (u32)(g_Difficulty * 4) + (u32)sv->cfg + 0xE0);
        if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, NULL, NULL) == 1) {
            actor_send_msg(ai_fire_projectile(F5_PTR_GET(sv->ai, void), 4, &m0, &kTieSpread, 1, 10.0f, -1.0f), 0xA, &msg);
            sndAddEmitter(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case TIE_INTERCEPTOR:
        if (barrelStep == 0) {
            ai_set_weapon_sub_delay(F5_PTR_GET(sv->ai, void), 1.0f / 6.0f, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "a_b", 0, &m0, &localMtx, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "a_b", 1, &m1, &localMtx, 1);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "c_d", 0, &m0, &localMtx, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "c_d", 1, &m1, &localMtx, 1);
        }
        msg.shotTurn = *F5_PTR(f32, (u32)(g_Difficulty * 4) + (u32)sv->cfg + 0xE0);
        if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, NULL, NULL) == 1) {
            actor_send_msg(ai_fire_projectile(F5_PTR_GET(sv->ai, void), 4, &m0, &kTieSpread, 1, 10.0f, -1.0f), 0xA, &msg);
            actor_send_msg(ai_fire_projectile(F5_PTR_GET(sv->ai, void), 4, &m1, &kTieSpread, 1, 10.0f, -1.0f), 0xA, &msg);
            sndAddEmitter(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case TIE_TCC:
        if (barrelStep == 0) {
            ai_set_weapon_sub_delay(F5_PTR_GET(sv->ai, void), 1.0f / 15.0f, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "a_b", 0, &m0, NULL, 0);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(sv->model, void), "a_b", 1, &m0, NULL, 0);
        }
        if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, NULL, NULL) == 1) {
            ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0, &m0, &kTieSpread, 1, 10.0f, -1.0f);
            sndAddEmitter(NULL, sv, &sv->vel, 15.0f, 0.2f, 0, 0x30, 0x6E, 0x3C);
        }
        break;
    }
    return 0;
}

void Tie_UpdateDying(FallingObj *ship, f32 dt) {
    Quat q;
    Vec3f rotVec;
    f32 ground_y;

    if (ship->state == 2) {
        ship->pos.x += ship->vel.x * dt;
        ship->pos.y += ship->vel.y * dt;
        ship->pos.z += ship->vel.z * dt;
        if (Ai_FindTargetNear(F5_PTR_GET(ship->ai, void), dt, 100) == 1) {
            ship->state = 3;
        }
        ship->vel.y += dt * 2.2f;
        ground_y = World_GetHeight(ship->pos.x, ship->pos.z, &g_HeightCache, NULL);
        if (ground_y < ship->pos.y) {
            ship->pos.y = ground_y;
            ship->state = (World_GetSurfaceType(ship->pos.x, ship->pos.z, &g_HeightCache) == 0) ? 3 : 4;
        }
        quat_from_unit_axis_angle(&q, &ship->axis, -ship->ang_vel);
        quat_rotate_vector(&q, &ship->fwd, &rotVec);
        ship->fwd = rotVec;
        quat_rotate_vector(&q, &ship->up, &rotVec);
        ship->up = rotVec;
        ship->enginePitch += (u32)(dt * 2497.561f);
        if (ship->enginePitch >= 0x4000) {
            ship->enginePitch = 0x3FFF;
        }
    }
}

void Tie_UpdateGuns(AiObj *ship, f32 dt) {
    BombLaunchMtx mat;
    BombInitMsg msg;
    f32 saved;
    u16 id;

    if (ai_is_target_in_alt_cone(F5_PTR_GET(ship->ai, void)) == 1) {
        ai_update_weapon(F5_PTR_GET(ship->ai, void), dt, 0.0f, 0);
    }
    if (ship->bombing != 0) {
        ship->timer -= dt;
        if (ship->timer <= 0.0f) {
            s32 *base = F5_PTR_GET(ship->cfg, AiCfg)->ammo;
            s32 *ammo = F5_PTR(s32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(base));
            if (*ammo > 0) {
                (*ammo)--;
                ship->timer = ship->reload;
                hob_inst_get_hardpoint(F5_PTR_GET(ship->model, void), "c", 0, &mat, 0, 0);
                if (ship->bombsFall == 1) {
                    mat.vx = 0.0f;
                    mat.vz = 0.0f;
                    mat.vy = 4.0f;
                } else {
                    mat.vx = ship->vx;
                    mat.vy = ship->vy + 4.0f;
                    mat.vz = ship->vz;
                }
                saved = ai_get_weapon_rate_scale(F5_PTR_GET(ship->ai, void));
                ai_set_weapon_rate_scale(F5_PTR_GET(ship->ai, void), ship->bombDamage);
                id = ai_fire_projectile(F5_PTR_GET(ship->ai, void), 9, &mat, NULL, 0, 0.0f, -1.0f);
                ai_set_weapon_rate_scale(F5_PTR_GET(ship->ai, void), saved);
                msg.type = 6;
                msg.value = ship->bombValue;
                actor_send_msg(id, 10, &msg);
                sndAddEmitter(NULL, ship, &ship->vx, 14.0f, 0.8f, 0, 0x2F, 0x6E, 0x3C);
                ship->bombsLeft--;
                if (ship->bombsLeft <= 0) {
                    ship->bombing = 0;
                }
            } else {
                ship->bombing = 0;
            }
        }
    }
}

void Tie_SpawnEffects(ShipObj *ship, u16 sourceId, u16 shooterId, s32 hitType) {
    Vec3f v;
    Vec3f p;
    s32 mode = 1;

    if (hitType == 0) {
        if (shooterId == Player_GetObjId(0)) {
            Vec3f *ppos = Player_GetFrame(0);
            v.x = ppos->x - ship->pos.x;
            v.y = ppos->y - ship->pos.y;
            v.z = ppos->z - ship->pos.z;
            if (vec3_length(&v) < 3.0f) {
                if (three_component_dot_product(&((ObjPosFwd *)Obj_GetFrame(sourceId))->fwd, &ship->fwd) < -0.9396926f) {
                    mode = 0;
                }
            }
        }
    }
    if (hitType == 0xC) {
        mode = 2;
    }
    switch (mode) {
    case TIE_DEATH_INSTANT:
        ion_spark_spawn(ship, ship->radius * 4.0f);
        fx_random_dir_toward_camera(NULL, &v, 0.0f, 0, 5, 1);
        shockwave_spawn(1, ship, &v, NULL, 0.1f, 0.7f, 0.15f, 1.0f);
        ship->state = 5;
        if ((Rand_Next() & 1) != 0) {
            s32 count = ((s16)Rand_Next() % 2) + 3;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                random_cone_dir(&p, &v, ship->radius * 0.5f, 0x87, 0, 0);
                p.x += ship->pos.x;
                p.y += ship->pos.y;
                p.z += ship->pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 16.0);
                b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 106.666664f)) + (f64)0.9f);
                c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                Sfx_SpawnDebris(&p, &v, a, b, c);
            }
        }
        break;
    case TIE_DEATH_TRAIL:
        ship->state = 2;
        ship->trailing = 1;
        switch ((s16)Rand_Next() % 3) {
        case TIE_TRAIL_DUST:
            dust_cloud_emitter_spawn(ship, F5_PTR_GET(ship->ai, ObjAI)->obj_id, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case TIE_TRAIL_DEBRIS:
            debris_trail_emitter_create(F5_PTR_GET(ship->ai, ObjAI)->obj_id, ship, 0.6f, 20.0f, 3.0f);
            break;
        case TIE_TRAIL_SMOKE:
            smoke_trail_emitter_spawn(ship, F5_PTR_GET(ship->ai, ObjAI)->obj_id, 1.0f, 0.5f, 0, 5.0f);
            break;
        }
        break;
    case TIE_DEATH_ION:
    default:
        ship->state = 2;
        ship->trailing = 1;
        break;
    }
    do {
        ship->spin_axis.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
        ship->spin_axis.y = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
        ship->spin_axis.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
    } while (vec3_length(&ship->spin_axis) == 0.0f);
    hal_VecNormalize(&ship->spin_axis);
    ship->spin_speed = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 6.4f)) + 8.0);
    if (ship->kind != 4 && ship->engineOn != 0) {
        sndAddEmitter(NULL, ship, &ship->vel, 24.0f, 0.8f, 0, 0, 0x7F, 0x50);
        sndFXVolume(sndEmitterVoiceID(&ship->snd_handle), 0x7F);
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

s32 AiMove_SetFlags(TieGameObj *obj, u16 msg, void *param) {
    TieVars *tie = F5_PTR_GET(obj->data, TieVars);
    union {
        struct {
            Vec3f p;
            s32 pad;
            Vec3f v;
        } pv;
        Vec3f d;
        HitMsg hit;
    } u1;

    switch (msg) {
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
        TieActor *a = (TieActor *)param;
        SpawnAltParams *alt = (SpawnAltParams *)param;
        u8 *pathName;
        s16 variant;

        if (obj->flags & 0x20) {
            a = F5_PTR_GET(alt->cloneParam, TieActor);
            F5_PTR_SET(tie->actor, TieActor, a);
        } else {
            F5_PTR_SET(tie->actor, TieActor, a);
        }
        switch (a->baseType) {
        case ACTORTYPE_TIE_BOMBER:
            variant = 2;
            F5_PTR_SET(tie->inst, ModelInst, hob_inst_create("tie_bomber"));
            break;
        case ACTORTYPE_TIE_INTERCEPTOR:
            variant = 1;
            F5_PTR_SET(tie->inst, ModelInst, hob_inst_create("tie_inter"));
            break;
        case ACTORTYPE_TIE_D:
            variant = 3;
            F5_PTR_SET(tie->inst, ModelInst, hob_inst_create("tie_d"));
            break;
        case ACTORTYPE_CLOUD_CAR:
            variant = 4;
            F5_PTR_SET(tie->inst, ModelInst, hob_inst_create("v_tcc_hi"));
            break;
        case ACTORTYPE_TIE_FIGHTER:
        default:
            variant = 0;
            F5_PTR_SET(tie->inst, ModelInst, hob_inst_create("tie_fighter"));
            break;
        }
        F5_PTR_SET(F5_PTR_GET(tie->inst, ModelInst)->lodDist, void, &g_tie_fighter_lod_dist);
        if (msg == 1) {
            tie->body.pos.x = a->pos.x;
            tie->body.pos.y = a->pos.y;
            tie->body.pos.z = a->pos.z;
            pathName = F5_PTR(u8, (u32)a->path_off + F5_PTR_ADDR(a));
        } else if (F5_PTR_GET(alt->appearObj, AppearObj)->noHealth == 3) {
            tie->body.pos = *F5_PTR_GET(alt->appearPos, Vec3f);
            pathName = F5_PTR_GET(alt->name, u8);
        } else {
            pathName = F5_PTR(u8, (u32)a->path_off + F5_PTR_ADDR(a));
            if (pathName != NULL && pathName[0] == '+') {
                tie->body.pos = *F5_PTR_GET(alt->appearPos, Vec3f);
            } else {
                tie->body.pos.x = 0.0f;
                tie->body.pos.y = 0.0f;
                tie->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        pose_set_euler(tie, a->rot.x, a->rot.y, a->rot.z);
        tie->body.vel.x = tie->body.vel.y = tie->body.vel.z = 0.0001f;
        pose_to_mtx34_vec_scale(&F5_PTR_GET(tie->inst, ModelInst)->mat, tie, &a->scale);
        F5_PTR_SET(obj->frame, TieVars, tie);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(tie->inst, ModelInst));
        tie->objNode = actor_list_add(g_ObjListIds[0x1C / 2], obj);
        tie->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
        tie->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xA / 2) : 0], obj);
        if (a->in_radar != 0) {
            tie->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
        } else {
            tie->radarNode = 0xFFFF;
        }
        actor_ai_create(&tie->ai, 0, obj, Tie_OnAiReset, (msg != 1) ? (void *)alt : NULL);
        tie->kind = variant;
        tie->engineOn = 0;
        if (pathName[0] == '+') {
            u16 flags = 0;
            AiMove_StartFollow(F5_PTR_GET(tie->ai, void), pathName + 1,
                               *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(tie->actor, TieActor)) + 0x90),
                               F5_PTR_GET(tie->actor, TieActor)->followTurnRate, F5_PTR_GET(tie->actor, TieActor)->followSkill);
            if (F5_PTR_GET(tie->actor, TieActor)->followFlag40 != 0) {
                flags |= 0x40;
            }
            if (F5_PTR_GET(tie->actor, TieActor)->followFlag80 != 0) {
                flags |= 0x80;
            }
            ai_path_update_flags(F5_PTR_GET(tie->ai, void), flags, (u16)~flags);
            start_tie_sfx(tie, variant);
        } else if (pathName[0] != '-') {
            ai_path_attach_ex(F5_PTR_GET(tie->ai, void), Actor_Find(pathName),
                               *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(tie->actor, TieActor)) + 0x90),
                               F5_PTR_GET(tie->actor, TieActor)->pathStart, F5_PTR_GET(tie->actor, TieActor)->liftDist, F5_PTR_GET(tie->actor, TieActor)->liftRoll, 2.0f);
            ai_path_set_turbulence(F5_PTR_GET(tie->ai, void), F5_PTR_GET(tie->actor, TieActor)->speedVariance, 2.0f, 10.0f);
            start_tie_sfx(tie, variant);
        }
        switch (tie->kind) {
        case TIE_INTERCEPTOR:
            F5_PTR_SET(tie->shadow, ShadowObj, shadow_mesh_alloc(0.22f, 0.35f, 9));
            break;
        case TIE_BOMBER:
            F5_PTR_SET(tie->shadow, ShadowObj, shadow_mesh_alloc(0.35f, 0.23f, 0xD));
            break;
        case TIE_DEFENDER:
            F5_PTR_SET(tie->shadow, ShadowObj, shadow_mesh_alloc(0.22f, 0.35f, 9));
            break;
        case TIE_TCC:
            F5_PTR_SET(tie->shadow, ShadowObj, NULL);
            break;
        case TIE_FIGHTER:
        default:
            F5_PTR_SET(tie->shadow, ShadowObj, shadow_mesh_alloc(0.24f, 0.24f, 9));
            break;
        }
        if (F5_PTR_GET(tie->shadow, ShadowObj) != NULL) {
            F5_PTR_GET(tie->shadow, ShadowObj)->fadeHeight = 7.0f;
            F5_PTR_GET(tie->shadow, ShadowObj)->heightShift = 1.0f;
        }
        tie->farTicks = 0;
        tie->radius = F5_PTR_GET(F5_PTR_GET(tie->inst, ModelInst)->def, ModelDef)->sphereScale * F5_PTR_GET(tie->actor, TieActor)->scale.x;
        break;
    }
    case MSG_DESTROY:
        Ai_OnDestroyed(F5_PTR_GET(tie->ai, void), ai_get_hp(F5_PTR_GET(tie->ai, void)) <= 0, F5_PTR_GET(tie->actor, TieActor), 0, F5_PTR_GET(tie->actor, TieActor)->destroyed);
        if (tie->engineOn != 0) {
            _sndRemoveEmitter(&tie->engine);
        }
        if (F5_PTR_GET(tie->shadow, ShadowObj) != NULL) {
            heap_free(F5_PTR_GET(tie->shadow, ShadowObj));
        }
        actor_ai_destroy(&tie->ai);
        hob_inst_destroy(F5_PTR_GET(tie->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)param;
        L3d_CheckZone(tie, dt, F5_PTR_GET(tie->actor, TieActor)->zones);
        switch (tie->state) {
        case TIE_NEW:
            tie->state = 1;
        case TIE_FLYING:
            AiMove_Update(F5_PTR_GET(tie->ai, void), dt);
            ai_acquire_target(F5_PTR_GET(tie->ai, void), F5_PTR_GET(tie->actor, TieActor)->targetMode, 6, dt);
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
            actor_destroy(obj->id);
            return 1;
        }
        case TIE_VANISH:
            actor_destroy(obj->id);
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
            actor_destroy(obj->id);
            return 1;
        }
        default:
            break;
        }
        if (F5_PTR_GET(tie->actor, TieActor)->removeWhenFar == 0 || level_obj_in_despawn_range(tie) != 0) {
            tie->farTicks = 0;
        } else {
            tie->farTicks++;
            if (tie->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(tie->ai, void));
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, param);
        return 1;
    case MSG_DRAW: {
        DrawArg *args = (DrawArg *)param;
        if (tie->state == 2) {
            pose_to_mtx34_scaled(&F5_PTR_GET(tie->inst, ModelInst)->mat, tie, F5_PTR_GET(tie->actor, TieActor)->scale.x);
            if (tie->engineOn != 0) {
                sndUpdateEmitter(&tie->engine, &tie->body.pos, &tie->body.vel, 0x7F);
                sndFXPitchbend(sndEmitterVoiceID(&tie->engine), tie->enginePitch);
            }
        } else if (tie->state != 3) {
            pose_to_mtx34_scaled(&F5_PTR_GET(tie->inst, ModelInst)->mat, tie, F5_PTR_GET(tie->actor, TieActor)->scale.x);
            if (tie->engineOn != 0) {
                sndUpdateEmitter(&tie->engine, &tie->body.pos, &tie->body.vel, 0x7F);
            }
        }
        Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(tie->inst, ModelInst), tie, tie->radius);
        if (F5_PTR_GET(tie->shadow, ShadowObj) != NULL) {
            shadow_mesh_submit(F5_PTR_GET(args->drawList, void), F5_PTR_GET(args->view, void), tie, F5_PTR_GET(tie->shadow, ShadowObj));
        }
        break;
    }
    case MSG_CONTACT: {
        u16 *who = (u16 *)param;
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
                ai_path_apply_impulse(F5_PTR_GET(tie->ai, void), &u1.d);
            }
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)param;
        if (ai_get_hp(F5_PTR_GET(tie->ai, void)) > 0) {
            weapon_hit_fx_spawn(hit);
            if (tie->kind != 4) {
                sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x5A);
            } else {
                sndAddEmitter(0, &tie->body.pos, &tie->body.vel, 12.0f, 0.5f, 0, 0x29, 0x6E, 0x50);
            }
            if (ai_get_faction(F5_PTR_GET(tie->ai, void)) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(F5_PTR_GET(tie->ai, void), hit->damage) <= 0) {
                actor_list_remove(tie->objNode, obj);
                actor_list_remove(tie->targetNode, obj);
                actor_list_remove(tie->sideNode, obj);
                if (tie->radarNode != 0xFFFF) {
                    actor_list_remove(tie->radarNode, obj);
                }
                actor_list_add(g_ObjListMisc, obj);
                Tie_SpawnEffects(tie, hit->sourceId, hit->shooterId, hit->type);
                Actor_ApplyFlags(F5_PTR_GET(tie->actor, TieActor)->destroyed[2], F5_PTR_GET(tie->actor, TieActor)->destroyed[3], F5_PTR_GET(tie->actor, TieActor)->destroyed[0],
                              F5_PTR_GET(tie->actor, TieActor)->destroyed[1], F5_PTR_GET(tie->actor, TieActor)->destroyed[4], F5_PTR_GET(tie->actor, TieActor)->destroyed[5]);
                Ai_CountMode1(obj);
                actor_entry_mark_dead(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        NoteMsg *note = (NoteMsg *)param;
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
            F5_PTR_SET(u1.hit.pos, Vec3f, NULL);
            actor_send_msg(obj->id, 5, &u1.hit);
            break;
        }
        case NOTE_FOLLOW: {
            u8 *name = F5_PTR_GET(note->u.str, u8);
            if (name[0] == '+') {
                u16 flags = 0;
                AiMove_StartFollow(F5_PTR_GET(tie->ai, void), name + 1, ai_path_get_speed(F5_PTR_GET(tie->ai, void)),
                                   F5_PTR_GET(tie->actor, TieActor)->followTurnRate, F5_PTR_GET(tie->actor, TieActor)->followSkill);
                if (F5_PTR_GET(tie->actor, TieActor)->followFlag40 != 0) {
                    flags |= 0x40;
                }
                if (F5_PTR_GET(tie->actor, TieActor)->followFlag80 != 0) {
                    flags |= 0x80;
                }
                ai_path_update_flags(F5_PTR_GET(tie->ai, void), flags, (u16)~flags);
            }
            break;
        }
        case NOTE_SIDE:
            if (ai_get_hp(F5_PTR_GET(tie->ai, void)) > 0) {
                actor_list_remove(tie->targetNode, obj);
                tie->targetNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
                actor_list_remove(tie->sideNode, obj);
                tie->sideNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0xE / 2) : (0x12 / 2)], obj);
                if (tie->radarNode != 0xFFFF) {
                    actor_list_remove(tie->radarNode, obj);
                    if (F5_PTR_GET(tie->actor, TieActor)->in_radar != 0) {
                        tie->radarNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(tie->ai, void), note->u.i);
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

void Tie_OnAiReset(void *obj) {
    TieVars *tie = F5_PTR_GET(((TieGameObj *)obj)->data, TieVars);
    TieActor *actor = F5_PTR_GET(tie->actor, TieActor);
    TieActor *diff_actor;

    tie->state = 0;
    tie->bombing = 0;
    tie->resetFlags = 0;
    Ai_InitHealth(F5_PTR_GET(tie->ai, void), &F5_PTR_GET(tie->actor, TieActor)->health, F5_PTR_GET(tie->actor, TieActor));
    diff_actor = F5_PTR(TieActor, (s32)g_Difficulty * 4 + F5_PTR_ADDR(actor));
    ai_target_cone_init(F5_PTR_GET(tie->ai, void), diff_actor->cone, diff_actor->range, diff_actor->playerCone, diff_actor->playerRange);
    Ai_SetMode(F5_PTR_GET(tie->ai, void), F5_PTR_GET(tie->actor, TieActor)->side);
    ai_set_weapon_slot(F5_PTR_GET(tie->ai, void), actor->gunPeriod, actor->gunPause, actor->gunShots, actor->gunVariance, &Tie_AimGun, 0, 10.0f, 15.0f, 0.0f);
}
