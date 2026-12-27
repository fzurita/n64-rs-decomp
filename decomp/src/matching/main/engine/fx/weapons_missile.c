/* Merged Pure-C TU: main/engine/fx/weapons_missile (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    s32 inst;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0x1F];
    u8 avoidGround;
    u8 pad54[4];
    f32 speed;
    f32 accel;
    f32 steerTimer;
    f32 steerInterval;
    f32 turnRate;
    f32 maxSpeed;
    u8 pad70[4];
    f32 soundTimer;
    u8 pad78[2];
    u8 hasSound;
    u8 soundLooping;
    s32 soundHandle;
} MissileSteerVars;
typedef struct {
    s32 inst;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0x24];
    f32 speed;
    f32 fallVel;
} FallObj;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;
typedef struct {
    u32 pad0;
    ObjBody body;
    u8 pad34[0x10];
    u16 ownerId;
    u8 pad46[0x12];
    f32 damage;
    u8 pad5C[0x67];
    u8 passTarget;
} MissileSplitVars;
typedef struct {
    s8 tag[5];
} Tag5;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 w;
    f32 h;
    s32 minRange;
    F5_PTR_CELL(void) self;
    u16 selfId;
    u8 skipFlagged;
    u8 pad2B;
    u16 out[32];
} PickQuery;
typedef struct {
    u16 msg;
    u16 target;
    f32 steerInterval;
    f32 maxActiveTime;
    f32 maxSpeed;
    f32 turnRate;
    u8 mode;
    u8 pad15[11];
} MissileSplitMsg;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjFrameBody;
typedef struct {
    u8 pad00[0x48];
    f32 radiusSq;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad08[0x20];
    f32 mtx[12]; /* +0x28 */
} ModelInst;
typedef struct {
    u32 pad00;
    F5_PTR_CELL(void) data;      /* +0x04 */
    F5_PTR_CELL(ObjFrame) frame; /* +0x08 */
    F5_PTR_CELL(ModelInst) inst; /* +0x0C */
    u8 pad10[0x06];
    u16 id;          /* +0x16 */
    u8 flags;        /* +0x18 */
    s8 priority;     /* +0x19 */
} GameObj;
typedef struct {
    Vec3 size;       /* +0x00 */
    F5_PTR_CELL(ObjFrame) frame; /* +0x0C */
    f32 speed;       /* +0x10 */
    s32 type;        /* +0x14 */
    u16 ownerId;     /* +0x18 */
    u16 pad1A;
    u16 damage;      /* +0x1C */
} ProjectileParams;
typedef struct {
    Vec3 pos;        /* +0x00 */
    f32 radius;      /* +0x0C */
    s16 flags;       /* +0x10 */
    u16 pad12;
    F5_PTR_CELL(void) palette;   /* +0x14 */
    u8 colour;       /* +0x18 */
    u8 colour2;      /* +0x19 */
    u16 pad1A;
    f32 rate;        /* +0x1C */
} DLightParams;
typedef struct {
    u8 raw[0x28];
} WorldHit;
typedef struct {
    u16 sourceId;    /* +0x00 */
    u16 shooterId;   /* +0x02 */
    u16 type;        /* +0x04 */
    u16 damage;      /* +0x06 */
    F5_PTR_CELL(void) pos;       /* +0x08 */
    u32 pad0C;
} ObjHitMsg;
typedef struct {
    s16 kind;          /* +0x00 */
    u16 targetId;      /* +0x02 */
    f32 steerInterval; /* +0x04 */
    f32 maxActiveTime; /* +0x08 */
    f32 maxSpeed;      /* +0x0C */
    f32 turnRate;      /* +0x10 */
    u8 mode;           /* +0x14 */
    u8 pad15[3];
    f32 value;         /* +0x18 */
} MissileModifyMsg;
typedef struct {
    u8 raw[0x44];
} SndEmitter;
typedef struct {
    F5_PTR_CELL(ModelInst) inst;   /* +0x00 */
    ObjFrameBody body;    /* +0x04..0x33 */
    Vec3 scale;        /* +0x34..0x3F */
    f32 age;           /* +0x40 */
    u16 ownerId;       /* +0x44 */
    u16 lightId;       /* +0x46 */
    u16 damage;        /* +0x48 */
    s16 type;          /* +0x4A */
    u16 targetList;    /* +0x4C */
    u16 targetNode;    /* +0x4E */
    u8 homing;         /* +0x50 */
    u8 hasTarget;      /* +0x51 */
    u8 burnedOut;      /* +0x52 */
    u8 avoidGround;    /* +0x53 */
    f32 burnTime;      /* +0x54 */
    f32 speed;         /* +0x58 */
    f32 accel;         /* +0x5C */
    f32 steerTimer;    /* +0x60 */
    f32 steerInterval; /* +0x64 */
    f32 turnRate;      /* +0x68 */
    f32 maxSpeed;      /* +0x6C */
    f32 homeDelay;     /* +0x70 */
    f32 soundTimer;    /* +0x74 */
    u16 trailId;       /* +0x78 */
    u8 targetIsPlayer; /* +0x7A */
    u8 soundOn;        /* +0x7B */
    SndEmitter emitter;/* +0x7C..0xBF */
    u8 soundSlot;      /* +0xC0 */
    u8 splits;         /* +0xC1 */
    u8 isClusterPart;  /* +0xC2 */
    u8 passTarget;     /* +0xC3 */
} MissileVars;

