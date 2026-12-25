/* Merged Pure-C TU: main/engine/fx/weapons_bomb (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

enum WeaponPhaseSlot {
    WEAPON_PHASE_0 = 0,
    WEAPON_PHASE_1 = 1,
    WEAPON_PHASE_2 = 2
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    f32 pad[9];
} Mtx3x4;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    u8 pad0[0x8];
    Mtx3x4 *mtx;
    s32 fC;
} TargetObj;
typedef struct {
    u8 pad0[0xB4];
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f vel;
    u8 padE4[0x1C];
    Vec3f initDir;
    f32 speed;
    f32 maxDot;
    f32 turnRate;
    u16 targetId;
    u16 pad11A;
    u8 homing;
} LaserObj;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad_00[0x48];
    f32 radiusSq;
} ModelDef;
typedef struct {
    ModelDef *def;
    f32 *lodDist;
    u8 pad_08[0x20];
    f32 mat[12];
    u8 pad_58[0x5C];
} SingleInst;
typedef struct {
    SingleInst inst;
    ObjBody body;
    Vec3 size;
    f32 age;
    f32 lifetime;
    u16 ownerId;
    u16 lightId;
    u16 damage;
    u8 type;
    u8 soundSlot;
    Vec3 homeDir;
    f32 homeSpeed;
    f32 homeCone;
    f32 homeRate;
    u16 targetList;
    u16 targetNode;
    u8 homing;
    u8 pad_11d[3];
} LaserVars;
typedef struct {
    u8 pad_00[4];
    void *data;
    ObjFrame *frame;
    void *inst;
    u8 pad_10[4];
    u16 flags;
    u16 id;
    s8 memSlot;
    u8 priority;
} GameObj;
typedef struct {
    f32 size[3];
    ObjBody *frame;
    f32 speed;
    s32 type;
    u16 ownerId;
    s16 flags;
    u16 damage;
    u16 pad;
} ProjectileParams;
typedef struct {
    Vec3 pos;
    f32 radius;
    u16 flags;
    u16 pad;
    void *palette;
    u8 colour;
    u8 colour2;
    u8 pad_1a[2];
    f32 rate;
} DLightParams;
typedef struct {
    Vec3 pos;
    Vec3 normal;
    f32 frac;
    u8 pad_1c[0x0C];
} WorldHit;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    Vec3 *pos;
} ObjHitMsg;
typedef struct {
    u16 a;
    s16 b;
} QueryMsg;
typedef struct {
    s16 kind;
    u16 targetId;
    u8 pad_04[8];
    f32 turnRate;
    f32 coneDeg;
    u8 pad_14[4];
    f32 value;
    u8 mode;
} LaserModifyMsg;
typedef struct {
    u8 raw[0x44];
} SndEmitter;
typedef struct {
    u8 pad_00[8];
    s32 hitCount;
} PlayerStats;
typedef struct { u16 cur, next, next2; } ObjListIter;
typedef struct { u16 f0, f2, f4, dmg; s32 f8; } BombSplashMsg;
typedef struct { u8 pad[0xC]; void *inst; } BombTargetObj;
typedef struct {
    u8 pad0[0x90];
    Vec3f pos;
    u8 pad9C[0x34];
    f32 radius;
    u16 padD4;
    u16 damage;
} BombSplashVars;
typedef struct {
    u8 pad0[0x18];
    f32 t;
    u8 pad1C[0xC];
} HitResult;
typedef struct HalSprite HalSprite;
struct HalSprite {
    HalSprite *next;
    HalSprite *prev;
    s16 pos[3];
    u16 padE;
    u16 flags;
    u16 material;
    u8 pad14[0xC];
    f32 width;
    f32 height;
    u16 pad28;
    u16 pad2A;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};
typedef struct {
    HalSprite spr;
    HalSprite trailSpr[2];
    Vec3f pos;
    Vec3f trailPos[2];
    Vec3f vel;
    f32 scale;
    f32 trailScale[2];
    f32 age;
    f32 blastRadius;
    u16 owner;
    u16 damage;
    u8 weaponType;
    u8 hit;
    u16 padDA;
} BombVars;
typedef struct {
    u32 pad0;
    BombVars *vars;
    u8 pad8[0xE];
    u16 id;
} BombGameObj;
typedef struct {
    u8 pad0[0xC];
    void *collider;
} BombColliderObj;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} SpawnSrc;
typedef struct {
    f32 scale;
    u8 pad4[8];
    SpawnSrc *src;
    u8 pad10[7];
    u8 weaponType;
    u16 owner;
    u16 pad1A;
    u16 damage;
} BombCreateParams;
typedef struct {
    void *view;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    struct {
        u8 pad0[0x20];
        HalSprite *spriteList;
    } *drawLists;
} DrawCtx;
typedef struct {
    s16 cmd;
    u8 pad2[0x16];
    f32 val;
} SetPropMsg;
typedef struct {
    u16 pad0;
    u16 type;
} TypeQueryMsg;
typedef struct {
    u16 srcId;
    u16 ownerId;
    s16 weaponType;
    u16 damage;
    HitResult *hit;
} DamageMsg;
typedef struct {
    u16 cur;
    u16 next;
    s16 nextNext;
    u16 pad6;
    Vec3f delta;
} RayIter;
typedef struct {
    Vec3f pos;
    f32 fwdX;
    f32 fwdY;
    f32 fwdZ;
    f32 upX;
    f32 upY;
    f32 upZ;
    Vec3f vel;
} BombRay;

extern s32 g_CurrentLevelId;
extern u32 g_RenderFrameCount;
extern u16 g_ObjListShotsA;
extern ModelDef *g_weapon_models[];
extern SndEmitter g_LaserEmitters[];
extern u8 g_laser_snd_free_count;
extern u8 g_laser_snd_free_slots[];
extern u8 g_weapon_phase_idx;
extern void *g_weapon_lights_pal;
extern Vec3 g_listener_pos;
extern u8 k_weapon_light_colors[];
extern f32 k_bomb_small_lod_dists[];
extern f32 k_bomb_large_lod_dists[];
extern Vec3 g_WorldUp;
extern u8 g_InFrontend;
extern u16 g_weapon_bomb_texmat[];

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern void basis_orthonormalize(Vec3f *);
extern void *gsys_malloc(u32 size, s32 flags);
extern f32 __cosf(f32 x);
extern u16 actor_list_alloc_node(GameObj *obj);
extern void actor_list_remove(u16 node, GameObj *obj);
extern u16 actor_create(void *handler, void *data, s32 flags, u8 priority);
extern s32 DLight_Handler(GameObj *obj, s16 msg, void *data);
extern void Model_Draw(void *view, SingleInst *inst, ObjFrame *frame, f32 scale);
extern void hob_inst_create_simple(ModelDef *def, SingleInst *inst);
extern void pose_to_mtx34_vec_scale(f32 *mat, ObjFrame *frame, Vec3 *scale);
extern void Shockwave_SpawnType(Vec3 *pos, s32 type);
extern void explosion_spawn(Vec3 *pos);
extern u8 weapon_impact_fx_spawn(Vec3 *pos, Vec3 *fwd, u16 ownerId, s32 a3);
extern void sndAddEmitterEx(void *em, Vec3 *pos, Vec3 *vel, f32 a3, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
extern void _sndRemoveEmitter(void *em);
extern void sndUpdateEmitter(void *em, Vec3 *pos, Vec3 *vel, s32 a3);
extern void *heap_alloc(s32, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern void ground_shockwave_spawn(Vec3f *, f32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);

void Laser_Home(LaserObj *arg0, f32 arg1) {
    extern f32 vec3_length(Vec3f *);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern u16 actor_list_iter_begin(u16, s32);
    extern TargetObj *Obj_Get(u16);
    extern void coll_model_world_center_get(s32, Mtx3x4 *);

    Mtx3x4 mtx;
    Vec3f toTarget;
    Vec3f axis;
    Quat rot;

    if (arg0->homing == 1) {
        u16 handle = actor_list_iter_begin(arg0->targetId, 0);

        if (handle != 0xFFFF) {
            TargetObj *tgt = Obj_Get(handle);
            mtx = *tgt->mtx;
            if (tgt->fC != 0) {
                coll_model_world_center_get(tgt->fC, &mtx);
            }

            toTarget.x = mtx.pos.x - arg0->pos.x;
            toTarget.y = mtx.pos.y - arg0->pos.y;
            toTarget.z = mtx.pos.z - arg0->pos.z;
            hal_VecCross(&axis, &arg0->dir, &toTarget);
            if (vec3_length(&axis) > 0.00001f) {
                f32 maxAngle = arg0->turnRate * 30.0f * arg1;
                f32 angle;

                hal_VecNormalize(&toTarget);
                angle = math_acos_via_asin_complement(three_component_dot_product(&toTarget, &arg0->dir)) * 57.29578f;
                if (angle > maxAngle) {
                    angle = maxAngle;
                } else if (angle < -maxAngle) {
                    angle = -maxAngle;
                }
                drive_trig_pair_step(&rot, &axis, angle);
                quat_rotate_vector(&rot, &arg0->dir, &toTarget);
                arg0->dir = toTarget;
                quat_rotate_vector(&rot, &arg0->up, &toTarget);
                arg0->up = toTarget;
                basis_orthonormalize(&arg0->pos);
                if (three_component_dot_product(&arg0->initDir, &arg0->dir) <= arg0->maxDot) {
                    arg0->homing = 0;
                }
            }
            arg0->vel.x = arg0->dir.x * arg0->speed;
            arg0->vel.y = arg0->dir.y * arg0->speed;
            arg0->vel.z = arg0->dir.z * arg0->speed;
        } else {
            arg0->homing = 0;
        }
    }
}

#define NULL ((void *)0)
static __inline__ u16 Laser_FindTargetAhead(ObjBody *src, f32 lead, u16 ignoreId, u16 list, WorldHit *out) {
    extern u16 List_Next(void *iter);
    extern u16 actor_list_iter_begin(u16 list, void *iter);
    extern GameObj *Obj_Get(u16 id);
    extern s32 coll_ray_vs_model(void *inst, ObjFrame *frame, Vec3 *delta, WorldHit *hit);

    u32 iter[2];
    Vec3 delta;
    u16 cur;
    u16 best = 0xFFFF;
    f32 bestFrac = 2.0f;

    delta.x = src->vel.x * lead;
    delta.y = src->vel.y * lead;
    delta.z = src->vel.z * lead;

    cur = actor_list_iter_begin(list, iter);
    while (cur != 0xFFFF) {
        if (ignoreId == 0xFFFF || ignoreId != cur) {
            GameObj *t = Obj_Get(cur);
            if (t->inst != NULL) {
                if (coll_ray_vs_model(t->inst, &src->frame, &delta, out) != 0) {
                    if (out->frac < bestFrac) {
                        bestFrac = out->frac;
                        best = cur;
                    }
                }
            }
        }
        cur = List_Next(iter);
    }
    return best;
}

static __inline__ u16 Laser_Probe(LaserVars *v, f32 dt, WorldHit *hit) {
    extern u16 g_ObjListSolid;

    f32 lead; u16 ignore; do { lead = dt * 3.5f; } while (0);
    if (v->age < 1.0f) {
        ignore = v->ownerId;
    } else {
        ignore = 0xFFFF;
    }
    return Laser_FindTargetAhead(&v->body, lead, ignore, g_ObjListSolid, hit);
}

s32 Laser_Create(GameObj *obj, u16 msg, void *data) {
    extern PlayerStats g_MissionStats;
    extern u8 g_HeightCache[];
    extern u16 g_ObjListShotsB;
    extern f32 vec3_length(Vec3 *v);
    extern f32 three_component_dot_product(Vec3 *a, Vec3 *b);
    extern u16 actor_list_add(u16 list, GameObj *obj);
    extern void actor_send_msg(u16 id, s32 msg, void *data);
    extern void actor_destroy(u16 id);
    extern u16 actor_list_iter_begin(u16 list, void *iter);
    extern GameObj *Obj_Get(u16 id);
    extern f32 World_GetHeight(f32 x, f32 z, void *cache, void *outNorm);
    extern u16 Player_GetObjId(s32 player);
    extern void sndAddEmitter(void *em, Vec3 *pos, Vec3 *vel, f32 a3, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

    LaserVars *v = (LaserVars *)obj->data;
    DLightParams lp;
    ObjHitMsg m;
    WorldHit hit;

    switch (msg) {
    case MSG_CREATE: {
        ProjectileParams *p = (ProjectileParams *)data;
        u16 player = Player_GetObjId(0);
        f32 ahead;

        switch (g_weapon_phase_idx) {
        case WEAPON_PHASE_1:
            obj->flags |= 0x200;
            break;
        case WEAPON_PHASE_2:
            obj->flags |= 0x400;
            break;
        }
        g_weapon_phase_idx = (u8)((g_weapon_phase_idx + 1) % 3);

        p->type &= 0x1F;
        switch (p->type) {
        case SHOT_LASER_HOMING:
        case SHOT_LASER_TIE:
        case SHOT_LASER_ATAT:
            obj->data = gsys_malloc(sizeof(LaserVars), 0);
            v = (LaserVars *)obj->data;
            break;
        }

        hob_inst_create_simple(g_weapon_models[p->type], &v->inst);
        if (p->ownerId == player) {
            v->inst.lodDist = k_bomb_large_lod_dists;
        } else {
            v->inst.lodDist = k_bomb_small_lod_dists;
        }

        v->body = *p->frame;
        v->body.vel.x = v->body.frame.fwd.x * p->speed;
        v->body.vel.y = v->body.frame.fwd.y * p->speed;
        v->body.vel.z = v->body.frame.fwd.z * p->speed;
        v->size.x = p->size[0];
        v->size.y = p->size[1];
        v->size.z = p->size[2];
        obj->frame = &v->body.frame;

        ahead = sqrtf(v->inst.def->radiusSq) * v->size.z;
        v->body.frame.pos.x = (p->frame->frame.pos.x + v->body.frame.fwd.x * ahead) + v->body.vel.x / 30.0f;
        v->body.frame.pos.y = (p->frame->frame.pos.y + v->body.frame.fwd.y * ahead) + v->body.vel.y / 30.0f;
        v->body.frame.pos.z = (p->frame->frame.pos.z + v->body.frame.fwd.z * ahead) + v->body.vel.z / 30.0f;

        v->damage = p->damage;
        v->ownerId = p->ownerId;
        v->age = 0.0f;
        v->lifetime = 1.5f;
        if (v->ownerId == player) {
            v->lifetime = 1.875f;
        }
        v->soundSlot = 0xFF;
        v->type = (u8)p->type;

        switch (v->type) {
        case SHOT_LASER_HOMING:
        case SHOT_LASER_TIE:
        case SHOT_LASER_ATAT:
            v->targetList = 0xFFFF;
            v->homing = 0;
            v->homeSpeed = p->speed;
        case SHOT_LASER_GREEN:
        case SHOT_LASER_ATST:
        case SHOT_LASER_TROOPER:
            actor_list_add(g_ObjListShotsB, obj);
            break;
        default:
            actor_list_add(g_ObjListShotsA, obj);
            break;
        }

        if (g_CurrentLevelId == 10) {
            p->flags = 0;
        }
        if (p->flags != 0) {
            if (v->ownerId != player && three_component_dot_product(&g_WorldUp, &v->body.frame.fwd) <= -0.17364810407161713f) {
                QueryMsg query;
                query.a = 0xFFFF;
                query.b = -1;
                actor_send_msg(v->ownerId, 11, &query);
                if (query.b == 13) {
                    Shockwave_SpawnType(&v->body.frame.pos, 0xB0);
                }
                v->lightId = 0xFFFF;
            } else {
                lp.pos.x = v->body.frame.pos.x;
                lp.pos.y = v->body.frame.pos.y;
                lp.pos.z = v->body.frame.pos.z;
                lp.radius = 1.3f;
                lp.palette = g_weapon_lights_pal;
                lp.colour = k_weapon_light_colors[v->type];
                lp.colour2 = (u8)(k_weapon_light_colors[v->type] + 0x10);
                lp.rate = 60.0f;
                lp.flags = 0x100;
                v->lightId = actor_create(DLight_Handler, &lp, 2, (u8)(obj->priority + 10));
            }
        } else {
            v->lightId = 0xFFFF;
        }
        break;
    }

    case MSG_DESTROY: {
        switch (v->type & 0x1F) {
        case SHOT_LASER_HOMING:
        case SHOT_LASER_TIE:
        case SHOT_LASER_ATAT:
            if (v->targetList != 0xFFFF && actor_list_iter_begin(v->targetList, NULL) != 0xFFFF) {
                actor_list_remove(v->targetNode, Obj_Get(v->targetNode));
            }
            break;
        }
        if (v->lightId != 0xFFFF) {
            actor_destroy(v->lightId);
        }
        if (v->soundSlot != 0xFF) {
            _sndRemoveEmitter(&g_LaserEmitters[v->soundSlot]);
            g_laser_snd_free_slots[g_laser_snd_free_count++] = v->soundSlot;
        }
        break;
    }

    case MSG_UPDATE: {
        f32 *dtp = (f32 *)data;
        u8 groundHit = 0;
        u8 waterImpact = 0;
        f32 d;
        f32 dist2;

        v->age += *dtp;
        if (v->age >= v->lifetime) {
            if (!(v->type & 0x40)) {
                v->type &= 0x1F;
                if (v->lightId != 0xFFFF) {
                    actor_destroy(v->lightId);
                    v->lightId = 0xFFFF;
                }
                v->size.z -= 0.2f;
                if (v->damage > 1) {
                    v->damage--;
                }
                if (v->size.z <= 0.0f) {
                    actor_destroy(obj->id);
                    return 1;
                }
            } else {
                groundHit = 1;
                goto impact;
            }
        }

        {
            u32 phase = g_RenderFrameCount % 3;
            u16 hitId;

            if (phase == 0 && (obj->flags & 0x600) == 0) {
                hitId = Laser_Probe(v, *dtp, &hit);
                if (hitId != 0xFFFF) {
                    if (hit.frac <= 0.34f) {
                    } else if (hit.frac <= 0.67f) {
                        hitId = 0xFFFF;
                        obj->flags |= 0x200;
                    } else {
                        hitId = 0xFFFF;
                        obj->flags |= 0x400;
                    }
                }
            } else if (phase == 1 && (obj->flags & 0x600) == 0x200) {
                hitId = Laser_Probe(v, *dtp, &hit);
                if (hitId != 0xFFFF) {
                    if (hit.frac <= 0.34f) {
                    } else if (hit.frac <= 0.67f) {
                        hitId = 0xFFFF;
                        obj->flags = (obj->flags & ~0x200) | 0x400;
                    } else {
                        hitId = 0xFFFF;
                        obj->flags &= ~0x600;
                    }
                }
            } else if (phase == 2 && (obj->flags & 0x600) == 0x400) {
                hitId = Laser_Probe(v, *dtp, &hit);
                if (hitId != 0xFFFF) {
                    if (hit.frac <= 0.34f) {
                    } else if (hit.frac <= 0.67f) {
                        hitId = 0xFFFF;
                        obj->flags &= ~0x600;
                    } else {
                        hitId = 0xFFFF;
                        obj->flags = (obj->flags | 0x200) & ~0x400;
                    }
                }
            } else {
                hitId = 0xFFFF;
            }

            if (hitId != 0xFFFF) {
                if (v->ownerId == Player_GetObjId(0)) {
                    g_MissionStats.hitCount++;
                }
                m.sourceId = obj->id;
                m.shooterId = v->ownerId;
                m.type = v->type & 0x1F;
                m.damage = v->damage;
                m.pos = &hit.pos;
                actor_send_msg(hitId, 5, &m);
                if (m.sourceId == 0xFFFF) {
                    explosion_spawn(&hit.pos);
                    goto sound;
                }
            }

            if (!(v->type & 0x80)) {
                groundHit = (World_GetHeight(v->body.frame.pos.x, v->body.frame.pos.z, g_HeightCache, NULL) <= v->body.frame.pos.y);
            }
        }

    impact:
        if (groundHit) {
            Vec3 tmp;
            tmp.x = v->body.frame.pos.x - v->body.vel.x * *dtp;
            tmp.y = v->body.frame.pos.y - v->body.vel.y * *dtp;
            tmp.z = v->body.frame.pos.z - v->body.vel.z * *dtp;
            waterImpact = weapon_impact_fx_spawn(&tmp, &v->body.frame.fwd, v->ownerId, 0);
        sound:
            tmp.x = 0.0f;
            tmp.y = 0.0f;
            tmp.z = 0.0f;
            if (!waterImpact) {
                sndAddEmitter(NULL, &v->body.frame.pos, &tmp, 24.0f, 0.5f, 0, 0xB, 0x78, 0x1E);
            } else {
                sndAddEmitter(NULL, &v->body.frame.pos, &tmp, 18.0f, 0.5f, 0, 0x73, 0x78, 0x1E);
            }
            actor_destroy(obj->id);
            return 1;
        }

        {
            u32 t = v->type & 0x1F;
            if (t == 4 || t == 5 || t == 1) {
                Laser_Home(v, *dtp);
            }
        }

        v->body.frame.pos.x += v->body.vel.x * *dtp;
        v->body.frame.pos.y += v->body.vel.y * *dtp;
        v->body.frame.pos.z += v->body.vel.z * *dtp;

        if (v->lightId != 0xFFFF) {
            lp.pos.x = v->body.frame.pos.x;
            lp.pos.y = v->body.frame.pos.y;
            lp.pos.z = v->body.frame.pos.z;
            lp.radius = 1.3f;
            lp.flags = 1;
            actor_send_msg(v->lightId, 0x1000, &lp);
        }

        d = v->body.frame.pos.x - g_listener_pos.x;
        dist2 = d * d;
        d = v->body.frame.pos.y - g_listener_pos.y;
        dist2 += d * d;
        d = v->body.frame.pos.z - g_listener_pos.z;
        dist2 += d * d;

        if (v->soundSlot != 0xFF) {
            if (dist2 > 2.25f) {
                _sndRemoveEmitter(&g_LaserEmitters[v->soundSlot]);
                g_laser_snd_free_slots[g_laser_snd_free_count++] = v->soundSlot;
                v->soundSlot = 0xFF;
            } else {
                sndUpdateEmitter(&g_LaserEmitters[v->soundSlot], &v->body.frame.pos, &v->body.vel, 0x50);
            }
        } else if (g_laser_snd_free_count != 0 && dist2 < 2.25f) {
            v->soundSlot = g_laser_snd_free_slots[--g_laser_snd_free_count];
            sndAddEmitterEx(&g_LaserEmitters[v->soundSlot], &v->body.frame.pos, &v->body.vel, 1.5f, 0.5f, 0xF, 0x28, 0xA, 0x50, 0x14);
        }
        break;
    }

    case MSG_DRAW:
        pose_to_mtx34_vec_scale(v->inst.mat, &v->body.frame, &v->size);
        Model_Draw(*(void **)data, &v->inst, &v->body.frame, 1.0f);
        break;

    case MSG_MODIFY_SHOT: {
        LaserModifyMsg *mm = (LaserModifyMsg *)data;
        switch (mm->kind) {
        case SHOTMOD_DAMAGE: {
            f32 dmg = (f32)v->damage * mm->value;
            if (dmg > 65535.0f) {
                dmg = 65535.0f;
            }
            v->damage = (u16)dmg;
            break;
        }
        case SHOTMOD_RANGE:
            if (mm->value != 0.0f) {
                v->lifetime = mm->value / vec3_length(&v->body.vel);
            }
            if (mm->mode != 0) {
                v->type |= 0x80;
                if (mm->mode == 1) {
                    v->type |= 0x40;
                }
            }
            break;
        case SHOTMOD_TARGET: {
            u32 t = v->type & 0x1F;
            if (t != 4 && t != 5 && t != 1) {
                break;
            }
            v->homing = 0;
            if (mm->targetId == 0xFFFF || mm->coneDeg == 0.0f) {
                break;
            }
            if (v->targetList == 0xFFFF) {
                v->targetList = actor_list_alloc_node(obj);
            }
            if (v->targetList == 0xFFFF) {
                break;
            }
            v->targetNode = actor_list_add(v->targetList, Obj_Get(mm->targetId));
            if (v->targetNode == 0xFFFF) {
                break;
            }
            v->homing = 1;
            v->homeDir = v->body.frame.fwd;
            v->homeCone = __cosf(mm->coneDeg * 0.01745329238474369f);
            v->homeRate = mm->turnRate;
            break;
        }
        }
        break;
    }

    case MSG_QUERY: {
        u16 *out = (u16 *)data;
        if ((v->type & 0x1F) == 12) {
            out[1] = 0x1001;
        } else {
            out[1] = 0x1000;
        }
        break;
    }
    }

    return 1;
}

void Bomb_DamageArea(BombSplashVars *arg0, u16 arg1) {
    extern s32 actor_send_msg(u16, u32, void *);
    extern u16 List_Next(ObjListIter *);
    extern u16 actor_list_iter_begin(u16, ObjListIter *);
    extern BombTargetObj *Obj_Get(u16);
    extern void coll_model_world_center_get(void *, Vec3f *);
    extern u16 g_ObjListSolid;

    ObjListIter it;
    BombSplashMsg msg;
    Vec3f delta;
    u16 id;
    msg.f0 = 0xFFFF;
    msg.f2 = 0xFFFF;
    msg.f4 = 9;
    msg.f8 = 0;
    id = actor_list_iter_begin(g_ObjListSolid, &it);
    while (id != 0xFFFF) {
        if (id != arg1) {
            void *inst = Obj_Get(id)->inst;
            if (inst != NULL) {
                f32 r, d2;
                coll_model_world_center_get(inst, &delta);
                delta.x -= arg0->pos.x;
                delta.y -= arg0->pos.y;
                delta.z -= arg0->pos.z;
                r = arg0->radius;
                d2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                if (d2 <= r * r) {
                    msg.dmg = (u32)((f32)arg0->damage * sqrtf((r - sqrtf(d2)) / r));
                    actor_send_msg(id, 5, &msg);
                }
            }
        }
        id = List_Next(&it);
    }
}

s32 bomb_actor_handler(BombGameObj *arg0, u16 arg1, void *arg2) {
    extern void actor_list_add(u16, BombGameObj *);
    extern void actor_send_msg(u16, s32, void *);
    extern void actor_destroy(u16);
    extern u16 List_Next(void *);
    extern u16 actor_list_iter_begin();
    extern BombColliderObj *Obj_Get(u16);
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern s32 coll_ray_vs_model(void *, BombRay *, Vec3f *, HitResult *);
    extern u16 Player_GetObjId(s32);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern s32 g_MissionStats[];
    extern s32 g_HeightCache;
    extern u16 g_ObjListShotsB[];
    extern u16 g_ObjListSolid[];

    HitResult hit;
    Vec3f tmpVec;
    BombRay ray;
    union {
        RayIter iter;
        DamageMsg dmg;
    } msg;
    BombVars *bv = arg0->vars;

    switch (arg1) {
        case MSG_CREATE: {
            BombCreateParams *p = (BombCreateParams *)arg2;
            bv = heap_alloc(sizeof(BombVars), 0);
            arg0->vars = bv;
            bv->spr.flags = 0x300;
            bv->spr.r = 0xFF;
            bv->spr.g = 0xFF;
            bv->spr.b = 0xFF;
            bv->spr.a = 0xFF;
            bv->spr.pos[2] = 0;
            bv->spr.pos[1] = 0;
            bv->spr.pos[0] = 0;
            bv->spr.pad2A = 0;
            bv->spr.pad28 = 0;
            bv->spr.material = g_weapon_bomb_texmat[0];
            bv->spr.width = bv->spr.height = p->scale;
            bv->vel = p->src->vel;
            bv->scale = p->scale;
            bv->pos.x = p->src->pos.x + bv->vel.x / 30.0f;
            bv->pos.y = p->src->pos.y + bv->vel.y / 30.0f;
            bv->pos.z = p->src->pos.z + bv->vel.z / 30.0f;
            bv->trailSpr[0] = bv->spr;
            bv->trailSpr[1] = bv->spr;
            bv->trailPos[0] = bv->pos;
            bv->trailPos[1] = bv->pos;
            bv->trailSpr[0].a = 0xC0;
            bv->trailScale[0] = bv->scale;
            bv->trailSpr[1].a = 0x60;
            bv->trailScale[1] = bv->scale;
            bv->trailSpr[0].width = bv->spr.width * 1.1f;
            bv->trailSpr[0].height = bv->spr.height * 1.1f;
            bv->trailSpr[1].width = bv->spr.width * 1.2f;
            bv->trailSpr[1].height = bv->spr.height * 1.2f;
            bv->damage = p->damage;
            bv->owner = p->owner;
            bv->age = 0.0f;
            bv->weaponType = p->weaponType;
            bv->blastRadius = 2.5f;
            bv->hit = 0;
            actor_list_add(g_ObjListShotsB[0], arg0);
            return 1;
        }

        case MSG_DESTROY:
            if (bv->hit != 0) {
                mem_fill_byte_fast(&tmpVec, 0, sizeof(Vec3f));
                ground_shockwave_spawn(&bv->pos, 1.0f);
                if (bv->weaponType == 8) {
                    sndAddEmitter(0, &bv->pos, &tmpVec, 24.0f, 0.4f, 0, 0x20, 0x78, 0x50);
                } else {
                    sndAddEmitter(0, &bv->pos, &tmpVec, 24.0f, 0.4f, 0, 0x6D, 0x78, 0x50);
                }
            }
            return 1;

        case MSG_UPDATE: {
            f32 dt = *(f32 *)arg2;
            u16 skipId;
            u16 bestId;
            f32 bestT;
            u16 curId;
            f32 groundY;
            f32 dt2;
            HitResult *pHit;

            bv->pos.x += bv->vel.x * dt;
            bv->pos.y += bv->vel.y * dt;
            bv->pos.z += bv->vel.z * dt;
            tmpVec.x = bv->trailPos[0].x - bv->pos.x;
            tmpVec.y = bv->trailPos[0].y - bv->pos.y;
            tmpVec.z = bv->trailPos[0].z - bv->pos.z;
            bv->trailPos[0].x = bv->pos.x + tmpVec.x * 0.1f;
            bv->trailPos[0].y = bv->pos.y + tmpVec.y * 0.1f;
            bv->trailPos[0].z = bv->pos.z + tmpVec.z * 0.1f;
            tmpVec.x = bv->trailPos[1].x - bv->trailPos[0].x;
            tmpVec.y = bv->trailPos[1].y - bv->trailPos[0].y;
            tmpVec.z = bv->trailPos[1].z - bv->trailPos[0].z;
            bv->trailPos[1].x = bv->trailPos[0].x + tmpVec.x * 0.1f;
            bv->trailPos[1].y = bv->trailPos[0].y + tmpVec.y * 0.1f;
            bv->trailPos[1].z = bv->trailPos[0].z + tmpVec.z * 0.1f;
            bv->vel.y += dt * 12.0f;

            ray.pos = bv->pos;
            ray.vel = bv->vel;
            ray.upX = 0.0f;
            ray.upY = 0.0f;
            ray.upZ = 0.0f;
            ray.fwdX = 0.0f;
            ray.fwdY = 0.0f;
            ray.fwdZ = 1.0f;

            skipId = 0xFFFF;
            if (bv->age < 1.0f) {
                skipId = bv->owner;
            }
            dt2 = *(f32 *)arg2;
            bestId = 0xFFFF;
            { u16 grp = g_ObjListSolid[0];
            bestT = 2.0f;
            msg.iter.delta.x = ray.vel.x * dt2;
            msg.iter.delta.y = ray.vel.y * dt2;
            msg.iter.delta.z = ray.vel.z * dt2;
            curId = actor_list_iter_begin(grp, &msg.iter); }
            pHit = &hit;
            if (curId != 0xFFFF) {
                do {
                    if (skipId == 0xFFFF || skipId != curId) {
                        void *col = Obj_Get(curId)->collider;
                        if (col != NULL && coll_ray_vs_model(col, &ray, &msg.iter.delta, pHit) != 0) {
                            if (pHit->t < bestT) {
                                bestT = pHit->t;
                                bestId = curId;
                            }
                        }
                    }
                    curId = List_Next(&msg.iter);
                } while (curId != 0xFFFF);
            }

            curId = bestId;
            if (curId != 0xFFFF) {
                if (g_InFrontend == 0 && bv->owner == Player_GetObjId(0)) {
                    g_MissionStats[2]++;
                }
                msg.dmg.srcId = arg0->id;
                msg.dmg.ownerId = bv->owner;
                msg.dmg.weaponType = bv->weaponType;
                msg.dmg.damage = bv->damage;
                msg.dmg.hit = &hit;
                actor_send_msg(curId, 5, &msg.dmg);
                bv->hit = 1;
                goto explode;
            }

            groundY = World_GetHeight(bv->pos.x, bv->pos.z, &g_HeightCache, 0);
            if (groundY <= bv->pos.y) {
                bv->pos.y = groundY;
                if (World_GetSurfaceType(bv->pos.x, bv->pos.z, &g_HeightCache) == 1) {
                    water_splash_spawn(&bv->pos, 0.6f, 1.2f, 1.0f, 2.0f, 0.5f);
                }
            explode:
                if (bv->blastRadius > 0.0f) {
                    Bomb_DamageArea(bv, curId);
                }
                bv->hit = 1;
                actor_destroy(arg0->id);
                return 1;
            }
            return 1;
        }

        case MSG_DRAW: {
            DrawCtx *ctx = (DrawCtx *)arg2;
            if (frustum_sphere_test(ctx->view, NULL, &bv->pos, 0.5f, NULL)) {
                HalSprite *head;
                s32 i;
                bv->spr.pos[0] = (s16)(s32)((bv->pos.x - ctx->camPos.x) * 256.0f);
                bv->spr.pos[1] = (s16)(s32)((bv->pos.y - ctx->camPos.y) * 256.0f);
                bv->spr.pos[2] = (s16)(s32)((bv->pos.z - ctx->camPos.z) * 256.0f);
                bv->spr.next = ctx->drawLists->spriteList;
                if (bv->spr.next != NULL) {
                    bv->spr.next->prev = &bv->spr;
                }
                bv->spr.prev = NULL;
                ctx->drawLists->spriteList = &bv->spr;

                for (i = 0; i < 2; i++) {
                    bv->trailSpr[i].pos[0] = (s16)(s32)((bv->trailPos[i].x - ctx->camPos.x) * 256.0f);
                    bv->trailSpr[i].pos[1] = (s16)(s32)((bv->trailPos[i].y - ctx->camPos.y) * 256.0f);
                    bv->trailSpr[i].pos[2] = (s16)(s32)((bv->trailPos[i].z - ctx->camPos.z) * 256.0f);
                    head = ctx->drawLists->spriteList;
                    bv->trailSpr[i].next = head;
                    if (head != NULL) {
                        head->prev = &bv->trailSpr[i];
                    }
                    bv->trailSpr[i].prev = NULL;
                    ctx->drawLists->spriteList = &bv->trailSpr[i];
                }
            }
            return 1;
        }

        case MSG_MODIFY_SHOT: {
            SetPropMsg *m = (SetPropMsg *)arg2;
            switch (m->cmd) {
                case SHOTMOD_DAMAGE: {
                    f32 dmg = (f32)bv->damage * m->val;
                    if (dmg > 65535.0f) {
                        dmg = 65535.0f;
                    }
                    bv->damage = (u16)dmg;
                    break;
                }
                case SHOTMOD_RADIUS:
                    bv->blastRadius = m->val;
                    break;
                default:
                    return 1;
            }
            break;
        }

        case MSG_QUERY:
            ((TypeQueryMsg *)arg2)->type = 0x1005;
            break;

        default:
            break;
    }
    return 1;
}
