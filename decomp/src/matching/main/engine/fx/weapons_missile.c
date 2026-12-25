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
    s32 f0;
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
    s32 f20;
    void *self;
    u16 f28;
    u8 f2A;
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
    ModelDef *def;
    void *lodDist;
    u8 pad08[0x20];
    f32 mtx[12]; /* +0x28 */
} ModelInst;
typedef struct {
    u32 pad00;
    void *data;      /* +0x04 */
    ObjFrame *frame; /* +0x08 */
    ModelInst *inst; /* +0x0C */
    u8 pad10[0x06];
    u16 id;          /* +0x16 */
    u8 flags;        /* +0x18 */
    s8 priority;     /* +0x19 */
} GameObj;
typedef struct {
    Vec3 size;       /* +0x00 */
    ObjFrame *frame; /* +0x0C */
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
    void *palette;   /* +0x14 */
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
    void *pos;       /* +0x08 */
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
    ModelInst *inst;   /* +0x00 */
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
extern void *k_weapon_model_names[];
extern s32 k_missile_lod_dists;
extern u8 g_InFrontend;
extern s32 g_MissionStats[];
extern u8 *particle_colors;
extern u16 g_ObjListShotsA;
extern u16 g_ObjListShotsB;
extern u16 g_ObjListSolid;
extern void *g_weapon_lights_pal;
extern SndEmitter g_missile_snd_emitters[];
extern u8 g_missile_snd_free_count;
extern Vec3 g_listener_pos;

extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern double fabs(double);
extern void c_memcpy(void *, void *, s32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern void actor_send_msg(u16, s32, void *);
extern u16 weapon_fire_projectile(s32, u16, ObjBody *, void *, s32, f32, f32);
extern s32 spatial_cone_query_entities(PickQuery *);
extern u16 actor_list_alloc_node(GameObj *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern u16 actor_list_iter_begin(u16, void *);
extern u16 actor_create(void *, void *, s32, s32);
extern GameObj *Obj_Get(u16);
extern void DLight_Handler(void);
extern ModelInst *hob_inst_create(void *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, ObjFrame *, f32);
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
extern void sndUpdateEmitter(SndEmitter *, Vec3 *, Vec3 *, s32);

void missile_update_guidance(MissileSteerVars *arg0, Vec3f *arg1, f32 arg2) {
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
    extern f32 vec3_length(Vec3f *);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void basis_orthonormalize(Vec3f *);
    extern f32 World_GetHeight(f32, f32, void *, void *);
    extern void _sndRemoveEmitter(s32 *);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);

    Vec3f toTarget;
    Vec3f dir;
    Vec3f axis;
    Quat q;
    Vec3f probe;
    Quat q2;
    Vec3f flatFwd;
    Vec3f downAxis;
    Vec3f pitchAxis;

    arg0->steerTimer -= arg2;
    if (arg0->steerTimer <= 0.0f) {
        arg0->steerTimer = arg0->steerInterval;
        toTarget.x = arg1->x - arg0->pos.x;
        toTarget.y = arg1->y - arg0->pos.y;
        toTarget.z = arg1->z - arg0->pos.z;

        if (arg0->hasSound != 0) {
            f32 dist;
            f32 t = vec3_length(&toTarget);
            dist = t;
            arg0->soundTimer -= arg2;
            if (t > 6.0f) {
                if (arg0->soundTimer <= 0.0f) {
                    if (arg0->soundLooping == 1) {
                        arg0->soundLooping = 0;
                        _sndRemoveEmitter(&arg0->soundHandle);
                    }
                    arg0->soundTimer = dist / 25.0f;
                    sndAddEmitter(0, &arg0->pos, &arg0->vel, 24.0f, 0.1f, 0, 0x3F, 0x7F, 0x28);
                }
            } else {
                arg0->soundTimer = 0.0f;
                if (arg0->soundLooping == 0) {
                    arg0->soundLooping = 1;
                    sndAddEmitterEx(&arg0->soundHandle, &arg0->pos, &arg0->vel, 24.0f, 0.1f, 7, 0x40, 1, 0x7F, 0x28);
                }
            }
        }

        if (vec3_length(&toTarget) < 4.0f) {
            arg0->avoidGround = 0;
        }

        hal_VecNormalizeTo(&dir, &toTarget);
        hal_VecCross(&axis, &arg0->fwd, &dir);
        if (vec3_length(&axis) > 0.00001f) {
            f32 maxTurn = arg0->turnRate * 30.0f * arg2;
            f32 ang = math_acos_via_asin_complement(three_component_dot_product(&dir, &arg0->fwd)) * 57.29578f;
            if (ang > maxTurn) {
                ang = maxTurn;
            } else if (ang < -maxTurn) {
                ang = -maxTurn;
            }
            drive_trig_pair_step(&q, &axis, ang);
            quat_rotate_vector(&q, &arg0->fwd, &dir);
            arg0->fwd = dir;
            quat_rotate_vector(&q, &arg0->up, &dir);
            arg0->up = dir;
            basis_orthonormalize(&arg0->pos);
        }

        if (arg0->avoidGround == 1) {
            probe.x = arg0->pos.x + ((arg0->vel.x != 0.0f) ? (1.0f / arg0->vel.x) * 4.0f : 0.0f) * (arg2 * 30.0f);
            probe.y = arg0->pos.y + ((arg0->vel.y != 0.0f) ? (1.0f / arg0->vel.y) * 4.0f : 0.0f) * (arg2 * 30.0f);
            probe.z = arg0->pos.z + ((arg0->vel.z != 0.0f) ? (1.0f / arg0->vel.z) * 4.0f : 0.0f) * (arg2 * 30.0f);
            if (World_GetHeight(probe.x, probe.z, &g_HeightCache, NULL) - arg0->pos.y < 0.1f) {
                f32 pull = (arg0->turnRate + 2.0f) * arg0->speed * (arg2 * 30.0f);
                flatFwd.x = arg0->fwd.x;
                flatFwd.y = 0.0f;
                flatFwd.z = arg0->fwd.z;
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
                        quat_rotate_vector(pq, &arg0->fwd, &dir);
                        arg0->fwd = dir;
                        quat_rotate_vector(pq, &arg0->up, &dir);
                        arg0->up = dir;
                        basis_orthonormalize(&arg0->pos);
                    } else if (pull > 0.0f) {
                        Quat *pq = &q2;
                        ang = pull;
                        if (ang > 15.0f) {
                            ang = 15.0f;
                        }
                        drive_trig_pair_step(pq, &pitchAxis, ang);
                        quat_rotate_vector(pq, &arg0->fwd, &dir);
                        arg0->fwd = dir;
                        quat_rotate_vector(pq, &arg0->up, &dir);
                        arg0->up = dir;
                        basis_orthonormalize(&arg0->pos);
                    }
                }
            }
        }
    }

    arg0->accel += 0.4f;
    arg0->speed += arg0->accel;
    if (arg0->speed > arg0->maxSpeed) {
        arg0->speed = arg0->maxSpeed;
    }
    arg0->vel.x = arg0->fwd.x * arg0->speed;
    arg0->vel.y = arg0->fwd.y * arg0->speed;
    arg0->vel.z = arg0->fwd.z * arg0->speed;
    arg0->pos.x += arg0->vel.x * arg2;
    arg0->pos.y += arg0->vel.y * arg2;
    arg0->pos.z += arg0->vel.z * arg2;
}