extern s32 g_HeightCache;
extern s32 k_cluster_submissile_scale;
extern u8 k_weapon_light_colors[];
extern F5_PTR_CELL(void) k_weapon_model_names[];
extern s32 k_missile_lod_dists;
extern u8 g_InFrontend;
extern s32 g_MissionStats[];
extern F5_PTR_CELL(u8) particle_colors;
extern u16 g_ObjListShotsA;
extern u16 g_ObjListShotsB;
extern u16 g_ObjListSolid;
extern F5_PTR_CELL(void) g_weapon_lights_pal;
extern SndEmitter g_missile_snd_emitters[];
extern u8 g_missile_snd_free_count;
extern u8 g_missile_snd_free_slots[4];
extern Vec3 g_listener_pos;

extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern double fabs(double);
extern void c_memcpy(void *, void *, s32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern s32 actor_send_msg(u16, u32, void *);
extern u16 weapon_fire_projectile(s32, u16, ObjBody *, void *, s32, f32, f32);
extern s32 spatial_cone_query_entities(PickQuery *);
extern u16 actor_list_alloc_node(GameObj *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern u16 actor_list_iter_begin(u16, void *);
extern u16 actor_create(void *, void *, s32, s32);
extern GameObj *Obj_Get(u16);
extern s32 DLight_Handler(void *, u32, void *);
extern ModelInst *hob_inst_create(void *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_to_mtx34_vec_scale(f32 *, ObjFrame *, Vec3 *);
extern u16 Weapon_FindTargetNear(ObjFrameBody *, u16, f32, u16, u16, WorldHit *);
extern void Shockwave_Spawn(Vec3 *);
extern void explosion_spawn(Vec3 *);
extern void ion_spark_spawn(void *, f32);
extern void coll_model_world_center_get(ModelInst *, Vec3 *);
extern s32 Player_GetCraftType(s32);
extern u16 Player_GetObjId(s32);
extern u16 ribbon_trail_spawn(u16, f32, s32, Vec3 *, u8 *, s32, s32);
extern void ribbon_trail_stop(u16);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void basis_orthonormalize(Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(void *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 _sndRemoveEmitter(void *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(void *, void *, void *, f32, f32, s32, s32, s32, s32, s32);

void missile_update_guidance(MissileSteerVars *missile, Vec3f *targetPos, f32 dt) {
    Vec3f toTarget;
    Vec3f dir;
    Vec3f axis;
    Quat q;
    Vec3f probe;
    Quat q2;
    Vec3f flatFwd;
    Vec3f downAxis;
    Vec3f pitchAxis;

    missile->steerTimer -= dt;
    if (missile->steerTimer <= 0.0f) {
        missile->steerTimer = missile->steerInterval;
        toTarget.x = targetPos->x - missile->pos.x;
        toTarget.y = targetPos->y - missile->pos.y;
        toTarget.z = targetPos->z - missile->pos.z;

        if (missile->hasSound != 0) {
            f32 dist;
            f32 t = vec3_length(&toTarget);
            dist = t;
            missile->soundTimer -= dt;
            if (t > 6.0f) {
                if (missile->soundTimer <= 0.0f) {
                    if (missile->soundLooping == 1) {
                        missile->soundLooping = 0;
                        _sndRemoveEmitter(&missile->soundHandle);
                    }
                    missile->soundTimer = dist / 25.0f;
                    sndAddEmitter(0, &missile->pos, &missile->vel, 24.0f, 0.1f, 0, 0x3F, 0x7F, 0x28);
                }
            } else {
                missile->soundTimer = 0.0f;
                if (missile->soundLooping == 0) {
                    missile->soundLooping = 1;
                    sndAddEmitterEx(&missile->soundHandle, &missile->pos, &missile->vel, 24.0f, 0.1f, 7, 0x40, 1, 0x7F, 0x28);
                }
            }
        }

        if (vec3_length(&toTarget) < 4.0f) {
            missile->avoidGround = 0;
        }

        hal_VecNormalizeTo(&dir, &toTarget);
        hal_VecCross(&axis, &missile->fwd, &dir);
        if (vec3_length(&axis) > 0.00001f) {
            f32 maxTurn = missile->turnRate * 30.0f * dt;
            f32 ang = math_acos_via_asin_complement(three_component_dot_product(&dir, &missile->fwd)) * 57.29578f;
            if (ang > maxTurn) {
                ang = maxTurn;
            } else if (ang < -maxTurn) {
                ang = -maxTurn;
            }
            drive_trig_pair_step(&q, &axis, ang);
            quat_rotate_vector(&q, &missile->fwd, &dir);
            missile->fwd = dir;
            quat_rotate_vector(&q, &missile->up, &dir);
            missile->up = dir;
            basis_orthonormalize(&missile->pos);
        }

        if (missile->avoidGround == 1) {
            probe.x = missile->pos.x + ((missile->vel.x != 0.0f) ? (1.0f / missile->vel.x) * 4.0f : 0.0f) * (dt * 30.0f);
            probe.y = missile->pos.y + ((missile->vel.y != 0.0f) ? (1.0f / missile->vel.y) * 4.0f : 0.0f) * (dt * 30.0f);
            probe.z = missile->pos.z + ((missile->vel.z != 0.0f) ? (1.0f / missile->vel.z) * 4.0f : 0.0f) * (dt * 30.0f);
            if (World_GetHeight(probe.x, probe.z, &g_HeightCache, NULL) - missile->pos.y < 0.1f) {
                f32 pull = (missile->turnRate + 2.0f) * missile->speed * (dt * 30.0f);
                flatFwd.x = missile->fwd.x;
                flatFwd.y = 0.0f;
                flatFwd.z = missile->fwd.z;
                downAxis.x = 0.0f;
                downAxis.y = 1.0f;
                downAxis.z = 0.0f;
                hal_VecNormalize(&flatFwd);
                hal_VecCross(&pitchAxis, &downAxis, &flatFwd);
                if (vec3_length(&pitchAxis) > 0.000001f) {
                    f32 ang;
                    if (pull < 0.0f) {
                        Quat *pq = &q2;
                        ang = pull;
                        if (ang < -15.0f) {
                            ang = -15.0f;
                        }
                        drive_trig_pair_step(pq, &pitchAxis, ang);
                        quat_rotate_vector(pq, &missile->fwd, &dir);
                        missile->fwd = dir;
                        quat_rotate_vector(pq, &missile->up, &dir);
                        missile->up = dir;
                        basis_orthonormalize(&missile->pos);
                    } else if (pull > 0.0f) {
                        Quat *pq = &q2;
                        ang = pull;
                        if (ang > 15.0f) {
                            ang = 15.0f;
                        }
                        drive_trig_pair_step(pq, &pitchAxis, ang);
                        quat_rotate_vector(pq, &missile->fwd, &dir);
                        missile->fwd = dir;
                        quat_rotate_vector(pq, &missile->up, &dir);
                        missile->up = dir;
                        basis_orthonormalize(&missile->pos);
                    }
                }
            }
        }
    }

    missile->accel += 0.4f;
    missile->speed += missile->accel;
    if (missile->speed > missile->maxSpeed) {
        missile->speed = missile->maxSpeed;
    }
    missile->vel.x = missile->fwd.x * missile->speed;
    missile->vel.y = missile->fwd.y * missile->speed;
    missile->vel.z = missile->fwd.z * missile->speed;
    missile->pos.x += missile->vel.x * dt;
    missile->pos.y += missile->vel.y * dt;
    missile->pos.z += missile->vel.z * dt;
}

void Missile_Turn(FallObj *missile, f32 dt) {
    Vec3f down = { 0.0f, 1.0f, 0.0f };
    Quat q;
    Vec3f axis;
    f32 ang;

    ang = math_acos_via_asin_complement(three_component_dot_product(&down, &missile->fwd)) * 57.29578f;
    if (fabs((f64)ang) > 1.0) {
        hal_VecCross(&axis, &missile->fwd, &down);
        if (vec3_length(&axis) > 0.00001f) {
            if (ang < 0.0f) {
                quat_from_unit_axis_angle(&q, &axis, (ang < -15.0f) ? -15.0f : ang);
            } else if (ang > 0.0f) {
                quat_from_unit_axis_angle(&q, &axis, (ang > 15.0f) ? 15.0f : ang);
            }
            quat_rotate_vector(&q, &missile->fwd, &axis);
            missile->fwd = axis;
            quat_rotate_vector(&q, &missile->up, &axis);
            missile->up = axis;
            basis_orthonormalize(&missile->pos);
        }
    }
    {
        f32 vx = missile->fwd.x * missile->speed;
        f32 vy = missile->fwd.y * missile->speed;
        f32 vz;
        missile->fallVel += 0.4f;
        vz = missile->fwd.z * missile->speed;
        missile->vel.x = vx;
        missile->vel.y = vy + missile->fallVel;
        missile->vel.z = vz;
        missile->pos.x += missile->vel.x * dt;
        missile->pos.y += missile->vel.y * dt;
        missile->pos.z += missile->vel.z * dt;
    }
}

static inline s32 Missile_PickTarget(ObjBody *body, s32 count, f32 w, f32 h, u16 *targets) {
    Tag5 tag = { { 31, 5, 6, 7, -1 } };
    PickQuery q;
    s32 n;

    q.pos.x = body->pos.x;
    q.pos.y = body->pos.y;
    q.pos.z = body->pos.z;
    q.fwd = body->fwd;
    q.w = w;
    q.h = h;
    q.minRange = 0;
    q.selfId = 0xFFFF;
    F5_PTR_SET(q.self, void, &tag);
    q.skipFlagged = 1;
    n = spatial_cone_query_entities(&q);
    if (n > 0) {
        s32 i = 0;
        while (n < count) {
            q.out[n++] = q.out[i++];
        }
    }
    c_memcpy(targets, q.out, count * 2);
    return n;
}

s32 missile_split_cluster_warheads(MissileSplitVars *missile, f32 dt) {

    u16 targets[7];

    if (missile->passTarget == 0 || Missile_PickTarget(&missile->body, 7, 35.0f, 35.0f, targets) == 0) {
        missile->passTarget = 0;
    }

    {
        MissileSplitMsg msg;
        Quat tilt;
        Quat spin;
        Quat rot;
        Vec3f axis;
        ObjBody launch;
        s32 i;

        msg.steerInterval = 0.0f;
        msg.mode = 1;
        msg.maxActiveTime = 15.0f;
        msg.maxSpeed = 10.0f;
        msg.turnRate = 7.5f;
        launch.pos = missile->body.pos;

        for (i = 0; i < 7; i++) {
            u16 id;

            if (i == 0) {
                launch.fwd = missile->body.fwd;
                launch.up = missile->body.up;
                launch.vel = launch.fwd;
                hal_VecCross(&axis, &missile->body.up, &missile->body.fwd);
                quat_from_unit_axis_angle(&tilt, &axis, 6.25f);
            } else {
                quat_from_unit_axis_angle(&spin, &missile->body.fwd, (f32)i * 60.0f);
                hal_QuatMul(&spin, &tilt, &rot);
                quat_rotate_vector(&rot, &missile->body.fwd, &launch.fwd);
                quat_rotate_vector(&rot, &missile->body.up, &launch.up);
                launch.vel = launch.fwd;
            }
            id = weapon_fire_projectile(10, missile->ownerId, &launch, &k_cluster_submissile_scale, 0, missile->damage, 1.0f);
            if (missile->passTarget != 0) {
                msg.msg = 0;
                msg.target = targets[i];
                actor_send_msg(id, 10, &msg);
            }
            msg.msg = 5;
            actor_send_msg(id, 10, &msg);
        }
    }
    return 1;
}

s32 missile_actor_handler(GameObj *obj, u16 msg, void *data) {
    MissileVars *v = (MissileVars *)F5_PTR_GET(obj->data, void);
    DLightParams lp;
    Vec3 offset;
    WorldHit hit;
    ObjHitMsg m;
    ObjFrameBody aim;

    switch (msg) {
    case MSG_CREATE: {
        ObjFrame *src;
        f32 ahead;
        u8 *colours;

        F5_PTR_SET(v->inst, ModelInst, hob_inst_create(F5_PTR_GET(k_weapon_model_names[((ProjectileParams *)data)->type], void)));
        F5_PTR_SET(F5_PTR_GET(v->inst, ModelInst)->lodDist, void, &k_missile_lod_dists);
        F5_PTR_SET(obj->frame, ObjFrame, &v->body.frame);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(v->inst, ModelInst));
        src = F5_PTR_GET(((ProjectileParams *)data)->frame, ObjFrame);
        v->scale = ((ProjectileParams *)data)->size;
        v->body.frame.fwd = src->fwd;
        v->body.frame.up = src->up;
        v->body.vel.x = src->fwd.x * ((ProjectileParams *)data)->speed;
        v->body.vel.y = src->fwd.y * ((ProjectileParams *)data)->speed;
        v->body.vel.z = src->fwd.z * ((ProjectileParams *)data)->speed;
        ahead = sqrtf(F5_PTR_GET(F5_PTR_GET(v->inst, ModelInst)->def, ModelDef)->radiusSq) * v->scale.z;
        v->body.frame.pos.x = src->pos.x + src->fwd.x * ahead + v->body.vel.x / 30.0f;
        v->body.frame.pos.y = src->pos.y + src->fwd.y * ahead + v->body.vel.y / 30.0f;
        v->body.frame.pos.z = src->pos.z + src->fwd.z * ahead + v->body.vel.z / 30.0f;
        v->speed = vec3_length(&v->body.vel);
        v->accel = 0.0f;
        v->damage = ((ProjectileParams *)data)->damage;
        v->ownerId = ((ProjectileParams *)data)->ownerId;
        v->age = 0.0f;
        v->homeDelay = 0.2f;
        v->type = (s16)((ProjectileParams *)data)->type;
        v->hasTarget = 0;
        v->homing = 0;
        v->targetList = 0xFFFF;
        v->burnedOut = 0;
        v->steerTimer = 0.0f;
        v->steerInterval = 0.0f;
        v->avoidGround = 1;
        if (v->type == 14) {
            v->burnTime = 0.2f;
            v->splits = 1;
        } else {
            v->splits = 0;
            v->burnTime = 3.0f;
        }
        if (g_InFrontend != 0) {
            v->burnTime = 0.8f;
        }
        v->isClusterPart = 0;
        v->passTarget = 0;
        v->targetIsPlayer = 0;
        v->soundSlot = 0xFF;
        v->soundOn = 0;
        v->soundTimer = 0.0f;
        v->turnRate = 5.0f;
        v->maxSpeed = 5.0f;

        lp.pos.x = v->body.frame.pos.x;
        lp.pos.y = v->body.frame.pos.y;
        lp.pos.z = v->body.frame.pos.z;
        lp.radius = 1.3f;
        F5_PTR_SET(lp.palette, void, F5_PTR_GET(g_weapon_lights_pal, void));
        lp.colour = k_weapon_light_colors[v->type];
        lp.colour2 = k_weapon_light_colors[v->type] + 0x10;
        lp.rate = 60.0f;
        lp.flags = 0x100;
        v->lightId = actor_create((void *)DLight_Handler, &lp, 2, (u8)(obj->priority + 10));
        switch (v->type) {
        case SHOT_MISSILE:
        case SHOT_CLUSTER:
            colours = F5_PTR_GET(particle_colors, u8) + 0x140;
            actor_list_add(g_ObjListShotsA, obj);
            break;
        case SHOT_TORPEDO:
            colours = F5_PTR_GET(particle_colors, u8) + 0x180;
            actor_list_add(g_ObjListShotsA, obj);
            if (((ProjectileParams *)data)->ownerId == Player_GetObjId(0) && Player_GetCraftType(0) == 8) {
                colours = F5_PTR_GET(particle_colors, u8) + 0x1A0;
                if (v->lightId != 0xFFFF) {
                    lp.colour = 0x30;
                    lp.colour2 = 0x40;
                    lp.rate = 60.0f;
                    lp.flags = 0x102;
                    F5_PTR_SET(lp.palette, void, F5_PTR_GET(g_weapon_lights_pal, void));
                    actor_send_msg(v->lightId, 0x1000, &lp);
                }
            }
            break;
        default:
            colours = F5_PTR_GET(particle_colors, u8) + 0x160;
            actor_list_add(g_ObjListShotsB, obj);
            break;
        }
        actor_list_add(g_ObjListSolid, obj);
        {
            f32 z = 0.0f;
            offset.y = z;
            offset.x = z;
            offset.z = -0.1f;
        }
        v->trailId = ribbon_trail_spawn(obj->id, 0.03f, 0xC, &offset, colours, 0, 1);
        return 1;
    }
    case MSG_DESTROY:
        if (v->lightId != 0xFFFF) {
            actor_destroy(v->lightId);
        }
        if (v->soundOn == 1) {
            v->soundOn = 0;
            _sndRemoveEmitter(&v->emitter);
        }
        if (v->soundSlot != 0xFF) {
            _sndRemoveEmitter(&g_missile_snd_emitters[v->soundSlot]);
            g_missile_snd_free_slots[g_missile_snd_free_count++] = v->soundSlot;
        }
        if (v->homing == 1 && v->targetList != 0xFFFF && actor_list_iter_begin(v->targetList, NULL) != 0xFFFF) {
            actor_list_remove(v->targetNode, Obj_Get(v->targetNode));
        }
        hob_inst_destroy(F5_PTR_GET(v->inst, ModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        f32 h;
        f32 d, distSq;

        v->age += dt;
        if (v->age >= v->homeDelay && v->hasTarget == 1) {
            v->homing = 1;
        }
        if (v->burnedOut == 0) {
            u16 ignore;
            u16 hitId;

            if (v->age >= v->burnTime) {
                v->burnedOut = 1;
                v->accel = 0.0f;
                if (v->soundOn == 1) {
                    v->soundOn = 0;
                    _sndRemoveEmitter(&v->emitter);
                }
                if (v->trailId != 0xFFFF) {
                    ribbon_trail_stop(v->trailId);
                }
                if (v->splits != 0) {
                    missile_split_cluster_warheads(v, dt);
                    goto delete_self;
                }
            }
            if (v->homing == 0 || v->targetList == 0xFFFF) {
straight:
                v->body.frame.pos.x += v->body.vel.x * dt;
                v->body.frame.pos.y += v->body.vel.y * dt;
                v->body.frame.pos.z += v->body.vel.z * dt;
            } else {
                u16 id = actor_list_iter_begin(v->targetList, NULL);
                if (id != 0xFFFF) {
                    GameObj *target = Obj_Get(id);
                    if (F5_PTR_GET(target->inst, ModelInst) != NULL) {
                        aim = *(ObjFrameBody *)F5_PTR_GET(target->frame, ObjFrame);
                        coll_model_world_center_get(F5_PTR_GET(target->inst, ModelInst), &aim.frame.pos);
                        missile_update_guidance(v, &aim, dt);
                    } else {
                        missile_update_guidance(v, (ObjFrameBody *)F5_PTR_GET(target->frame, ObjFrame), dt);
                    }
                } else {
                    v->homing = 0;
                    goto straight;
                }
            }
            hitId = Weapon_FindTargetNear(&v->body, obj->id, dt, (v->age < 1.0f) ? v->ownerId : 0xFFFF, g_ObjListSolid, &hit);
            if (hitId != 0xFFFF) {
                if (v->ownerId == Player_GetObjId(0)) {
                    g_MissionStats[2]++;
                }
                m.sourceId = obj->id;
                m.shooterId = v->ownerId;
                m.type = (u16)v->type;
                m.damage = v->damage;
                F5_PTR_SET(m.pos, void, &hit);
                actor_send_msg(hitId, 5, &m);
                if (m.sourceId == 0xFFFF) {
                    goto explode;
                }
            }
        } else {
            Missile_Turn(v, dt);
        }
        h = World_GetHeight(v->body.frame.pos.x, v->body.frame.pos.z, &g_HeightCache, 0);
        if (h <= v->body.frame.pos.y) {
            v->body.frame.pos.y = h;
explode:
            aim.frame.pos.x = 0.0f;
            aim.frame.pos.y = 0.0f;
            aim.frame.pos.z = 0.0f;
            explosion_spawn(&v->body.frame.pos);
            sndAddEmitter(NULL, &v->body.frame.pos, &aim.frame.pos, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            Shockwave_Spawn(&v->body.frame.pos);
            goto delete_self;
        }
        if (v->lightId != 0xFFFF) {
            lp.pos.x = v->body.frame.pos.x;
            lp.pos.y = v->body.frame.pos.y;
            lp.pos.z = v->body.frame.pos.z;
            lp.radius = 1.3f;
            lp.flags = 1;
            actor_send_msg(v->lightId, 0x1000, &lp);
        }
        d = v->body.frame.pos.x - g_listener_pos.x;
        distSq = d * d;
        d = v->body.frame.pos.y - g_listener_pos.y;
        distSq += d * d;
        d = v->body.frame.pos.z - g_listener_pos.z;
        distSq += d * d;
        if (v->soundSlot != 0xFF) {
            if (distSq > 2.25f) {
                _sndRemoveEmitter(&g_missile_snd_emitters[v->soundSlot]);
                g_missile_snd_free_slots[g_missile_snd_free_count++] = v->soundSlot;
                v->soundSlot = 0xFF;
            } else {
                sndUpdateEmitter(&g_missile_snd_emitters[v->soundSlot], &v->body.frame.pos, &v->body.vel, 0x50);
            }
        } else if (g_missile_snd_free_count != 0 && distSq < 2.25f) {
            v->soundSlot = g_missile_snd_free_slots[--g_missile_snd_free_count];
            sndAddEmitterEx(&g_missile_snd_emitters[v->soundSlot], &v->body.frame.pos, &v->body.vel, 1.5f, 0.5f, 0xF, 0x32, 0xA, 0x50, 0x14);
        }
        return 1;
    }
    case MSG_DRAW:
        pose_to_mtx34_vec_scale(F5_PTR_GET(v->inst, ModelInst)->mtx, &v->body.frame, &v->scale);
        Model_Draw(F5_PTR_LOAD(data, void), F5_PTR_GET(v->inst, ModelInst), &v->body.frame, 1.0f);
        if (v->soundOn != 0) {
            sndUpdateEmitter(&v->emitter, &v->body.frame.pos, &v->body.vel, 0x28);
        }
        return 1;
    case MSG_MODIFY_SHOT: {
        MissileModifyMsg *mc = (MissileModifyMsg *)data;
        switch (mc->kind) {
        case SHOTMOD_TARGET:
            if (v->type == 14) {
                v->passTarget = 1;
            } else if (mc->targetId != 0xFFFF && (v->targetList != 0xFFFF || (v->targetList = actor_list_alloc_node(obj)) != 0xFFFF)) {
                v->targetNode = actor_list_add(v->targetList, Obj_Get(mc->targetId));
                if (v->targetNode != 0xFFFF) {
                    v->hasTarget = 1;
                    v->steerInterval = mc->steerInterval;
                    if (mc->maxActiveTime != 0.0f) {
                        v->burnTime = mc->maxActiveTime;
                    } else {
                        v->burnTime = 12.0f;
                    }
                    if (mc->mode < 2) {
                        v->avoidGround = mc->mode;
                    } else {
                        v->avoidGround = 1;
                    }
                    if (mc->maxSpeed > 0.0f) {
                        v->maxSpeed = mc->maxSpeed;
                    }
                    if (mc->turnRate >= 0.0f) {
                        v->turnRate = mc->turnRate;
                    }
                    if (mc->targetId == Player_GetObjId(0)) {
                        v->targetIsPlayer = 1;
                    }
                }
            }
            break;
        case SHOTMOD_MAX_SPEED:
            v->maxSpeed = mc->value;
        case SHOTMOD_DAMAGE: {
            f32 dmg = (f32)v->damage * mc->value;
            if (dmg > 65535.0f) {
                dmg = 65535.0f;
            }
            v->damage = (u16)(u32)dmg;
            break;
        }
        case SHOTMOD_HOME_DELAY:
            v->homeDelay = mc->value;
            break;
        case SHOTMOD_CLUSTER_PART:
            v->isClusterPart = 1;
            break;
        }
        return 1;
    }
    case MSG_HIT:
        if (v->type == 11) {
            ObjHitMsg *hitMsg = (ObjHitMsg *)data;
            if (F5_PTR_GET(hitMsg->pos, void) != NULL) {
                ion_spark_spawn(F5_PTR_GET(hitMsg->pos, void), 0.4f);
            }
            sndAddEmitter(NULL, &v->body.frame.pos, &v->body.frame.pos, 20.0f, 0.4f, 0, 0x21, 0x78, 0x50);
            if (hitMsg->sourceId != 0xFFFF) {
                actor_destroy(hitMsg->sourceId);
            }
delete_self:
            actor_destroy(obj->id);
            return 1;
        }
        return 1;
    case MSG_QUERY: {
        u16 *reply = (u16 *)data;
        switch (v->type) {
        case SHOT_MISSILE:
        case SHOT_AI_MISSILE:
            reply[1] = 0x1002;
            break;
        case SHOT_TORPEDO:
            reply[1] = 0x1003;
            break;
        case SHOT_CLUSTER:
            reply[1] = 0x1004;
            break;
        }
        return 1;
    }
    }
    return 1;
}

void missile_sound_pool_init(void) {
    s32 i = 3;
    s8 *p = (s8 *)g_missile_snd_free_slots + i;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    g_missile_snd_free_count = 4;
}
