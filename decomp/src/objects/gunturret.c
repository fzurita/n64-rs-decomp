/* Merged Pure-C TU: ovl0/objects/gunturret (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef enum TurretKind {
    TURRET_GUN       = 0,
    TURRET_ARTILLERY = 1,
    TURRET_MEGA      = 2,
    TURRET_REBEL     = 3,
    TURRET_TWIN      = 4
} TurretKind;

typedef enum TurretState {
    TURRET_NEW       = 0,
    TURRET_ACTIVE    = 1,
    TURRET_EXPLODING = 2,
    TURRET_WRECK     = 3
} TurretState;

typedef struct {
    s16 kind;
    u16 target_id;
    f32 steerInterval;
    s32 maxActiveTime;
    s32 maxSpeed;
    f32 turnRate;
    s8 avoidGround;
    u8 pad15[11];
} MissileMsg;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    f32 min_p;
    f32 max_p;
} PitchLimits;
typedef struct {
    u8 pad0[0x4C];
    u32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeInfo;
typedef struct {
    u16 baseType;
    u8 pad2[0xE];
    Vec3f pos;
    Vec3f euler;
    Vec3f scale;
    u8 pad34[0x38];
    s32 health[1];
    s32 destroyed_70;
    s32 destroyed_74;
    s32 destroyed_78;
    s32 destroyed_7C;
    s32 destroyed_80;
    s32 destroyed_84;
    s32 removeWhenFar;
    s32 side;
    s32 inRadarList;
    s32 targetMode1;
    f32 cone[1];
    f32 turnRate[1];
    f32 range[1];
    f32 playerCone[1];
    f32 playerRange[1];
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    union {
        f32 gunSpread[4];
        struct {
            f32 gunSpread0;
            union {
                struct {
                    s32 ammo[1];
                    s32 fire_mode;
                    s32 homing;
                    s32 homing_time[1];
                    f32 max_height;
                } artillery;
                struct {
                    s32 mode;
                    s32 ammo[1];
                    s32 fire_mode;
                    s32 homing;
                    s32 homing_time[1];
                    f32 max_height;
                } twin;
            } sub;
        } ext;
    } weap;
} TurretActor;
typedef struct {
    ObjFrame frame;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(TurretActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) tnode_Body;
    F5_PTR_CELL(ModelNode) tnode_Guns;
    F5_PTR_CELL(ModelNode) tnode_Barrels;
    F5_PTR_CELL(NodeInfo) turretInfo;
    F5_PTR_CELL(NodeInfo) gunsInfo;
    F5_PTR_CELL(NodeInfo) barrelsInfo;
    f32 scale;
    f32 radius;
    f32 yaw;
    f32 pitch;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 farTicks;
    s16 kind;
    s16 state;
    u16 barrel;
    f32 turnRate;
    union {
        f32 f;
        s32 raw;
    } flash;
    f32 recoil;
    f32 blastTimer;
    s32 blastsLeft;
    u8 turnSound[0x44];
    u16 turnPitch;
    u8 turnSoundOn;
} TurretVars;
typedef struct {
    s32 side;
    u8 pad4[0x14];
    u8 kind;
} ActorNote;
typedef struct {
    u16 pad0;
    u16 type;
} ActorQuery;

extern s32 g_Difficulty;
extern s32 g_gunturret_shot_spread;
extern Vec3f g_gunturret_forward;
extern f32 g_TurretMuzzleY[];
extern PitchLimits g_turret_pitch_limits[];
extern u16 g_ObjListIds[];
extern u8 g_ScriptBytes[];
extern s32 g_CurrentLevelId;
extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void Ai_SetMode(void *, s32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 actor_send_msg(u16, u32, void *);
extern void Shockwave_SpawnType(Mat3x4 *, s32);
extern void * ai_get_target_pose(void *, void *);
extern s32 ai_get_target_id(void *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void pose_to_mtx34_scaled(Mat3x4 *, TurretVars *, f32);
extern void sndAddEmitterEx(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void ai_predict_target_pos(TurretVars *, Vec3f *, f32, Vec3f *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void pose_set_euler(void *, f32, f32, f32);
extern void hal_MtxIdentity(void *);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, f32 *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(GameObj *);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(GameObj *);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 sndEmitterVoiceID(void *);
extern void sndFXPitchbend(s32, u16);
extern s16 Rand_Next(void);
extern void explosion_spawn(Vec3f *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void Shockwave_Spawn(Vec3f *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern f64 fabs(f64);
extern s32 _sndRemoveEmitter(void *);
extern void ai_apply_aim_spread(void *, void *, u8);
extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
extern u16 ai_fire_projectile(void *, s32, void *, void *, u8, f32, f32);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void hal_MtxTransformPoint(void *, Vec3f *, Vec3f *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 hob_inst_get_hardpoint(void *, const void *, s32, void *, void *, s32);
extern void rot_matrix_angle_fill(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void vec3_add_inplace(void *, f32, f32, f32);
s32 Turret_AimGun_A(GameObj *wrap);
s32 Turret_AimGun_C(GameObj *obj);
s32 Turret_AimGun_D(GameObj *obj);
s32 Turret_AimGun_B(GameObj *wrap);

void Turret_OnAiReset(GameObj *obj) {
    TurretVars *s = F5_PTR_GET(obj->data, TurretVars);
    TurretActor *cfg;

    if (Ai_InitHealth(F5_PTR_GET(s->ai, void), F5_PTR_GET(s->actor, TurretActor)->health, F5_PTR_GET(s->actor, TurretActor)) > 0) {
        s->state = 0;
    } else {
        s->state = 3;
    }

    s->blastTimer = 0.0f;
    s->recoil = 0.0f;
    s->barrel = 0;
    s->flash.f = 1.0f;
    s->turnRate = g_Difficulty[F5_PTR_GET(s->actor, TurretActor)->turnRate];

    {
        s32 d = g_Difficulty;
        ai_target_cone_init(
            F5_PTR_GET(s->ai, void),
            d[F5_PTR_GET(s->actor, TurretActor)->cone],
            d[F5_PTR_GET(s->actor, TurretActor)->range],
            d[F5_PTR_GET(s->actor, TurretActor)->playerCone],
            d[F5_PTR_GET(s->actor, TurretActor)->playerRange]);
    }
    Ai_SetMode(F5_PTR_GET(s->ai, void), F5_PTR_GET(s->actor, TurretActor)->side);

    switch (s->kind) {
        case TURRET_ARTILLERY:
            cfg = F5_PTR_GET(s->actor, TurretActor);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Turret_AimGun_C, 0, 5.0f, 50.0f, g_Difficulty[cfg->weap.gunSpread]);
            break;
        case TURRET_REBEL:
            cfg = F5_PTR_GET(s->actor, TurretActor);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Turret_AimGun_B, 0, 10.0f, 15.0f, g_Difficulty[cfg->weap.gunSpread]);
            break;
        case TURRET_TWIN:
            cfg = F5_PTR_GET(s->actor, TurretActor);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Turret_AimGun_D, 0, 10.0f, 50.0f, g_Difficulty[cfg->weap.gunSpread]);
            break;
        default:
            cfg = F5_PTR_GET(s->actor, TurretActor);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Turret_AimGun_A, 0, 10.0f, 15.0f, g_Difficulty[cfg->weap.gunSpread]);
            break;
    }
}

s32 Turret_AimGun_A(GameObj *wrap) {
    Mat3x4 mat0;
    Mat3x4 mat1;
    Mat3x4 mat2;
    f32 spd0;
    f32 spd1;
    TurretVars *obj = F5_PTR_GET(wrap->data, TurretVars);

    hob_inst_get_hardpoint(F5_PTR_GET(obj->inst, ModelInst), "a_b", 0, &mat0, &mat2, 0);
    hob_inst_get_hardpoint(F5_PTR_GET(obj->inst, ModelInst), "a_b", 1, &mat1, &mat2, 1);
    ai_apply_aim_spread(F5_PTR_GET(obj->ai, void), &mat0, 0);
    ai_apply_aim_spread(F5_PTR_GET(obj->ai, void), &mat1, 1);
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat0, 0, &spd0) == 1 &&
        ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat1, 0, &spd1) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat0, &g_gunturret_shot_spread, 1, 10.0f, spd0);
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat1, &g_gunturret_shot_spread, 0, 10.0f, spd1);
        obj->flash.raw = 0;
        sndAddEmitter(NULL, obj, &obj->frame.vel, 18.0f, 0.5f, 0, 0x15, 0x7F, 0x28);
    }
    return 0;
}

static const char s_ro_a[] = "a";

s32 Turret_AimGun_C(GameObj *obj) {
    MissileMsg msg;
    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 localMtx;
    f32 dmg0;
    f32 dmg1;
    TurretVars *sv = F5_PTR_GET(obj->data, TurretVars);
    TurretActor *cfg = F5_PTR_GET(sv->actor, TurretActor);
    Vec3f *tpos = ai_get_target_pose(F5_PTR_GET(sv->ai, void), &m0);

    if (cfg->weap.ext.sub.artillery.max_height * 0.25f < tpos->y) {
        return 0;
    }
    {
        s32 *ammo_p = &cfg->weap.ext.sub.artillery.ammo[g_Difficulty];
        s32 ret = 0;
        if (*ammo_p > 0) {
            u16 id0;
            u16 id1;
            s32 n = *ammo_p - ((cfg->weap.ext.sub.artillery.fire_mode == 0) ? 2 : 1);
            *ammo_p = n;
            if (n <= 0) {
                ret = 1;
            }
            msg.kind = 0;
            id1 = 0xFFFF;
            msg.target_id = ai_get_target_id(F5_PTR_GET(sv->ai, void));
            msg.steerInterval = (f32)g_Difficulty[cfg->weap.ext.sub.artillery.homing_time] * (1.0f / 30.0f);
            msg.maxActiveTime = 0;
            msg.maxSpeed = 0;
            msg.turnRate = -1.0f;
            msg.avoidGround = 2;
            hob_inst_get_hardpoint(F5_PTR_GET(sv->inst, ModelInst), "a_b", 0, &m0, &localMtx, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->inst, ModelInst), "a_b", 1, &m1, &localMtx, 1);
            ai_apply_aim_spread(F5_PTR_GET(sv->ai, void), &m0, 0);
            ai_apply_aim_spread(F5_PTR_GET(sv->ai, void), &m1, 1);
            id0 = 0xFFFF;
            if (cfg->weap.ext.sub.artillery.fire_mode == 0) {
                if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, 0, &dmg0) == 1) {
                    id0 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m0, 0, 0, 5.0f, dmg0);
                    Shockwave_SpawnType(&m0, 0x80);
                }
                if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m1, 0, &dmg1) == 1) {
                    id1 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m1, 0, 0, 5.0f, dmg1);
                    Shockwave_SpawnType(&m1, 0x80);
                }
            } else {
                sv->barrel ^= 1;
                if (sv->barrel != 0) {
                    if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, 0, &dmg0) == 1) {
                        id0 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m0, 0, 0, 5.0f, dmg0);
                        Shockwave_SpawnType(&m0, 0x80);
                    }
                } else {
                    if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m1, 0, &dmg1) == 1) {
                        id0 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m1, 0, 0, 5.0f, dmg1);
                        Shockwave_SpawnType(&m1, 0x80);
                    }
                }
            }
            if (cfg->weap.ext.sub.artillery.homing != 0) {
                if (id0 != 0xFFFF) {
                    actor_send_msg(id0, 0xA, &msg);
                }
                if (id1 != 0xFFFF) {
                    actor_send_msg(id1, 0xA, &msg);
                }
            }
            if (id0 != 0xFFFF || id1 != 0xFFFF) {
                sndAddEmitter(NULL, sv, &sv->frame.vel, 19.0f, 0.5f, 0, 0x2F, 0x7F, 0x28);
            }
        }
        return ret;
    }
}

s32 Turret_AimGun_D(GameObj *obj) {
    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 localMtx;
    MissileMsg msg;
    f32 dmg0;
    f32 dmg1;
    TurretVars *sv = F5_PTR_GET(obj->data, TurretVars);
    TurretActor *cfg = F5_PTR_GET(sv->actor, TurretActor);

    if (cfg->weap.ext.sub.twin.mode == 0) {
        hob_inst_get_hardpoint(F5_PTR_GET(sv->inst, ModelInst), "a_b", 0, &m0, &localMtx, 0);
        hob_inst_get_hardpoint(F5_PTR_GET(sv->inst, ModelInst), "a_b", 1, &m1, &localMtx, 1);
        ai_apply_aim_spread(F5_PTR_GET(sv->ai, void), &m0, 0);
        ai_apply_aim_spread(F5_PTR_GET(sv->ai, void), &m1, 1);
        if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, 0, &dmg0) != 1) {
            return 0;
        }
        if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m1, 0, &dmg1) != 1) {
            return 0;
        }
        ai_fire_projectile(F5_PTR_GET(sv->ai, void), 2, &m0, &g_gunturret_shot_spread, 1, 10.0f, dmg0);
        ai_fire_projectile(F5_PTR_GET(sv->ai, void), 2, &m1, &g_gunturret_shot_spread, 0, 10.0f, dmg1);
        sndAddEmitter(NULL, sv, &sv->frame.vel, 18.0f, 0.5f, 0, 0x15, 0x7F, 0x28);
    } else {
        Vec3f *tpos = ai_get_target_pose(F5_PTR_GET(sv->ai, void), &m0);
        s32 *ammo_p;
        if (cfg->weap.ext.sub.twin.max_height * 0.25f < tpos->y) {
            return 0;
        }
        ammo_p = &cfg->weap.ext.sub.twin.ammo[g_Difficulty];
        if (*ammo_p <= 0) {
            return 0;
        }
        {
            u16 id0;
            u16 id1;
            *ammo_p -= (cfg->weap.ext.sub.twin.fire_mode == 0) ? 2 : 1;
            msg.kind = 0;
            id1 = 0xFFFF;
            msg.target_id = ai_get_target_id(F5_PTR_GET(sv->ai, void));
            msg.steerInterval = (f32)g_Difficulty[cfg->weap.ext.sub.twin.homing_time] * (1.0f / 30.0f);
            msg.maxActiveTime = 0;
            msg.maxSpeed = 0;
            msg.turnRate = -1.0f;
            msg.avoidGround = 2;
            hob_inst_get_hardpoint(F5_PTR_GET(sv->inst, ModelInst), "a_b", 0, &m0, &localMtx, 0);
            hob_inst_get_hardpoint(F5_PTR_GET(sv->inst, ModelInst), "a_b", 1, &m1, &localMtx, 1);
            ai_apply_aim_spread(F5_PTR_GET(sv->ai, void), &m0, 0);
            ai_apply_aim_spread(F5_PTR_GET(sv->ai, void), &m1, 1);
            id0 = 0xFFFF;
            if (cfg->weap.ext.sub.twin.fire_mode == 0) {
                if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, 0, &dmg0) == 1) {
                    id0 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m0, NULL, 0, 5.0f, dmg0);
                }
                if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m1, 0, &dmg1) == 1) {
                    id1 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m1, NULL, 0, 5.0f, dmg1);
                }
            } else {
                sv->barrel ^= 1;
                if (sv->barrel != 0) {
                    if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m0, 0, &dmg0) == 1) {
                        id0 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m0, NULL, 0, 5.0f, dmg0);
                    }
                } else {
                    if (ai_check_line_of_fire(F5_PTR_GET(sv->ai, void), &m1, 0, &dmg1) == 1) {
                        id0 = ai_fire_projectile(F5_PTR_GET(sv->ai, void), 0xB, &m1, NULL, 0, 5.0f, dmg1);
                    }
                }
            }
            if (cfg->weap.ext.sub.twin.homing != 0) {
                if (id0 != 0xFFFF) {
                    actor_send_msg(id0, 0xA, &msg);
                }
                if (id1 != 0xFFFF) {
                    actor_send_msg(id1, 0xA, &msg);
                }
            }
            if (id0 != 0xFFFF || id1 != 0xFFFF) {
                sndAddEmitter(NULL, sv, &sv->frame.vel, 19.0f, 0.5f, 0, 0x2F, 0x7F, 0x28);
            }
        }
    }
    return 0;
}

static __inline__ f32 signed_angle(Vec3f *u, Vec3f *v) {
    f32 d = three_component_dot_product(u, v);
    f32 l1 = vec3_length(u);
    f32 l2 = vec3_length(v);
    f32 ang = math_acos_via_asin_complement(d / (l1 * l2)) * 57.29578f;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    a = *u;
    a.y = 0.0f;
    b = *v;
    b.y = 0.0f;
    hal_VecCross(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        ang = -ang;
    }
    return ang;
}

void Turret_UpdateMove(TurretVars *turret, f32 dt) {
    Vec3f saved_fwd;
    Mat3x4 rot;
    u8 active;
    Vec3f dir;
    Vec3f cur;
    Vec3f lead;
    Mat3x4 dummy_m;
    Mat3x4 mat;
    Mat3x4 inv;

    saved_fwd = turret->frame.fwd;
    sincos_rotate_buffer_apply(&rot, turret->pitch);
    rot_matrix_angle_neg_call(&rot, turret->yaw + 180.0f);
    hal_MtxTransformPoint(&rot, &saved_fwd, &turret->frame.fwd);
    active = 0;
    if (ai_has_valid_target(F5_PTR_GET(turret->ai, void)) == 1 && ai_is_target_in_cone(F5_PTR_GET(turret->ai, void)) == 1) {
        active = 1;
    }
    turret->frame.fwd = saved_fwd;
    if (active == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;
        u8 play_snd;

        target = ai_get_target_pose(F5_PTR_GET(turret->ai, void), &dummy_m);
        if (turret->kind != 1) {
            ai_predict_target_pos(turret, target, 10.0f, &lead);
        } else {
            ai_predict_target_pos(turret, target, 5.0f, &lead);
        }
        pose_to_mtx34_scaled(&mat, turret, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, &lead, &cur);
        cur.y += g_TurretMuzzleY[turret->kind] * turret->scale;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, turret->pitch + 180.0f);
        rot_matrix_angle_neg_call(&mat, turret->yaw);
        hal_MtxTransformPoint(&mat, &g_gunturret_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f aimVec;
            Quat q;
            play_snd = 0;
            if (ang > 10.0f) {
                play_snd = 1;
            }
            max_ang = turret->turnRate * (dt * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&aimVec, &cur, &dir);
            hal_VecNormalize(&aimVec);
            quat_from_unit_axis_angle(&q, &aimVec, ang);
            quat_rotate_vector(&q, &cur, &dir);
            aimVec.x = dir.x;
            aimVec.y = 0.0f;
            aimVec.z = dir.z;
            yaw = signed_angle(&g_gunturret_forward, &aimVec);
            rot_matrix_angle_fill_b(&mat, -yaw + 180.0f);
            hal_MtxTransformPoint(&mat, &dir, &aimVec);
            aimVec.x = 0.0f;
            turret->yaw = yaw + 180.0f;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_gunturret_forward, &aimVec) / (vec3_length(&g_gunturret_forward) * vec3_length(&aimVec))) * 57.29578f;
            if (!(aimVec.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch + 180.0f;
            if (turret->pitch > 180.0f) {
                if (360.0f - turret->pitch > g_turret_pitch_limits[turret->kind].min_p) {
                    turret->pitch = 360.0f - g_turret_pitch_limits[turret->kind].min_p;
                }
            } else {
                if (-turret->pitch < g_turret_pitch_limits[turret->kind].max_p) {
                    turret->pitch = -g_turret_pitch_limits[turret->kind].max_p;
                }
            }
            if (play_snd != 0) {
                if (turret->turnSoundOn == 0) {
                    turret->turnSoundOn = 1;
                    turret->turnPitch = 0x2000;
                    sndAddEmitterEx(turret->turnSound, &turret->frame.pos, &turret->frame.vel, 8.0f, 0.1f, 7, 0x26, 1, 0x64, 0x28);
                }
            } else {
                goto stop_snd;
            }
        } else {
        stop_snd:
            if (turret->turnSoundOn == 1) {
                turret->turnSoundOn = 0;
                _sndRemoveEmitter(turret->turnSound);
            }
        }
    }
}

void static_prop_actor_handler(TurretVars *v) {
    TurretActor *a;

    hob_inst_destroy(F5_PTR_GET(v->inst, ModelInst));
    switch (v->kind) {
    case TURRET_MEGA:
        F5_PTR_SET(v->inst, ModelInst, hob_inst_create("megaturdst"));
        break;
    case TURRET_REBEL:
        F5_PTR_SET(v->inst, ModelInst, hob_inst_create("r_tur_dst"));
        break;
    case TURRET_TWIN:
        F5_PTR_SET(v->inst, ModelInst, hob_inst_create("b_ttu_dst"));
        break;
    default:
        F5_PTR_SET(v->inst, ModelInst, hob_inst_create("i_gtu_hi_dst"));
        break;
    }
    a = F5_PTR_GET(v->actor, TurretActor);
    hal_MtxSetScale(F5_PTR_GET(v->inst, ModelInst)->local, a->scale.x, a->scale.y, a->scale.z);
    sincos_rotate_buffer_scaled(F5_PTR_GET(v->inst, ModelInst)->local, a->euler.x);
    rot_matrix_angle_neg_call(F5_PTR_GET(v->inst, ModelInst)->local, a->euler.y);
    rot_matrix_angle_fill(F5_PTR_GET(v->inst, ModelInst)->local, a->euler.z);
    vec3_add_inplace(F5_PTR_GET(v->inst, ModelInst)->local, v->frame.pos.x, v->frame.pos.y, v->frame.pos.z);
}

static __inline__ void node_mtx_begin(f32 *m, NodeInfo *info) {
    hal_MtxIdentity(m);
    if (info->flags & 1) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        quat_to_matrix_convert_b(m, info->rot);
    }
}

static __inline__ void node_mtx_end(f32 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 Turret_Handler(GameObj *obj, s16 msg, void *data) {
    TurretVars *turret = F5_PTR_GET(obj->data, TurretVars);

    switch ((u16)msg) {
    case MSG_CREATE: {
        TurretActor *a = (TurretActor *)data;
        s16 type;
        s32 health;
        const char *modelName;

        switch (a->baseType) {
        case ACTORTYPE_GUN_TURRET:
        default:
            type = 0;
            break;
        case ACTORTYPE_MISSILE_TURRET:
            type = 1;
            break;
        case ACTORTYPE_MEGA_TURRET:
            type = 2;
            break;
        case ACTORTYPE_REBEL_TURRET:
            type = 3;
            break;
        case ACTORTYPE_TWIN_TURRET:
            type = 4;
            break;
        }
        F5_PTR_SET(turret->actor, TurretActor, a);
        health = g_Difficulty[a->health];
        switch (type) {
        default:
            modelName = health > 0 ? "i_gtu_hi" : "i_gtu_hi_dst";
            break;
        case TURRET_ARTILLERY:
            modelName = health > 0 ? "i_mtu_hi" : "i_gtu_hi_dst";
            break;
        case TURRET_MEGA:
            modelName = health > 0 ? "megaturret" : "megaturdst";
            break;
        case TURRET_REBEL:
            modelName = health > 0 ? "r_tur_hi" : "r_tur_dst";
            break;
        case TURRET_TWIN:
            modelName = health > 0 ? "b_ttu_hi" : "b_ttu_dst";
            break;
        }
        F5_PTR_SET(turret->inst, ModelInst, hob_inst_create(modelName));
        turret->frame.pos.x = a->pos.x;
        turret->frame.pos.y = a->pos.y;
        turret->frame.pos.z = a->pos.z;
        pose_set_euler(turret, a->euler.x, a->euler.y, a->euler.z);
        turret->frame.vel.x = turret->frame.vel.y = turret->frame.vel.z = 0.0f;
        turret->scale = (1.0f / F5_PTR_GET(F5_PTR_GET(turret->inst, ModelInst)->def, ModelDef)->boundingRadius) * a->scale.x;
        hal_MtxSetScale(F5_PTR_GET(turret->inst, ModelInst)->local, a->scale.x, a->scale.y, a->scale.z);
        sincos_rotate_buffer_scaled(F5_PTR_GET(turret->inst, ModelInst)->local, a->euler.x);
        rot_matrix_angle_neg_call(F5_PTR_GET(turret->inst, ModelInst)->local, a->euler.y);
        rot_matrix_angle_fill(F5_PTR_GET(turret->inst, ModelInst)->local, a->euler.z);
        vec3_add_inplace(F5_PTR_GET(turret->inst, ModelInst)->local, turret->frame.pos.x, turret->frame.pos.y, turret->frame.pos.z);
        F5_PTR_SET(obj->frame, void, turret);
        F5_PTR_SET(obj->inst, void, F5_PTR_GET(turret->inst, ModelInst));
        if (health > 0) {
            const char *bodyName;
            const char *gunsName;
            const char *barrelName;

            turret->objNode = actor_list_add(g_ObjListIds[14], obj);
            turret->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 23 : 22], obj);
            if (type == 0 || type > 2) {
                bodyName = "top_tran";
                gunsName = "barrel_t";
                barrelName = "rohr_tra";
            } else {
                bodyName = "top_tran";
                gunsName = "barrel_t";
                barrelName = "barrels";
            }
            F5_PTR_SET(turret->tnode_Body, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(turret->inst, ModelInst), bodyName, &turret->turretInfo));
            F5_PTR_SET(turret->tnode_Guns, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(turret->inst, ModelInst), gunsName, &turret->gunsInfo));
            F5_PTR_SET(turret->tnode_Barrels, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(turret->inst, ModelInst), barrelName, &turret->barrelsInfo));
            turret->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 6 : 8], obj);
            if (a->inRadarList != 0) {
                turret->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 13 : 12], obj);
            } else {
                turret->radarNode = 0xFFFF;
            }
        } else {
            actor_list_add(g_ObjListIds[10], obj);
        }
        turret->radius = F5_PTR_GET(F5_PTR_GET(turret->inst, ModelInst)->def, ModelDef)->boundRadius * turret->scale;
        turret->kind = type;
        actor_ai_create(&turret->ai, 0, obj, (void *)Turret_OnAiReset, NULL);
        turret->yaw = 0.0f;
        turret->pitch = 0.0f;
        turret->farTicks = 0;
        turret->turnSoundOn = 0;
        break;
    }
    case MSG_DESTROY:
        if (turret->turnSoundOn == 1) {
            turret->turnSoundOn = 0;
            _sndRemoveEmitter(turret->turnSound);
        }
        Ai_OnDestroyed(F5_PTR_GET(turret->ai, void), 0, F5_PTR_GET(turret->actor, TurretActor), 0, &F5_PTR_GET(turret->actor, TurretActor)->destroyed_70);
        actor_ai_destroy(&turret->ai);
        hob_inst_destroy(F5_PTR_GET(turret->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        turret->blastTimer -= dt;
        switch (turret->state) {
        case TURRET_NEW:
            ai_acquire_target(F5_PTR_GET(turret->ai, void), F5_PTR_GET(turret->actor, TurretActor)->targetMode1, 6, 10.0f);
            turret->state = 1;
            break;
        case TURRET_ACTIVE: {
            s32 scriptIndex = 0;
            switch (turret->kind) {
            case TURRET_GUN:
                scriptIndex = 0;
                break;
            case TURRET_ARTILLERY:
                scriptIndex = 1;
                break;
            case TURRET_MEGA:
                scriptIndex = 2;
                break;
            case TURRET_REBEL:
                scriptIndex = 4;
                break;
            case TURRET_TWIN:
                scriptIndex = 5;
                break;
            }
            if (g_ScriptBytes[scriptIndex] == 1) {
                Vec3f saved;
                Mat3x4 m;
                u8 inRange;

                ai_acquire_target(F5_PTR_GET(turret->ai, void), F5_PTR_GET(turret->actor, TurretActor)->targetMode1, 6, dt);
                turret->state = 1;
                Turret_UpdateMove(turret, dt);
                saved = turret->frame.fwd;
                sincos_rotate_buffer_apply(&m, turret->pitch);
                rot_matrix_angle_neg_call(&m, turret->yaw + 180.0f);
                hal_MtxTransformPoint(&m, &saved, &turret->frame.fwd);
                inRange = ai_is_target_in_alt_cone(F5_PTR_GET(turret->ai, void));
                turret->frame.fwd = saved;
                if (inRange != 0) {
                    ai_update_weapon(F5_PTR_GET(turret->ai, void), dt, 0, 0.0f);
                }
            }
            break;
        }
        case TURRET_EXPLODING:
            turret->blastTimer -= dt;
            if ((f64)turret->blastTimer <= 0.0) {
                Vec3f pos;
                turret->blastTimer = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 800.0f)) + (f64)0.1f);
                pos.x = turret->frame.pos.x + (((f32)(Rand_Next() & 0x7F) - 64.0f) / 400.0f) * 4.0f;
                pos.y = (f32)((f64)turret->frame.pos.y - fabs((f64)((((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) * 4.0f)));
                pos.z = turret->frame.pos.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) / 400.0f) * 4.0f;
                explosion_spawn(&pos);
                sndAddEmitter(0, &turret->frame.pos, &turret->frame.vel, 24.0f, 0.5f, 0, 0x29, 0x7F, 0x50);
                turret->blastsLeft--;
                if (turret->blastsLeft <= 0) {
                    s32 count;
                    s32 i;
                    ion_spark_spawn(&turret->frame.pos, turret->radius * 3.0f);
                    Shockwave_Spawn(&turret->frame.pos);
                    sndAddEmitter(0, &turret->frame.pos, &turret->frame.vel, 25.0f, 0.8f, 0, 0x25, 0x7F, 0x5A);
                    turret->state = 3;
                    static_prop_actor_handler(turret);
                    F5_PTR_SET(obj->inst, void, NULL);
                    actor_list_remove(turret->objNode, obj);
                    if (turret->kind != 2) {
                        count = (s16)(Rand_Next() % 4) + 3;
                    } else {
                        count = (s16)(Rand_Next() % 3) + 5;
                    }
                    for (i = 0; i < count; i++) {
                        Vec3f p, v;
                        random_cone_dir(&p, &v, turret->radius * 0.5f, 0x3C, 0, 0);
                        p.x += turret->frame.pos.x;
                        p.y += turret->frame.pos.y;
                        p.z += turret->frame.pos.z;
                        vec3_scale_random_range(&v, 3.0f, 4.0f);
                        if (turret->kind != 2) {
                            f32 spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                            f32 life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 42.66666793823242f)) + 2.0);
                            f32 scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.3333282470703f)) + (f64)0.3f);
                            Sfx_SpawnDebris(&p, &v, spin, life, scale);
                        } else {
                            f32 spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 8.0f)) + 18.0);
                            f32 life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f)) + 3.0);
                            f32 scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + 0.5);
                            Sfx_SpawnDebris(&p, &v, spin, life, scale);
                        }
                    }
                }
            }
            break;
        }
        if (turret->kind != 1) {
            f32 step = dt * 4.0f;
            if (turret->flash.f < 1.0f) {
                turret->flash.f += step;
                if (turret->flash.f > 1.0f) {
                    turret->flash.f = 1.0f;
                    turret->recoil = 0.0f;
                } else if (turret->flash.f < 0.2f) {
                    turret->recoil = turret->flash.f * 5.0f;
                } else {
                    turret->recoil = 1.0f - (turret->flash.f - 0.2f) * 1.25f;
                }
            }
        }
        if (level_obj_in_despawn_range(&turret->frame.pos) != 0) {
            turret->farTicks = 0;
        } else {
            turret->farTicks++;
            if (turret->farTicks > 20) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(turret->ai, void));
        break;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (turret->state != 3) {
            f32 *m;
            NodeInfo *info;

            m = F5_PTR_GET(turret->tnode_Body, ModelNode)->local;
            info = F5_PTR_GET(turret->turretInfo, NodeInfo);
            node_mtx_begin(m, info);
            rot_matrix_angle_neg_call(m, turret->yaw);
            node_mtx_end(m, info);

            m = F5_PTR_GET(turret->tnode_Guns, ModelNode)->local;
            info = F5_PTR_GET(turret->gunsInfo, NodeInfo);
            node_mtx_begin(m, info);
            sincos_rotate_buffer_scaled(m, turret->pitch);
            node_mtx_end(m, info);

            m = F5_PTR_GET(turret->tnode_Barrels, ModelNode)->local;
            info = F5_PTR_GET(turret->barrelsInfo, NodeInfo);
            node_mtx_begin(m, info);
            vec3_add_inplace(m, 0.0f, 0.0f, turret->recoil * 4.0f);
            node_mtx_end(m, info);
        }
        if (turret->turnSoundOn != 0) {
            sndUpdateEmitter(turret->turnSound, &turret->frame.pos, &turret->frame.vel, 100);
            sndFXPitchbend(sndEmitterVoiceID(turret->turnSound), turret->turnPitch);
        }
        Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(turret->inst, ModelInst), turret, turret->radius);
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        if (ai_get_hp(F5_PTR_GET(turret->ai, void)) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(0, &turret->frame.pos, &turret->frame.vel, 24.0f, 0.5f, 0, 0x29, 0x7F, 0x50);
            if (ai_sub_hp(F5_PTR_GET(turret->ai, void), hit->damage) <= 0) {
                if (turret->turnSoundOn == 1) {
                    turret->turnSoundOn = 0;
                    _sndRemoveEmitter(turret->turnSound);
                }
                turret->state = 2;
                turret->blastTimer = 0.0f;
                turret->blastsLeft = (s16)(Rand_Next() % 3) + 3;
                if (g_CurrentLevelId != 0x11) {
                    dust_cloud_emitter_spawn(&turret->frame.pos, 0xFFFF, 1.6f, 0.7f, 1.2f, 1.5f);
                }
                actor_list_remove(turret->targetNode, obj);
                actor_list_remove(turret->sideNode, obj);
                if (turret->radarNode != 0xFFFF) {
                    actor_list_remove(turret->radarNode, obj);
                }
                actor_list_add(g_ObjListIds[10], obj);
                Actor_ApplyFlags(F5_PTR_GET(turret->actor, TurretActor)->destroyed_78, F5_PTR_GET(turret->actor, TurretActor)->destroyed_7C,
                              F5_PTR_GET(turret->actor, TurretActor)->destroyed_70, F5_PTR_GET(turret->actor, TurretActor)->destroyed_74,
                              F5_PTR_GET(turret->actor, TurretActor)->destroyed_80, F5_PTR_GET(turret->actor, TurretActor)->destroyed_84);
                Ai_CountMode1(obj);
                ai_clear_target(F5_PTR_GET(turret->ai, void));
                actor_entry_mark_dead(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        ActorNote *note = (ActorNote *)data;
        if (note->kind == 8 && ai_get_hp(F5_PTR_GET(turret->ai, void)) > 0) {
            actor_list_remove(turret->targetNode, obj);
            turret->targetNode = actor_list_add(g_ObjListIds[note->side == 1 ? 23 : 22], obj);
            actor_list_remove(turret->sideNode, obj);
            turret->sideNode = actor_list_add(g_ObjListIds[note->side == 1 ? 7 : 9], obj);
            if (turret->radarNode != 0xFFFF) {
                actor_list_remove(turret->radarNode, obj);
                if (F5_PTR_GET(turret->actor, TurretActor)->inRadarList != 0) {
                    turret->radarNode = actor_list_add(g_ObjListIds[note->side == 1 ? 13 : 12], obj);
                }
            }
            Ai_SetMode(F5_PTR_GET(turret->ai, void), note->side);
        }
        Ai_ForwardHit(obj, data);
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, data);
        break;
    case MSG_QUERY:
        ((ActorQuery *)data)->type = F5_PTR_GET(turret->actor, TurretActor)->baseType;
        return 1;
    }
    return 1;
}

s32 Turret_AimGun_B(GameObj *wrap) {
    Mat3x4 mat;
    f32 spd;
    TurretVars *obj = F5_PTR_GET(wrap->data, TurretVars);

    hob_inst_get_hardpoint(F5_PTR_GET(obj->inst, ModelInst), s_ro_a, 0, &mat, 0, 0);
    ai_apply_aim_spread(F5_PTR_GET(obj->ai, void), &mat, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, 0, &spd) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 0, &mat, &g_gunturret_shot_spread, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, &obj->frame.vel, 15.0f, 0.5f, 0, 0x15, 0x7F, 0x28);
    }
    return 0;
}
