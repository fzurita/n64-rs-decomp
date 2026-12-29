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
    F5_PTR_CELL(Mtx3x4) mtx;
    F5_PTR_CELL(void) inst;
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
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(f32) lodDist;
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
    F5_PTR_CELL(void) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(void) inst;
    u8 pad_10[4];
    u16 flags;
    u16 id;
    s8 memSlot;
    u8 priority;
} GameObj;
typedef struct {
    f32 size[3];
    F5_PTR_CELL(ObjBody) frame;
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
    F5_PTR_CELL(void) palette;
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
    F5_PTR_CELL(Vec3) pos;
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
typedef struct { u16 sourceId, shooterId, weaponType, dmg; s32 hitPos; } BombSplashMsg;
typedef struct { u8 pad[0xC]; F5_PTR_CELL(void) inst; } BombTargetObj;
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
    F5_PTR_CELL(HalSprite) next;
    F5_PTR_CELL(HalSprite) prev;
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
    F5_PTR_CELL(BombVars) vars;
    u8 pad8[0xE];
    u16 id;
} BombGameObj;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) collider;
} BombColliderObj;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} SpawnSrc;
typedef struct {
    f32 scale;
    u8 pad4[8];
    F5_PTR_CELL(SpawnSrc) src;
#ifdef PC_PORT
    /* On N64 BE, weaponType at +0x17 is the low byte of WeaponParams.type (s32 at +0x14);
     * on little-endian PC hosts, the low byte sits at +0x14. */
    u8 pad10[4];
    u8 weaponType;
    u8 pad15[3];
#else
    u8 pad10[7];
    u8 weaponType;
#endif
    u16 owner;
    u16 pad1A;
    u16 damage;
} BombCreateParams;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(HalSprite) spriteList;
} DrawList;
typedef struct {
    F5_PTR_CELL(void) view;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    F5_PTR_CELL(DrawList) drawLists;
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
    F5_PTR_CELL(HitResult) hit;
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
extern F5_PTR_CELL(ModelDef) g_weapon_models[];
extern SndEmitter g_LaserEmitters[];
extern u8 g_laser_snd_free_count;
extern u8 g_laser_snd_free_slots[];
extern u8 g_weapon_phase_idx;
extern F5_PTR_CELL(void) g_weapon_lights_pal;
extern Vec3 g_listener_pos;
extern u8 k_weapon_light_colors[];
extern f32 k_bomb_small_lod_dists[];
extern f32 k_bomb_large_lod_dists[];
extern Vec3 g_WorldUp;
extern u8 g_InFrontend;
extern u16 g_weapon_bomb_texmat[];
extern PlayerStats g_MissionStats;
extern u8 g_HeightCache[];
extern u16 g_ObjListShotsB[1];
extern u16 g_ObjListSolid;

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
extern s32 Model_Draw(void *, void *, void *, f32);
extern void * hob_inst_create_simple(void *, void *);
extern void pose_to_mtx34_vec_scale(f32 *mat, ObjFrame *frame, Vec3 *scale);
extern void Shockwave_SpawnType(Vec3 *pos, s32 type);
extern void explosion_spawn(Vec3 *pos);
extern s32 weapon_impact_fx_spawn(Vec3 *pos, Vec3 *fwd, u16 ownerId, s32 a3);
extern void sndAddEmitterEx(void *em, Vec3 *pos, Vec3 *vel, f32 a3, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern void *heap_alloc(s32, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern void ground_shockwave_spawn(Vec3f *, f32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern f32 vec3_length(void *);
extern f32 three_component_dot_product(void *, void *);
extern u16 actor_list_iter_begin(u16 list, void *iter);
extern u16 List_Next(void *iter);
extern void *Obj_Get(u16 id);
extern void coll_model_world_center_get(void *, void *);
extern s32 coll_ray_vs_model(void *inst, void *frame, void *delta, void *hit);
extern u16 actor_list_add(u16 list, void *obj);
extern s32 actor_send_msg(u16 id, u32 msg, void *data);
extern void actor_destroy(u16 id);
extern f32 World_GetHeight(f32 x, f32 z, void *cache, void *outNorm);
extern u16 Player_GetObjId(s32 player);
extern void sndAddEmitter(void *em, void *pos, void *vel, f32 a3, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

void Laser_Home(LaserObj *laser, f32 dt) {
    Mtx3x4 mtx;
    Vec3f toTarget;
    Vec3f axis;
    Quat rot;

    if (laser->homing == 1) {
        u16 handle = actor_list_iter_begin(laser->targetId, 0);

        if (handle != 0xFFFF) {
            TargetObj *tgt = Obj_Get(handle);
            mtx = *F5_PTR_GET(tgt->mtx, Mtx3x4);
            if (F5_PTR_GET(tgt->inst, void) != 0) {
                coll_model_world_center_get(F5_PTR_GET(tgt->inst, void), &mtx);
            }

            toTarget.x = mtx.pos.x - laser->pos.x;
            toTarget.y = mtx.pos.y - laser->pos.y;
            toTarget.z = mtx.pos.z - laser->pos.z;
            hal_VecCross(&axis, &laser->dir, &toTarget);
            if (vec3_length(&axis) > 0.00001f) {
                f32 maxAngle = laser->turnRate * 30.0f * dt;
                f32 angle;

                hal_VecNormalize(&toTarget);
                angle = math_acos_via_asin_complement(three_component_dot_product(&toTarget, &laser->dir)) * 57.29578f;
                if (angle > maxAngle) {
                    angle = maxAngle;
                } else if (angle < -maxAngle) {
                    angle = -maxAngle;
                }
                drive_trig_pair_step(&rot, &axis, angle);
                quat_rotate_vector(&rot, &laser->dir, &toTarget);
                laser->dir = toTarget;
                quat_rotate_vector(&rot, &laser->up, &toTarget);
                laser->up = toTarget;
                basis_orthonormalize(&laser->pos);
                if (three_component_dot_product(&laser->initDir, &laser->dir) <= laser->maxDot) {
                    laser->homing = 0;
                }
            }
            laser->vel.x = laser->dir.x * laser->speed;
            laser->vel.y = laser->dir.y * laser->speed;
            laser->vel.z = laser->dir.z * laser->speed;
        } else {
            laser->homing = 0;
        }
    }
}

#define NULL ((void *)0)
static __inline__ u16 Laser_FindTargetAhead(ObjBody *src, f32 lead, u16 ignoreId, u16 list, WorldHit *out) {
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
            if (F5_PTR_GET(t->inst, void) != NULL) {
                if (coll_ray_vs_model(F5_PTR_GET(t->inst, void), &src->frame, &delta, out) != 0) {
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
    f32 lead; u16 ignore; do { lead = dt * 3.5f; } while (0);
    if (v->age < 1.0f) {
        ignore = v->ownerId;
    } else {
        ignore = 0xFFFF;
    }
    return Laser_FindTargetAhead(&v->body, lead, ignore, g_ObjListSolid, hit);
}

s32 Laser_Create(GameObj *obj, u16 msg, void *data) {
    LaserVars *v = F5_PTR_GET(obj->data, LaserVars);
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
            F5_PTR_SET(obj->data, void, gsys_malloc(sizeof(LaserVars), 0));
            v = F5_PTR_GET(obj->data, LaserVars);
            break;
        }

        hob_inst_create_simple(F5_PTR_GET(g_weapon_models[p->type], ModelDef), &v->inst);
        if (p->ownerId == player) {
            F5_PTR_SET(v->inst.lodDist, f32, k_bomb_large_lod_dists);
        } else {
            F5_PTR_SET(v->inst.lodDist, f32, k_bomb_small_lod_dists);
        }

        v->body = *F5_PTR_GET(p->frame, ObjBody);
        v->body.vel.x = v->body.frame.fwd.x * p->speed;
        v->body.vel.y = v->body.frame.fwd.y * p->speed;
        v->body.vel.z = v->body.frame.fwd.z * p->speed;
        v->size.x = p->size[0];
        v->size.y = p->size[1];
        v->size.z = p->size[2];
        F5_PTR_SET(obj->frame, ObjFrame, &v->body.frame);

        ahead = sqrtf(F5_PTR_GET(v->inst.def, ModelDef)->radiusSq) * v->size.z;
        v->body.frame.pos.x = (F5_PTR_GET(p->frame, ObjBody)->frame.pos.x + v->body.frame.fwd.x * ahead) + v->body.vel.x / 30.0f;
        v->body.frame.pos.y = (F5_PTR_GET(p->frame, ObjBody)->frame.pos.y + v->body.frame.fwd.y * ahead) + v->body.vel.y / 30.0f;
        v->body.frame.pos.z = (F5_PTR_GET(p->frame, ObjBody)->frame.pos.z + v->body.frame.fwd.z * ahead) + v->body.vel.z / 30.0f;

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
            actor_list_add(g_ObjListShotsB[0], obj);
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
                F5_PTR_SET(lp.palette, void, F5_PTR_GET(g_weapon_lights_pal, void));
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
                F5_PTR_SET(m.pos, Vec3, &hit.pos);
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
            Vec3 impactVec;
            impactVec.x = v->body.frame.pos.x - v->body.vel.x * *dtp;
            impactVec.y = v->body.frame.pos.y - v->body.vel.y * *dtp;
            impactVec.z = v->body.frame.pos.z - v->body.vel.z * *dtp;
            waterImpact = weapon_impact_fx_spawn(&impactVec, &v->body.frame.fwd, v->ownerId, 0);
        sound:
            impactVec.x = 0.0f;
            impactVec.y = 0.0f;
            impactVec.z = 0.0f;
            if (!waterImpact) {
                sndAddEmitter(NULL, &v->body.frame.pos, &impactVec, 24.0f, 0.5f, 0, 0xB, 0x78, 0x1E);
            } else {
                sndAddEmitter(NULL, &v->body.frame.pos, &impactVec, 18.0f, 0.5f, 0, 0x73, 0x78, 0x1E);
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
        Model_Draw(F5_PTR_LOAD(data, void), &v->inst, &v->body.frame, 1.0f);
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

void Bomb_DamageArea(BombSplashVars *bomb, u16 direct_hit_id) {
    ObjListIter it;
    BombSplashMsg msg;
    Vec3f delta;
    u16 id;
    msg.sourceId = 0xFFFF;
    msg.shooterId = 0xFFFF;
    msg.weaponType = 9;
    msg.hitPos = 0;
    id = actor_list_iter_begin(g_ObjListSolid, &it);
    while (id != 0xFFFF) {
        if (id != direct_hit_id) {
            void *inst = F5_PTR_GET(((BombTargetObj *)Obj_Get(id))->inst, void);
            if (inst != NULL) {
                f32 r, d2;
                coll_model_world_center_get(inst, &delta);
                delta.x -= bomb->pos.x;
                delta.y -= bomb->pos.y;
                delta.z -= bomb->pos.z;
                r = bomb->radius;
                d2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                if (d2 <= r * r) {
                    msg.dmg = (u32)((f32)bomb->damage * sqrtf((r - sqrtf(d2)) / r));
                    actor_send_msg(id, 5, &msg);
                }
            }
        }
        id = List_Next(&it);
    }
}

s32 bomb_actor_handler(BombGameObj *obj, u16 msg_id, void *msg_data) {
    HitResult hit;
    Vec3f deltaVec;
    BombRay ray;
    union {
        RayIter iter;
        DamageMsg dmg;
    } msg;
    BombVars *bv = F5_PTR_GET(obj->vars, BombVars);

    switch (msg_id) {
        case MSG_CREATE: {
            BombCreateParams *p = (BombCreateParams *)msg_data;
            bv = heap_alloc(sizeof(BombVars), 0);
            F5_PTR_SET(obj->vars, BombVars, bv);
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
            bv->vel = F5_PTR_GET(p->src, SpawnSrc)->vel;
            bv->scale = p->scale;
            bv->pos.x = F5_PTR_GET(p->src, SpawnSrc)->pos.x + bv->vel.x / 30.0f;
            bv->pos.y = F5_PTR_GET(p->src, SpawnSrc)->pos.y + bv->vel.y / 30.0f;
            bv->pos.z = F5_PTR_GET(p->src, SpawnSrc)->pos.z + bv->vel.z / 30.0f;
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
            actor_list_add(g_ObjListShotsB[0], obj);
            return 1;
        }

        case MSG_DESTROY:
            if (bv->hit != 0) {
                mem_fill_byte_fast(&deltaVec, 0, sizeof(Vec3f));
                ground_shockwave_spawn(&bv->pos, 1.0f);
                if (bv->weaponType == 8) {
                    sndAddEmitter(0, &bv->pos, &deltaVec, 24.0f, 0.4f, 0, 0x20, 0x78, 0x50);
                } else {
                    sndAddEmitter(0, &bv->pos, &deltaVec, 24.0f, 0.4f, 0, 0x6D, 0x78, 0x50);
                }
            }
            return 1;

        case MSG_UPDATE: {
            f32 dt = *(f32 *)msg_data;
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
            deltaVec.x = bv->trailPos[0].x - bv->pos.x;
            deltaVec.y = bv->trailPos[0].y - bv->pos.y;
            deltaVec.z = bv->trailPos[0].z - bv->pos.z;
            bv->trailPos[0].x = bv->pos.x + deltaVec.x * 0.1f;
            bv->trailPos[0].y = bv->pos.y + deltaVec.y * 0.1f;
            bv->trailPos[0].z = bv->pos.z + deltaVec.z * 0.1f;
            deltaVec.x = bv->trailPos[1].x - bv->trailPos[0].x;
            deltaVec.y = bv->trailPos[1].y - bv->trailPos[0].y;
            deltaVec.z = bv->trailPos[1].z - bv->trailPos[0].z;
            bv->trailPos[1].x = bv->trailPos[0].x + deltaVec.x * 0.1f;
            bv->trailPos[1].y = bv->trailPos[0].y + deltaVec.y * 0.1f;
            bv->trailPos[1].z = bv->trailPos[0].z + deltaVec.z * 0.1f;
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
            dt2 = *(f32 *)msg_data;
            bestId = 0xFFFF;
            { u16 grp = g_ObjListSolid;
            bestT = 2.0f;
            msg.iter.delta.x = ray.vel.x * dt2;
            msg.iter.delta.y = ray.vel.y * dt2;
            msg.iter.delta.z = ray.vel.z * dt2;
            curId = actor_list_iter_begin(grp, &msg.iter); }
            pHit = &hit;
            if (curId != 0xFFFF) {
                do {
                    if (skipId == 0xFFFF || skipId != curId) {
                        void *col = F5_PTR_GET(((BombColliderObj *)Obj_Get(curId))->collider, void);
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
                    g_MissionStats.hitCount++;
                }
                msg.dmg.srcId = obj->id;
                msg.dmg.ownerId = bv->owner;
                msg.dmg.weaponType = bv->weaponType;
                msg.dmg.damage = bv->damage;
                F5_PTR_SET(msg.dmg.hit, HitResult, &hit);
                actor_send_msg(curId, 5, &msg.dmg);
                bv->hit = 1;
                goto explode;
            }

            groundY = World_GetHeight(bv->pos.x, bv->pos.z, g_HeightCache, NULL);
            if (groundY <= bv->pos.y) {
                bv->pos.y = groundY;
                if (World_GetSurfaceType(bv->pos.x, bv->pos.z, g_HeightCache) == 1) {
                    water_splash_spawn(&bv->pos, 0.6f, 1.2f, 1.0f, 2.0f, 0.5f);
                }
            explode:
                if (bv->blastRadius > 0.0f) {
                    Bomb_DamageArea(bv, curId);
                }
                bv->hit = 1;
                actor_destroy(obj->id);
                return 1;
            }
            return 1;
        }

        case MSG_DRAW: {
            DrawCtx *ctx = (DrawCtx *)msg_data;
            if (frustum_sphere_test(F5_PTR_GET(ctx->view, void), NULL, &bv->pos, 0.5f, NULL)) {
                HalSprite *head;
                s32 i;
                bv->spr.pos[0] = (s16)(s32)((bv->pos.x - ctx->camPos.x) * 256.0f);
                bv->spr.pos[1] = (s16)(s32)((bv->pos.y - ctx->camPos.y) * 256.0f);
                bv->spr.pos[2] = (s16)(s32)((bv->pos.z - ctx->camPos.z) * 256.0f);
                F5_PTR_SET(bv->spr.next, HalSprite, F5_PTR_GET(F5_PTR_GET(ctx->drawLists, DrawList)->spriteList, HalSprite));
                if (F5_PTR_GET(bv->spr.next, HalSprite) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(bv->spr.next, HalSprite)->prev, HalSprite, &bv->spr);
                }
                F5_PTR_SET(bv->spr.prev, HalSprite, NULL);
                F5_PTR_SET(F5_PTR_GET(ctx->drawLists, DrawList)->spriteList, HalSprite, &bv->spr);

                for (i = 0; i < 2; i++) {
                    bv->trailSpr[i].pos[0] = (s16)(s32)((bv->trailPos[i].x - ctx->camPos.x) * 256.0f);
                    bv->trailSpr[i].pos[1] = (s16)(s32)((bv->trailPos[i].y - ctx->camPos.y) * 256.0f);
                    bv->trailSpr[i].pos[2] = (s16)(s32)((bv->trailPos[i].z - ctx->camPos.z) * 256.0f);
                    head = F5_PTR_GET(F5_PTR_GET(ctx->drawLists, DrawList)->spriteList, HalSprite);
                    F5_PTR_SET(bv->trailSpr[i].next, HalSprite, head);
                    if (head != NULL) {
                        F5_PTR_SET(head->prev, HalSprite, &bv->trailSpr[i]);
                    }
                    F5_PTR_SET(bv->trailSpr[i].prev, HalSprite, NULL);
                    F5_PTR_SET(F5_PTR_GET(ctx->drawLists, DrawList)->spriteList, HalSprite, &bv->trailSpr[i]);
                }
            }
            return 1;
        }

        case MSG_MODIFY_SHOT: {
            SetPropMsg *m = (SetPropMsg *)msg_data;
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
            ((TypeQueryMsg *)msg_data)->type = 0x1005;
            break;

        default:
            break;
    }
    return 1;
}