void Missile_Turn(FallObj *arg0, f32 arg1) {
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
    extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
    extern f32 vec3_length(Vec3f *);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void basis_orthonormalize(Vec3f *);

    Vec3f down = { 0.0f, 1.0f, 0.0f };
    Quat q;
    Vec3f axis;
    f32 ang;

    ang = math_acos_via_asin_complement(three_component_dot_product(&down, &arg0->fwd)) * 57.29578f;
    if (fabs((f64)ang) > 1.0) {
        hal_VecCross(&axis, &arg0->fwd, &down);
        if (vec3_length(&axis) > 0.00001f) {
            if (ang < 0.0f) {
                quat_from_unit_axis_angle(&q, &axis, (ang < -15.0f) ? -15.0f : ang);
            } else if (ang > 0.0f) {
                quat_from_unit_axis_angle(&q, &axis, (ang > 15.0f) ? 15.0f : ang);
            }
            quat_rotate_vector(&q, &arg0->fwd, &axis);
            arg0->fwd = axis;
            quat_rotate_vector(&q, &arg0->up, &axis);
            arg0->up = axis;
            basis_orthonormalize(&arg0->pos);
        }
    }
    {
        f32 vx = arg0->fwd.x * arg0->speed;
        f32 vy = arg0->fwd.y * arg0->speed;
        f32 vz;
        arg0->fallVel += 0.4f;
        vz = arg0->fwd.z * arg0->speed;
        arg0->vel.x = vx;
        arg0->vel.y = vy + arg0->fallVel;
        arg0->vel.z = vz;
        arg0->pos.x += arg0->vel.x * arg1;
        arg0->pos.y += arg0->vel.y * arg1;
        arg0->pos.z += arg0->vel.z * arg1;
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
    q.f20 = 0;
    q.f28 = 0xFFFF;
    q.self = &tag;
    q.f2A = 1;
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

s32 missile_split_cluster_warheads(MissileSplitVars *arg0, f32 arg1) {
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
    extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);

    u16 targets[7];

    if (arg0->passTarget == 0 || Missile_PickTarget(&arg0->body, 7, 35.0f, 35.0f, targets) == 0) {
        arg0->passTarget = 0;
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
        launch.pos = arg0->body.pos;

        for (i = 0; i < 7; i++) {
            u16 id;

            if (i == 0) {
                launch.fwd = arg0->body.fwd;
                launch.up = arg0->body.up;
                launch.vel = launch.fwd;
                hal_VecCross(&axis, &arg0->body.up, &arg0->body.fwd);
                quat_from_unit_axis_angle(&tilt, &axis, 6.25f);
            } else {
                quat_from_unit_axis_angle(&spin, &arg0->body.fwd, (f32)i * 60.0f);
                hal_QuatMul(&spin, &tilt, &rot);
                quat_rotate_vector(&rot, &arg0->body.fwd, &launch.fwd);
                quat_rotate_vector(&rot, &arg0->body.up, &launch.up);
                launch.vel = launch.fwd;
            }
            id = weapon_fire_projectile(10, arg0->ownerId, &launch, &k_cluster_submissile_scale, 0, arg0->damage, 1.0f);
            if (arg0->passTarget != 0) {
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
    extern f32 vec3_length(Vec3 *);
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void sndAddEmitterEx(SndEmitter *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern void _sndRemoveEmitter(SndEmitter *);
    extern u8 g_missile_snd_free_slots[];

    MissileVars *v = (MissileVars *)obj->data;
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

        v->inst = hob_inst_create(k_weapon_model_names[((ProjectileParams *)data)->type]);
        v->inst->lodDist = &k_missile_lod_dists;
        obj->frame = &v->body.frame;
        obj->inst = v->inst;
        src = ((ProjectileParams *)data)->frame;
        v->scale = ((ProjectileParams *)data)->size;
        v->body.frame.fwd = src->fwd;
        v->body.frame.up = src->up;
        v->body.vel.x = src->fwd.x * ((ProjectileParams *)data)->speed;
        v->body.vel.y = src->fwd.y * ((ProjectileParams *)data)->speed;
        v->body.vel.z = src->fwd.z * ((ProjectileParams *)data)->speed;
        ahead = sqrtf(v->inst->def->radiusSq) * v->scale.z;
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
        lp.palette = g_weapon_lights_pal;
        lp.colour = k_weapon_light_colors[v->type];
        lp.colour2 = k_weapon_light_colors[v->type] + 0x10;
        lp.rate = 60.0f;
        lp.flags = 0x100;
        v->lightId = actor_create((void *)DLight_Handler, &lp, 2, (u8)(obj->priority + 10));
        switch (v->type) {
        case SHOT_MISSILE:
        case SHOT_CLUSTER:
            colours = particle_colors + 0x140;
            actor_list_add(g_ObjListShotsA, obj);
            break;
        case SHOT_TORPEDO:
            colours = particle_colors + 0x180;
            actor_list_add(g_ObjListShotsA, obj);
            if (((ProjectileParams *)data)->ownerId == Player_GetObjId(0) && Player_GetCraftType(0) == 8) {
                colours = particle_colors + 0x1A0;
                if (v->lightId != 0xFFFF) {
                    lp.colour = 0x30;
                    lp.colour2 = 0x40;
                    lp.rate = 60.0f;
                    lp.flags = 0x102;
                    lp.palette = g_weapon_lights_pal;
                    actor_send_msg(v->lightId, 0x1000, &lp);
                }
            }
            break;
        default:
            colours = particle_colors + 0x160;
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
        hob_inst_destroy(v->inst);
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
                    if (target->inst != NULL) {
                        aim = *(ObjFrameBody *)target->frame;
                        coll_model_world_center_get(target->inst, &aim.frame.pos);
                        missile_update_guidance(v, &aim, dt);
                    } else {
                        missile_update_guidance(v, (ObjFrameBody *)target->frame, dt);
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
                m.pos = &hit;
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
        pose_to_mtx34_vec_scale(v->inst->mtx, &v->body.frame, &v->scale);
        Model_Draw(*(void **)data, v->inst, &v->body.frame, 1.0f);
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
            if (hitMsg->pos != NULL) {
                ion_spark_spawn(hitMsg->pos, 0.4f);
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
    extern s8 g_missile_snd_free_slots[4];

    s32 i = 3;
    s8 *p = g_missile_snd_free_slots + i;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    g_missile_snd_free_count = 4;
}
