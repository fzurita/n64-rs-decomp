/* Merged Pure-C TU: ovl0/math/ai_targeting (49 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

typedef enum AiGunSlot {
    AIGUN_PRIMARY   = 0,
    AIGUN_SECONDARY = 1
} AiGunSlot;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
} Frame18;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} Body30;
typedef struct {
    u8 pad0[0x06];
    u16 objId;
    u8 pad8[0x08];
    Vec3 pos;
    Vec3 euler;
    u8 pad28[0x2C];
    s32 savedHealth;
} LevelActor;
typedef struct {
    f32 cosLimit;
    f32 range;
    f32 playerCosLimit;
    f32 playerRange;
    f32 timer;
    F5_PTR_CELL(char) actorName;
    s8 mode1;
    s8 mode2;
    u16 id;
    u16 group;
    u16 node;
    u8 active;
    u8 enabled;
    u8 idleOnly;
    u8 playerLock;
} AiTarget;
typedef s32 (*AiGunCallback)(void *, s8);
typedef struct {
    f32 period;
    f32 pause;
    f32 variance;
    f32 timer;
    f32 delay;
    f32 damageScale;
    F5_FPTR_CELL(AiGunCallback) callback;
    s16 shots;
    s16 shot;
    f32 fireRange;
    s16 rangeX100;
    s16 projSpeedX100;
    u8 burst;
    s8 blocked;
    s8 cone;
    u8 armed;
} AiGun;
typedef struct {
    u8 pad0[0x114];
    AiTarget target;
    AiGun guns[2];
    union {
        s32 value;
        F5_PTR_CELL(s32) table;
    } health;
    s32 maxHealth;
    u16 myId;
    s16 side;
    F5_PTR_CELL(s32) aliveCount;
    F5_PTR_CELL(s32) deadCount;
    u8 despawnFlag;
    u8 applyFlags;
    u8 noRespawn;
    u8 isClone;
} AiRec;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(Body30) frame;
    F5_PTR_CELL(void) inst;
    F5_PTR_CELL(AiRec) ai;
    union {
        u16 flags;
        struct {
#ifdef PC_PORT
            /* N64 is big-endian so the low byte of u16 flags sits at +1; on
             * little-endian PC_PORT swap field order so bytes.lo reads byte 0. */
            u8 lo;
            u8 hi;
#else
            u8 hi;
            u8 lo;
#endif
        } bytes;
    } f;
} GameObj;
typedef struct {
    s32 a, b;
} ObjListIter;
typedef struct {
    Vec3 pos;
    Vec3 normal;
    f32 frac;
    f32 dist;
    u8 pad20[8];
} WorldHit;
typedef struct {
    s16 count;
    u16 ids[8];
    u16 pad12;
    f32 range;
    s16 done;
    u16 pad1A;
    f32 curHit;
    f32 dists[8];
    s32 iter[2];
    Vec3 rayDir;
    Vec3 rayPos;
} AiRayQuery;
typedef struct {
    Vec3 pos;
    Vec3 dir;
    f32 coneDeg;
    f32 maxRange;
    f32 minRange;
    F5_PTR_CELL(u8) lists;
    u16 ignoreId;
    u8 skipFlag100;
    u8 pad2B;
    u16 ids[32];
} AiConeQuery;
typedef struct {
    u8 listIdx;
    u8 sphere;
} AiProbeList;
typedef struct { s32 a, b, c, d, e, f; } Params6;
typedef struct { u8 active; u8 pad[7]; s32 view; u8 pad2[0x138]; } Viewport144;
typedef struct {
    s16 kind;
    u8 pad2[0x16];
    f32 homingTime;
    s8 homingMode;
    u8 pad1D[3];
} MsgFire;
typedef struct { u8 pad[0xC]; u16 kills; } MissionStats;

extern s32 g_AiPlayerPickChance[];
extern s32 g_AiPlayerFirstChance[];
extern s32 g_Difficulty;
extern u16 g_ObjListIds[];
extern s32 g_HeightCache;
extern u16 g_ObjListSolid;
extern AiProbeList g_AiProbeLists[];
extern Viewport144 g_Viewports[];
extern f32 g_AiWobblePitch;
extern f32 g_AiWobbleRoll;
extern MissionStats g_MissionStats;

extern u16 actor_list_add(u16, GameObj *);
extern LevelActor *Actor_Find(char *);
extern u16 Player_GetObjId(s32);
extern f32 __cosf(f32);
extern void c_memcpy(void *, void *, s32);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
extern f32 World_GetHeightEx(f32, f32, void *, void *);
extern f32 coll_ray_vs_model_sphere_t(void *, Vec3 *, Vec3 *);
extern void Map_AllocNode(LevelActor *, Vec3 *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Frame_GetEuler(Vec3 *, Vec3 *);
extern u8 frustum_sphere_test(void *, void *, void *, f32, f32 *);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern u16 weapon_fire_projectile(s32, u16, void *, void *, u8, f32, f32);
extern s32 actor_send_msg(u16, u32, void *);
s32 actor_get_faction(u16 objId);
void ai_predict_target_pos(Body30 *shooter, Body30 *target, f32 projSpeed, Vec3 *outPos);

extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern s32 World_LineOfSight(Vec3 *, Vec3 *, void *, WorldHit *);
extern s32 coll_ray_vs_model(void *, Vec3 *, Vec3 *, WorldHit *);
extern u16 List_Next(void *);
extern GameObj *Obj_Get(u16);
extern void *Obj_GetFrame(u16);
extern s16 Rand_Next(void);
extern u16 actor_list_iter_begin(u16, void *);
extern void actor_list_remove(u16, void *);
extern void coll_model_world_center_get(void *, void *);
extern f32 hal_VecNormalize(Vec3 *);
extern f32 three_component_dot_product(void *, void *);
extern f32 vec3_length(void *);

static inline void ai_target_link_clear(AiTarget *t) {
    if (t->active == 1 && t->id != 0xFFFF) {
        if (actor_list_iter_begin(t->group, NULL) != 0xFFFF) {
            actor_list_remove(t->node, Obj_Get(t->node));
        }
        t->id = 0xFFFF;
        t->node = 0xFFFF;
        t->active = 0;
    }
}

static inline u8 ai_target_link_set(AiTarget *t, u16 id) {
    if (id != 0xFFFF) {
        t->node = actor_list_add(t->group, Obj_Get(id));
        if (t->node != 0xFFFF) {
            t->id = id;
            t->active = 1;
            return 1;
        }
        t->id = 0xFFFF;
        t->active = 0;
    }
    return 0;
}

static inline u8 ai_target_in_range_ex(ObjFrame *f, f32 range, f32 cosLimit, ObjFrame *tf, f32 *outDist) {
    Vec3 d;
    d.x = tf->pos.x - f->pos.x;
    d.y = tf->pos.y - f->pos.y;
    d.z = tf->pos.z - f->pos.z;
    if (d.x * d.x + d.z * d.z > range * range) {
        return 0;
    }
    if (three_component_dot_product(&f->fwd, &d) / (vec3_length(&f->fwd) * vec3_length(&d)) < cosLimit) {
        return 0;
    }
    *outDist = vec3_length(&d);
    return 1;
}

s32 ai_acquire_target(AiRec *ai, s32 mode1, s32 mode2, f32 dt) {
    AiTarget *t = &ai->target;
    ObjListIter it;
    u16 lists[8];
    s32 count;
    u8 noPlayerRoll;
    u8 idleOnly;
    u16 best;
    f32 bestDist;
    f32 dist;
    s32 i;

    if (t->enabled != 0) {
        t->timer -= dt;
        if (!(t->timer > 0.0f)) {
        t->timer = 1.0f;
    if (F5_PTR_GET(t->actorName, char) != NULL) {
        LevelActor *a = Actor_Find(F5_PTR_GET(t->actorName, char));
        if (a != NULL && a->objId != 0xFFFF && !(Obj_Get(a->objId)->f.flags & 0x10)) {
            ai_target_link_clear(t);
            if (ai_target_link_set(t, a->objId) == 1) {
                return 1;
            }
        }
    }

    if (t->mode1 != 6) {
        mode1 = t->mode1;
    }
    if (t->mode2 != 6) {
        mode2 = t->mode2;
    }

    retry:
        do { count = 1; } while (0);
        noPlayerRoll = 0;
        idleOnly = 0;
        switch (mode1) {
        case AITARGET_IDLE_PLAYER:
            idleOnly = 1;
        case AITARGET_PLAYER:
            lists[0] = 1;
            noPlayerRoll = 1;
            break;
        case AITARGET_IDLE_GROUND:
            noPlayerRoll = 1;
            idleOnly = 1;
        case AITARGET_GROUND:
            if (ai->side == 1) {
                lists[0] = 9;
            } else {
                lists[0] = 7;
            }
            break;
        case AITARGET_IDLE_AIR:
            noPlayerRoll = 1;
            idleOnly = 1;
        case AITARGET_AIR:
            if (ai->side == 1) {
                lists[0] = 0;
            } else {
                lists[0] = 5;
            }
            break;
        case AITARGET_IDLE_BUILDING:
            noPlayerRoll = 1;
            idleOnly = 1;
        case AITARGET_BUILDING:
            if (ai->side == 1) {
                lists[0] = 8;
            } else {
                lists[0] = 6;
            }
            break;
        case AITARGET_MARKED:
            if (ai->side == 1) {
                lists[0] = 12;
            } else {
                lists[0] = 13;
            }
            break;
        case AITARGET_ANY:
            count = 4;
            if (ai->side == 1) {
                lists[0] = 12;
                lists[1] = 0;
                lists[2] = 9;
                lists[3] = 8;
            } else {
                lists[0] = 13;
                lists[1] = 5;
                lists[2] = 7;
                lists[3] = 6;
            }
            break;
        case AITARGET_NONE:
            ai_target_link_clear(t);
            return 0;
        }

        best = 0xFFFF;
        bestDist = 0.0f;
        for (i = 0; i < count; i++) {
            u16 id = actor_list_iter_begin(g_ObjListIds[lists[i]], &it);
            while (id != 0xFFFF && !(Obj_Get(id)->f.flags & 0x10)) {
                if (!idleOnly || actor_get_faction(id) == 0) {
                    ObjFrame *f = Obj_GetFrame(ai->myId);
                    ObjFrame *tf = Obj_GetFrame(id);
                    if (ai_target_in_range_ex(f, t->range, t->cosLimit, tf, &dist) == 1) {
                        if (best == 0xFFFF || dist < bestDist) {
                            bestDist = dist;
                            best = id;
                        }
                    }
                }
                id = List_Next(&it);
            }
        }
        if (best == 0xFFFF && mode2 != 6) {
            mode1 = mode2;
            mode2 = 6;
            goto retry;
        }

    if (!noPlayerRoll && ai->side == 1) {
        s32 playerFirst = 0;
        s32 roll = 0;
        f32 range, cosLimit;
        if (best == 0xFFFF || ((s16)Rand_Next()) % 100 < g_AiPlayerPickChance[g_Difficulty]) {
            roll = 1;
        }
        if (((s16)Rand_Next()) % 100 < g_AiPlayerFirstChance[g_Difficulty]) {
            roll = 1;
            range = t->playerRange;
            cosLimit = t->playerCosLimit;
            playerFirst = 1;
        } else {
            range = t->range;
            cosLimit = t->cosLimit;
        }
        if (roll == 1) {
            u16 id = actor_list_iter_begin(g_ObjListIds[1], &it);
            while (id != 0xFFFF && !(Obj_Get(id)->f.flags & 0x10)) {
                ObjFrame *f = Obj_GetFrame(ai->myId);
                ObjFrame *tf = Obj_GetFrame(id);
                if (ai_target_in_range_ex(f, range, cosLimit, tf, &dist) == 1) {
                    if (playerFirst == 1) {
                        playerFirst = 0;
                        best = 0xFFFF;
                    }
                    if (best == 0xFFFF || dist < bestDist) {
                        bestDist = dist;
                        best = id;
                        idleOnly = 1;
                    }
                }
                id = List_Next(&it);
            }
        }
    }

    if (best == Player_GetObjId(0) || t->playerLock == 1) {
        t->playerLock = (t->playerLock == 0);
        t->timer = 5.0f;
    }
    t->idleOnly = idleOnly;
    ai_target_link_clear(t);
    if (best == 0xFFFF) {
        return 0;
    }
    return ai_target_link_set(t, best);
        }
    }
    return 0;
}

s32 ai_has_valid_target(AiRec *ai) {
    AiTarget *t = &ai->target;
    if (t->enabled == 0) return 0;
    if (t->active == 0) return 0;
    {
        s32 inv = 0xFFFF;
        if (t->group == 0xFFFF) return 0;
        if (t->node == inv) return 0;
        if (t->id == inv) return 0;
        {
            u16 id = actor_list_iter_begin(t->group, 0);
            if (id != inv && (Obj_Get(id)->f.flags & 0x10) == 0) {
                return 1;
            }
        }
        if (t->active == 1 && t->id != inv) {
            if (actor_list_iter_begin(t->group, 0) != inv) {
                actor_list_remove(t->node, Obj_Get(t->node));
            }
            t->id = inv;
            t->node = inv;
            t->active = 0;
        }
    }
    return 0;
}

s32 ai_is_target_in_alt_cone(AiRec *ai) {
    AiTarget *t = &ai->target;
    if (t->enabled == 0) {
        return 0;
    }
    if (t->active == 0) {
        return 0;
    }
    if (t->group == 0xFFFF || t->node == 0xFFFF || t->id == 0xFFFF) {
        return 0;
    }
    {
        u16 id = actor_list_iter_begin(t->group, 0);
        if (id == 0xFFFF || (Obj_Get(id)->f.flags & 0x10)) {
            if (t->active == 1 && t->id != 0xFFFF) {
                if (actor_list_iter_begin(t->group, 0) != 0xFFFF) {
                    actor_list_remove(t->node, Obj_Get(t->node));
                }
                t->id = 0xFFFF;
                t->node = 0xFFFF;
                t->active = 0;
            }
            return 0;
        }
        {
            Frame18 *me = Obj_GetFrame(ai->myId);
            Frame18 *them = Obj_GetFrame(id);
            Vec3 d;
            f32 dist2, dot, cosVal;
            f32 range = t->playerRange;
            f32 cosLim = t->playerCosLimit;
            d.x = them->pos.x - me->pos.x;
            d.y = them->pos.y - me->pos.y;
            d.z = them->pos.z - me->pos.z;
            dist2 = d.x * d.x + d.z * d.z;
            if (dist2 > range * range) {
                return 0;
            }
            dot = three_component_dot_product(&me->fwd, &d);
            cosVal = dot / (vec3_length(&me->fwd) * vec3_length(&d));
            if (dist2 < 1.0f && cosVal >= 0.0f) {
                return 1;
            }
            if (!(cosVal < cosLim)) {
                return 1;
            }
        }
    }
    return 0;
}

static inline u8 ai_target_in_range_xz(Frame18 *myFrame, f32 radius, f32 cosLimit, Frame18 *tgtFrame) {
    Vec3 d;
    f32 dist2;
    f32 dot;
    f32 len;
    f32 cosA;

    d.x = tgtFrame->pos.x - myFrame->pos.x;
    d.y = tgtFrame->pos.y - myFrame->pos.y;
    d.z = tgtFrame->pos.z - myFrame->pos.z;
    dist2 = d.x * d.x + d.z * d.z;
    if (radius * radius < dist2) {
        return 0;
    }
    dot = three_component_dot_product(&myFrame->fwd, &d);
    len = vec3_length(&myFrame->fwd);
    cosA = dot / (len * vec3_length(&d));
    if (dist2 < 1.0f && cosA >= 0.0f) {
        return 1;
    }
    if (cosA < cosLimit) {
        return 0;
    }
    return 1;
}

s32 ai_is_target_in_cone(AiRec *ai) {
    AiTarget *t = &ai->target;
    u16 id;

    if (t->enabled == 0 || t->active == 0 || t->group == 0xFFFF || t->node == 0xFFFF || t->id == 0xFFFF) {
        return 0;
    }
    id = actor_list_iter_begin(t->group, 0);
    if (id == 0xFFFF || (Obj_Get(id)->f.flags & 0x10) != 0) {
        if (t->active == 1 && t->id != 0xFFFF) {
            if (actor_list_iter_begin(t->group, 0) != 0xFFFF) {
                actor_list_remove(t->node, Obj_Get(t->node));
            }
            t->id = 0xFFFF;
            t->node = 0xFFFF;
            t->active = 0;
        }
        return 0;
    }
    {
        Frame18 *myFrame = Obj_GetFrame(ai->myId);
        Frame18 *tgtFrame = Obj_GetFrame(id);

        return ai_target_in_range_xz(myFrame, t->range, t->cosLimit, tgtFrame) == 1 ? 1 : 0;
    }
}

s32 Ai_TargetInCone(AiRec *ai, f32 range, f32 coneDeg) {
    AiTarget *t = &ai->target;
    u16 id;

    if (t->enabled == 0 || t->active == 0 || t->group == 0xFFFF || t->node == 0xFFFF || t->id == 0xFFFF) {
        return 0;
    }
    id = actor_list_iter_begin(t->group, 0);
    if (id == 0xFFFF || (Obj_Get(id)->f.flags & 0x10) != 0) {
        if (t->active == 1 && t->id != 0xFFFF) {
            if (actor_list_iter_begin(t->group, 0) != 0xFFFF) {
                actor_list_remove(t->node, Obj_Get(t->node));
            }
            t->id = 0xFFFF;
            t->node = 0xFFFF;
            t->active = 0;
        }
        return 0;
    }
    return ai_target_in_range_xz(Obj_GetFrame(ai->myId), range * 0.25f, __cosf(coneDeg * 0.017453292f), Obj_GetFrame(id)) == 1 ? 1 : 0;
}

void ai_weapon_burst_update(AiRec *ai, AiGun *gun, f32 dt, f32 unused) {
    if (F5_FPTR_GET(gun->callback, AiGunCallback) != NULL && ((gun->timer -= dt) <= 0.0f || gun->delay > 0.0f)) {
        if (gun->delay > 0.0f) {
            gun->delay -= dt;
            if (gun->delay <= 0.0f && gun->armed != 0) {
                gun->delay = 0.0f;
                gun->burst++;
                if (F5_FPTR_GET(gun->callback, AiGunCallback)(Obj_Get(ai->myId), (s8)gun->burst) != 0) {
                    F5_FPTR_SET(gun->callback, AiGunCallback, NULL);
                }
            }
        } else if (gun->armed != 0) {
            gun->delay = 0.0f;
            gun->burst = 0;
            if (F5_FPTR_GET(gun->callback, AiGunCallback)(Obj_Get(ai->myId), 0) != 0) {
                F5_FPTR_SET(gun->callback, AiGunCallback, NULL);
            }
            gun->shot++;
            if (gun->shot >= gun->shots) {
                if (gun->pause != 0.0f) {
                    gun->armed = 0;
                    gun->timer = gun->pause;
                    return;
                }
                gun->shot = 0;
            }
            gun->timer = gun->period / (f32)gun->shots;
            if (gun->variance != 0.0f) {
                gun->timer = (f32)((f64)gun->timer + fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / gun->variance))));
            }
        } else {
            gun->timer = 0.0f;
            gun->armed = 1;
            gun->shot = 0;
            gun->delay = 0.0f;
            gun->burst = 0;
        }
    }
}

static inline f32 calc_ang(Body30 *body, Vec3 *target, Vec3 *outAxis) {
    Vec3 diff;
    Vec3 axis;
    f32 dot, len, ang;
    diff.x = target->x - body->pos.x;
    diff.y = target->y - body->pos.y;
    diff.z = target->z - body->pos.z;
    dot = three_component_dot_product(&body->fwd, &diff);
    len = vec3_length(&body->fwd);
    ang = math_acos_via_asin_complement(dot / (len * vec3_length(&diff))) * 57.29578f;
    hal_VecCross(&axis, &body->fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        hal_VecNormalize(&axis);
    }
    *outAxis = axis;
    return ang;
}

static inline Body30 *get_target_frame(AiRec *ai, Body30 *buf) {
    GameObj *obj = Obj_Get(actor_list_iter_begin(ai->target.group, 0));
    if (F5_PTR_GET(obj->inst, void) == NULL) {
        return F5_PTR_GET(obj->frame, Body30);
    }
    c_memcpy(buf, F5_PTR_GET(obj->frame, Body30), 0x30);
    coll_model_world_center_get(F5_PTR_GET(obj->inst, void), buf);
    return buf;
}

void ai_turn_toward_lead_target(AiRec *ai, Body30 *body, f32 projSpeed, f32 maxTurnDeg) {

    Body30 tmpBody;
    Vec3 target;
    Body30 *src;
    f32 ang;
    src = get_target_frame(ai, &tmpBody);
    ai_predict_target_pos(body, src, projSpeed, &target);
    tmpBody.pos = target;
    ang = calc_ang(body, &tmpBody.pos, &target);
    if (__builtin_fabs((f64)ang) > (f64)0.1f) {
        Quat rot;
        if (ang > maxTurnDeg) {
            ang = maxTurnDeg;
        } else if (ang < -maxTurnDeg) {
            ang = -maxTurnDeg;
        }
        drive_trig_pair_step(&rot, &target, ang);
        quat_rotate_vector(&rot, &body->fwd, &body->fwd);
        quat_rotate_vector(&rot, &body->up, &body->up);
    }
}

static inline void swap_targets(f32 *keys, u16 *ids, s32 i, s32 j) {
    f32 tf;
    u16 tu;

    tf = keys[i];
    keys[i] = keys[j];
    keys[j] = tf;
    tu = ids[i];
    ids[i] = ids[j];
    ids[j] = tu;
}

void quicksort_f32_s32_pairs(f32 *keys, u16 *ids, s32 lo, s32 hi) {
    s32 last;
    s32 i;

    if (lo >= hi) {
        return;
    }
    swap_targets(keys, ids, lo, (lo + hi) / 2);
    last = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (keys[i] < keys[lo]) {
            swap_targets(keys, ids, ++last, i);
        }
    }
    swap_targets(keys, ids, lo, last);
    quicksort_f32_s32_pairs(keys, ids, lo, last - 1);
    quicksort_f32_s32_pairs(keys, ids, last + 1, hi);
}

s32 spatial_raycast_entity_list(Frame18 *frame, u16 listId, AiRayQuery *query) {
    WorldHit hit;
    s32 id;
    u16 cur;

    query->done = 0;
    query->rayPos = frame->pos;
    query->curHit = 0.0f;
    query->count = 0;
    query->rayDir.x = frame->fwd.x * query->range;
    query->rayDir.y = frame->fwd.y * query->range;
    query->rayDir.z = frame->fwd.z * query->range;
    if (World_LineOfSight(&query->rayPos, &query->rayDir, &g_HeightCache, &hit) != 0) {
        query->rayDir.x = hit.pos.x - query->rayPos.x;
        query->rayDir.y = hit.pos.y - query->rayPos.y;
        query->rayDir.z = hit.pos.z - query->rayPos.z;
        query->range = hit.dist;
    }

    cur = actor_list_iter_begin(listId, query->iter);
    while (cur != 0xFFFF) {
        if (coll_ray_vs_model(F5_PTR_GET(Obj_Get(cur)->inst, void), &query->rayPos, &query->rayDir, &hit) != 0) {
            query->curHit = hit.frac;
            id = cur;
            goto loop_start;
        }
        cur = List_Next(query->iter);
    }
    query->done = 1;
    id = 0xFFFF;

loop_start:
    while (query->count < 8 && id != 0xFFFF) {
        query->dists[query->count] = query->curHit;
        query->ids[query->count] = id;
        query->count++;

        if (query->done == 0) {
            cur = List_Next(query->iter);
            while (cur != 0xFFFF) {
                if (coll_ray_vs_model(F5_PTR_GET(Obj_Get(cur)->inst, void), &query->rayPos, &query->rayDir, &hit) != 0) {
                    query->curHit = hit.frac;
                    id = cur;
                    goto next_iter;
                }
                cur = List_Next(query->iter);
            }
            query->done = 1;
        }
        do { do { do { do { do { do { do { id = 0xFFFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
next_iter:
        ;
    }

    if (query->count > 2) {
        quicksort_f32_s32_pairs(query->dists, query->ids, 0, query->count - 1);
    } else if (query->count == 2 && query->dists[0] > query->dists[1]) {
        f32 d = query->dists[0];
        u16 t = query->ids[0];
        query->dists[0] = query->dists[1];
        query->dists[1] = d;
        query->ids[0] = query->ids[1];
        query->ids[1] = t;
    }
    return query->count;
}

s32 spatial_cone_query_entities(AiConeQuery *q) {
    s32 it[2];
    Vec3 d;
    f32 keys[32];
    s32 n;
    f32 cosLimit;
    s32 i;

    n = 0;
    cosLimit = __cosf(q->coneDeg * 0.017453292f);
    q->ids[0] = 0xFFFF;
    for (i = 0; F5_PTR_GET(q->lists, u8)[i] != 0xFF; i++) {
        u16 id;
        for (id = actor_list_iter_begin(g_ObjListIds[F5_PTR_GET(q->lists, u8)[i]], it); id != 0xFFFF; id = List_Next(it)) {
            GameObj *obj;
            Vec3 *p;
            f32 d2;
            f32 dot;
            f32 c;

            if (id == q->ignoreId) {
                continue;
            }
            obj = Obj_Get(id);
            if (q->skipFlag100 != 0 && (obj->f.flags & 0x100) != 0) {
                continue;
            }
            if (F5_PTR_GET(obj->inst, void) != NULL) {
                coll_model_world_center_get(F5_PTR_GET(obj->inst, void), &d);
                p = &d;
            } else if (F5_PTR_GET(obj->frame, Body30) != NULL) {
                p = &F5_PTR_GET(obj->frame, Body30)->pos;
            } else {
                continue;
            }
            d.x = p->x - q->pos.x;
            d.y = p->y - q->pos.y;
            d.z = p->z - q->pos.z;
            d2 = d.x * d.x + d.y * d.y + d.z * d.z;
            if (d2 <= q->maxRange * q->maxRange && d2 >= q->minRange * q->minRange) {
                dot = three_component_dot_product(&q->dir, &d);
                c = dot / vec3_length(&d);
                if (c >= cosLimit) {
                    q->ids[n] = id;
                    keys[n] = (1.0f - c) * 100.0f + sqrtf(d2);
                    n++;
                    if (n == 32) {
                        goto sort;
                    }
                }
            }
        }
    }
sort:
    if (n > 2) {
        quicksort_f32_s32_pairs(keys, q->ids, 0, n - 1);
    } else if (n == 2 && keys[0] > keys[1]) {
        f32 k = keys[0];
        u16 id = q->ids[0];
        keys[0] = keys[1];
        q->ids[0] = q->ids[1];
        keys[1] = k;
        q->ids[1] = id;
    }
    return n;
}

static inline s32 ai_obj_get_side(u16 id) {
    GameObj *obj = Obj_Get(id);
    if (F5_PTR_GET(obj->ai, AiRec) != NULL) {
        return F5_PTR_GET(obj->ai, AiRec)->side;
    }
    return 3 - (obj->f.bytes.lo >> 6);
}

s32 ai_check_line_of_fire(AiRec *ai, void *frame, AiGun *gunOrSlot, f32 *outHitDist) {
    AiRayQuery q;
    f32 maxRange;
    s8 hitTerrain;
    s32 n;
    s32 i;
    s32 rawRange;

#ifdef PC_PORT
    /* Avoid truncating 64-bit AiGun* pointers to s32 on LP64 hosts. */
    switch ((unsigned long long)gunOrSlot) {
#else
    switch ((s32)gunOrSlot) {
#endif
    case AIGUN_PRIMARY:
        maxRange = (f32)ai->guns[0].rangeX100 / 100.0f;
        break;
    case AIGUN_SECONDARY:
        maxRange = (f32)ai->guns[1].rangeX100 / 100.0f;
        break;
    default:
        maxRange = (f32)gunOrSlot->rangeX100 / 100.0f;
        break;
    }
    hitTerrain = 0;
    q.range = maxRange;
    n = spatial_raycast_entity_list(frame, g_ObjListSolid, &q);
    if (q.range != maxRange) {
        hitTerrain = 1;
        if (outHitDist != NULL) {
            *outHitDist = q.range;
        }
    } else if (outHitDist != NULL) {
        *outHitDist = 0.0f;
    }
#ifdef PC_PORT
    switch ((unsigned long long)gunOrSlot) {
#else
    switch ((s32)gunOrSlot) {
#endif
    case AIGUN_PRIMARY:
        ai->guns[0].blocked = hitTerrain;
        ai->guns[0].fireRange = q.range;
        break;
    case AIGUN_SECONDARY:
        ai->guns[1].blocked = hitTerrain;
        ai->guns[1].fireRange = q.range;
        break;
    default:
        gunOrSlot->blocked = hitTerrain;
        gunOrSlot->fireRange = q.range;
        break;
    }
    if (n == 0) {
        return 1;
    }
    {
        if (ai->side == 1) {
            if (ai->target.idleOnly == 0) {
                for (i = 0; i < n; i++) {
                    if (q.ids[i] == ai->myId) {
                        if (i + 1 == n) {
                            return 1;
                        }
                    } else {
                        if (ai_obj_get_side(q.ids[i]) != 1) {
                            return 1;
                        }
                        break;
                    }
                }
            } else {
                for (i = 0; i < n; i++) {
                    if (q.ids[i] == ai->myId) {
                        if (i + 1 == n) {
                            return 1;
                        }
                    } else {
                        if (ai_obj_get_side(q.ids[i]) == 0) {
                            return 1;
                        }
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i < n; i++) {
                if (q.ids[i] == ai->myId) {
                    if (i + 1 == n) {
                        return 1;
                    }
                } else {
                    if (ai_obj_get_side(q.ids[i]) == 1) {
                        return 1;
                    }
                    break;
                }
            }
        }
        return 0;
    }
}

f32 AiMove_AvoidTerrain(Vec3 *origin, Vec3 *dir, u16 selfId, u16 *outId, f32 range, f32 stopDist,
                       f32 *outDist, Vec3 *outNormal, u8 flags, u8 *outHits) {
    WorldHit hit;
    s32 it[2];
    Vec3 delta;
    f32 best = range;
    s32 i;

    *outId = selfId;
    *outHits = 0;
    if (best == 0.0f) {
        return 0.0f;
    }
    delta.x = dir->x * best;
    delta.y = dir->y * best;
    delta.z = dir->z * best;
    if ((flags & 1) != 0 && World_LineOfSight(origin, &delta, &g_HeightCache, &hit) != 0) {
        delta.x = hit.pos.x - origin->x;
        delta.y = hit.pos.y - origin->y;
        delta.z = hit.pos.z - origin->z;
        *outId = 0xFFFF;
        World_GetHeightEx(hit.pos.x, hit.pos.z, &g_HeightCache, &hit);
        if (hit.dist <= 0.0001f) {
            hit.dist = 0.0001f;
        }
        *outNormal = hit.normal;
        *outHits |= 1;
        if (outDist != NULL) {
            *outDist = hit.dist;
        }
        best = hit.dist;
        if (best <= stopDist) {
            return best;
        }
    }
    if ((flags & 2) != 0) {
        for (i = 0; g_AiProbeLists[i].listIdx != 0xFF; i++) {
            u16 id;
            if (g_AiProbeLists[i].sphere == 0) {
                for (id = actor_list_iter_begin(g_ObjListIds[g_AiProbeLists[i].listIdx], it); id != 0xFFFF && id != selfId; id = List_Next(it)) {
                    void *inst = F5_PTR_GET(Obj_Get(id)->inst, void);
                    if (inst != NULL && coll_ray_vs_model(inst, origin, &delta, &hit) != 0 && hit.dist < best) {
                        best = hit.dist;
                        *outId = id;
                        *outHits |= 2;
                        if (best <= stopDist) {
                            return best;
                        }
                    }
                }
            } else {
                for (id = actor_list_iter_begin(g_ObjListIds[g_AiProbeLists[i].listIdx], it); id != 0xFFFF && id != selfId; id = List_Next(it)) {
                    void *inst = F5_PTR_GET(Obj_Get(id)->inst, void);
                    if (inst != NULL) {
                        f32 t = coll_ray_vs_model_sphere_t(inst, origin, &delta);
                        if (t > 0.0f && t < best) {
                            best = t;
                            *outId = id;
                            *outHits |= 2;
                            if (best <= stopDist) {
                                return best;
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}

s32 Ai_OnDestroyed(AiRec *ai, u8 killed, LevelActor *actor, u8 savePos, void *flagParams) {
    Params6 *f = (Params6 *)flagParams;
    if (ai->isClone == 0) {
        actor->objId = 0xFFFF;
        if (killed == 0 && ai->despawnFlag == 0 && ai->noRespawn == 0) {
            if (savePos == 1) {
                actor->pos = *(Vec3 *)Obj_GetFrame(ai->myId);
            }
            Map_AllocNode(actor, &actor->pos);
        }
    } else {
        if (actor->objId == ai->myId) {
            actor->objId = 0xFFFF;
        }
        if (killed == 0 && ai->despawnFlag == 0 && ai->noRespawn == 0) {
            if (F5_PTR_GET(ai->aliveCount, s32) != NULL) {
                (*F5_PTR_GET(ai->aliveCount, s32))--;
            }
        } else {
            if (F5_PTR_GET(ai->aliveCount, s32) != NULL) {
                (*F5_PTR_GET(ai->aliveCount, s32))--;
            }
            if (F5_PTR_GET(ai->deadCount, s32) != NULL) {
                (*F5_PTR_GET(ai->deadCount, s32))++;
            }
        }
    }
    if (ai->applyFlags != 0 && flagParams != NULL) {
        Actor_ApplyFlags(f->a, f->b, f->c, f->d, f->e, f->f);
    }
    return 1;
}

void Ai_SaveState(AiRec *ai, LevelActor *actor) {
    Vec3 euler;
    Vec3 *framePos;
    if (ai->isClone == 0) {
        framePos = Obj_GetFrame(ai->myId);
        Frame_GetEuler(framePos, &euler);
        actor->pos = *framePos;
        actor->euler = euler;
    }
}

s32 Ai_InitHealth(AiRec *ai, s32 *hpTable, void *actorArg) {
    LevelActor *actor = (LevelActor *)actorArg;
    if (ai->isClone == 0) {
        F5_PTR_SET(ai->health.table, s32, hpTable);
        if (((LevelActor *)actorArg)->savedHealth == (s32)0x80000000) {
            ((LevelActor *)actorArg)->savedHealth = hpTable[g_Difficulty];
        }
        ai->maxHealth = actor->savedHealth;
    } else {
        ai->health.value = hpTable[g_Difficulty];
        ai->maxHealth = hpTable[g_Difficulty];
    }
    return hpTable[g_Difficulty];
}

s32 ai_get_hp(AiRec *ai) {
    if (ai->isClone != 0) {
        return ai->health.value;
    }
    return F5_PTR_GET(ai->health.table, s32)[g_Difficulty];
}

s32 ai_sub_hp(AiRec *ai, s32 amount) {
    if (ai->isClone != 0) {
        return (ai->health.value -= amount);
    }
    return (F5_PTR_GET(ai->health.table, s32)[g_Difficulty] -= amount);
}

s32 ai_get_damage_taken(AiRec *ai) {
    if (ai->isClone != 0) {
        return ai->maxHealth - ai->health.value;
    }
    return ai->maxHealth - F5_PTR_GET(ai->health.table, s32)[g_Difficulty];
}

f32 ai_get_hp_percent(AiRec *ai) {
    if (ai->isClone != 0) {
        return ((f32)ai->health.value / (f32)ai->maxHealth) * 100.0f;
    }
    return ((f32)F5_PTR_GET(ai->health.table, s32)[g_Difficulty] / (f32)ai->maxHealth) * 100.0f;
}

s32 pose_point_in_xz_cone(Frame18 *pose, f32 maxRange, f32 cosLimit, Vec3 *target) {
    Vec3 diff;
    Vec3 *fwd;
    f32 dz;
    f32 fwdLen;
    f32 dot;
    f32 cosAngle;
    f32 distSqXZ;
    f32 dx;
    s32 inCone;
    dx = target->x - pose->pos.x;
    diff.x = dx;
    diff.y = target->y - pose->pos.y;
    dz = target->z - pose->pos.z;
    distSqXZ = (dx * dx) + (dz * dz);
    diff.z = dz;
    if ((maxRange * maxRange) < distSqXZ) {
        return 0;
    }
    fwd = &pose->fwd;
    dot = three_component_dot_product(fwd, &diff);
    fwdLen = vec3_length(fwd);
    cosAngle = dot / (fwdLen * vec3_length(&diff));
    if (!(distSqXZ < 1.0f) || (inCone = 1, !(cosAngle >= 0.0f))) {
        inCone = 0;
        if (!(cosAngle < cosLimit)) {
            inCone = 1;
        }
    }
    return inCone;
}

s32 ray_point_in_cone(Frame18 *pose, f32 maxRange, f32 cosLimit, Vec3 *target, f32 *outDist) {
    Vec3 diff;
    Vec3 *fwd;
    f32 dz;
    f32 fwdLen;
    f32 dot;
    f32 dx;
    dx = target->x - pose->pos.x;
    diff.x = dx;
    diff.y = target->y - pose->pos.y;
    dz = target->z - pose->pos.z;
    diff.z = dz;
    if (!((maxRange * maxRange) < ((dx * dx) + (dz * dz)))) {
        fwd = &pose->fwd;
        dot = three_component_dot_product(fwd, &diff);
        fwdLen = vec3_length(fwd);
        if (!((dot / (fwdLen * vec3_length(&diff))) < cosLimit)) {
            *outDist = vec3_length(&diff);
            return 1;
        }
    }
    return 0;
}

s32 ray_point_in_xz_cone_axis(Frame18 *pose, f32 maxRange, f32 cosLimit, Vec3 *target, s32 unused, Vec3 *outAxis) {
    Vec3 diff;
    Vec3 axis;
    f32 dot;
    f32 len;
    f32 cosA;

    diff.x = target->x - pose->pos.x;
    diff.y = target->y - pose->pos.y;
    diff.z = target->z - pose->pos.z;
    if ((maxRange * maxRange) < ((diff.x * diff.x) + (diff.z * diff.z))) {
        return 0;
    }
    hal_VecNormalize(&diff);
    dot = three_component_dot_product(&pose->fwd, &diff);
    len = vec3_length(&pose->fwd);
    cosA = dot / (len * vec3_length(&diff));
    if (cosA < cosLimit) {
        return 0;
    }
    math_acos_via_asin_complement(cosA);
    hal_VecCross(&axis, &pose->fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        hal_VecNormalize(&axis);
    }
    *outAxis = axis;
    return 1;
}

f32 pose_angle_and_axis_to_point(Frame18 *pose, Vec3 *target, Vec3 *outAxis) {
    Vec3 diff;
    Vec3 axis;
    f32 dot, len, ang;
    diff.x = target->x - pose->pos.x;
    diff.y = target->y - pose->pos.y;
    diff.z = target->z - pose->pos.z;
    dot = three_component_dot_product(&pose->fwd, &diff);
    len = vec3_length(&pose->fwd);
    ang = math_acos_via_asin_complement(dot / (len * vec3_length(&diff))) * 57.29578f;
    hal_VecCross(&axis, &pose->fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        hal_VecNormalize(&axis);
    }
    *outAxis = axis;
    return ang;
}

f32 pose_angle_axis_dist_to_point(Frame18 *pose, Vec3 *target, Vec3 *outAxis, f32 *outDist) {
    Vec3 diff;
    Vec3 axis;
    f32 dot;
    f32 len;
    f32 angle;

    diff.x = target->x - pose->pos.x;
    diff.y = target->y - pose->pos.y;
    diff.z = target->z - pose->pos.z;
    *outDist = vec3_length(&diff);
    dot = three_component_dot_product(&pose->fwd, &diff);
    len = vec3_length(&pose->fwd);
    angle = math_acos_via_asin_complement(dot / (len * vec3_length(&diff))) * 57.29578f;
    hal_VecCross(&axis, &pose->fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        hal_VecNormalize(&axis);
    }
    *outAxis = axis;
    return angle;
}

s32 Ai_IsVisible(void *pos, f32 radius) {
    s32 i;
    for (i = 0; i < 1; i++) {
        Viewport144 *vp = &g_Viewports[i];
        f32 depth;
        if (vp->active != 0 && frustum_sphere_test(&vp->view, NULL, pos, radius, &depth) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 actor_get_faction(u16 objId) {
    GameObj *obj;
    AiRec *ai;

    obj = Obj_Get(objId);
    ai = F5_PTR_GET(obj->ai, AiRec);
    if (ai != NULL) {
        return ai->side;
    }
    return 3 - (obj->f.bytes.lo >> 6);
}

void Ai_SetMode(AiRec *ai, s16 side) {
    GameObj *obj;

    ai->side = side;
    obj = Obj_Get(ai->myId);
    obj->f.flags = (u16)((obj->f.flags & 0xFF3F) | ((3 - side) << 6));
}

s16 ai_get_faction(AiRec *ai) {
    return ai->side;
}

void ai_target_cone_init(AiRec *ai, f32 coneDeg, f32 range, f32 playerConeDeg, f32 playerRange) {
    f32 initialDelay;

    ai->target.cosLimit = __cosf(coneDeg * 0.017453292f);
    ai->target.range = range * 0.25f;
    ai->target.playerCosLimit = __cosf(playerConeDeg * 0.017453292f);
    ai->target.playerRange = playerRange * 0.25f;
    initialDelay = (f32)(Rand_Next() % 30) * 0.033333335f;
    ai->target.idleOnly = 0;
    ai->target.playerLock = 0;
    ai->target.enabled = 1;
    ai->target.timer = initialDelay;
}

Body30 *ai_get_target_pose(AiRec *ai, Body30 *outBody) {
    GameObj *obj;

    obj = Obj_Get(actor_list_iter_begin(ai->target.group, NULL) & 0xFFFF);
    if ((outBody == NULL) || (F5_PTR_GET(obj->inst, void) == NULL)) {
        return F5_PTR_GET(obj->frame, Body30);
    }
    c_memcpy(outBody, F5_PTR_GET(obj->frame, Body30), sizeof(Body30));
    coll_model_world_center_get(F5_PTR_GET(obj->inst, void), outBody);
    return outBody;
}

s32 ai_get_target_id(AiRec *ai) {
    return actor_list_iter_begin(ai->target.group, 0) & 0xFFFF;
}

void ai_clear_target(AiRec *ai) {
    AiTarget *target;

    target = &ai->target;
    if ((target->active == 1) && (target->id != 0xFFFF)) {
        if ((actor_list_iter_begin(target->group, NULL) & 0xFFFF) != 0xFFFF) {
            actor_list_remove(target->node, Obj_Get(target->node));
        }
        target->id = 0xFFFFU;
        target->node = 0xFFFFU;
        target->active = 0U;
    }
}

void actor_entry_mark_dead(GameObj *obj) {
    obj->f.flags = (u16)(obj->f.flags | 0x10);
}

void actor_entry_clear_dead(GameObj *obj) {
    obj->f.flags = (u16)(obj->f.flags & 0xFFEF);
}

void ai_predict_target_pos(Body30 *shooter, Body30 *target, f32 projSpeed, Vec3 *outPos) {
    Vec3 diff;
    f32 dist;
    f32 t;
    diff.x = target->pos.x - shooter->pos.x;
    diff.y = target->pos.y - shooter->pos.y;
    diff.z = target->pos.z - shooter->pos.z;
    dist = vec3_length(&diff);
    if (projSpeed > 0.0f) {
        t = dist / projSpeed;
    } else {
        t = 0.0f;
    }
    outPos->x = target->pos.x + target->vel.x * t;
    outPos->y = target->pos.y + target->vel.y * t;
    outPos->z = target->pos.z + target->vel.z * t;
}

void ai_set_weapon_slot(AiRec *ai, f32 period, f32 pause, f32 shotsF, f32 variance, void *callback, s32 slot, f32 projSpeed, f32 range, f32 coneDeg) {
    f32 clampedCone;
    s32 shotsInt;
    AiGun *gun;

    if (slot == 0) {
        gun = &ai->guns[0];
    } else {
        gun = &ai->guns[1];
    }
    shotsInt = (s32)shotsF;
    clampedCone = coneDeg;
    gun->period = period;
    gun->pause = pause;
    gun->shots = (s16)shotsInt;
    if ((shotsInt << 0x10) == 0) {
        gun->shots = (s16)(shotsInt + 1);
    }
    gun->variance = variance;
    F5_FPTR_SET(gun->callback, AiGunCallback, (AiGunCallback)callback);
    gun->timer = 0.0f;
    gun->armed = 1;
    gun->shot = 0;
    gun->delay = 0.0f;
    gun->burst = 0;
    gun->damageScale = 1.0f;
    gun->rangeX100 = (s16)(s32)(range * 100.0f);
    gun->projSpeedX100 = (s16)(s32)(projSpeed * 100.0f);
    if (clampedCone > 45.0f) {
        clampedCone = 45.0f;
    }
    gun->blocked = 0;
    gun->fireRange = 0.0f;
    gun->cone = (s8)(s32)(clampedCone * 2.8222222f);
}

void ai_weapon_slot_init(AiGun *gun, f32 period, f32 pause, f32 shotsF, f32 variance, void *callback, f32 projSpeed, f32 range, f32 coneDeg) {
    f32 clampedCone;
    s32 shotsInt;

    clampedCone = coneDeg;
    gun->period = period;
    gun->pause = pause;
    shotsInt = (s32)shotsF;
    gun->shots = (s16)shotsInt;
    if ((shotsInt << 0x10) == 0) {
        gun->shots = (s16)(shotsInt + 1);
    }
    gun->variance = variance;
    F5_FPTR_SET(gun->callback, AiGunCallback, (AiGunCallback)callback);
    gun->timer = 0.0f;
    gun->armed = 1;
    gun->shot = 0;
    gun->delay = 0.0f;
    gun->burst = 0;
    gun->damageScale = 1.0f;
    gun->rangeX100 = (s16)(s32)(range * 100.0f);
    gun->projSpeedX100 = (s16)(s32)(projSpeed * 100.0f);
    if (clampedCone > 45.0f) {
        clampedCone = 45.0f;
    }
    gun->blocked = 0;
    gun->fireRange = 0.0f;
    gun->cone = (s8)(s32)(clampedCone * 2.8222222f);
}

void ai_update_weapon(AiRec *ai, f32 dt, f32 unused, s32 slot) {
    AiGun *gun;

    if (slot == 0) {
        gun = &ai->guns[0];
    } else {
        gun = &ai->guns[1];
    }
    ai_weapon_burst_update(ai, gun, dt, unused);
}

void ai_set_weapon_sub_delay(AiRec *ai, f32 delay, s32 slot) {
    AiGun *gun;

    if (slot == 0) {
        gun = &ai->guns[0];
    } else {
        gun = &ai->guns[1];
    }
    if ((F5_FPTR_GET(gun->callback, AiGunCallback) != NULL) && (gun->armed != 0)) {
        gun->delay = delay;
    }
}

void ai_weapon_slot_set_sub_delay(AiGun *gun, f32 delay) {
    if ((F5_FPTR_GET(gun->callback, AiGunCallback) != NULL) && (gun->armed != 0)) {
        gun->delay = delay;
    }
}

void ai_apply_aim_spread(AiRec *ai, ObjFrame *frame, u8 reuseWobble) {
    Vec3 right;
    Quat rot;
    Quat pitchRot;
    Quat yawRot;

    if (ai->guns[0].cone != 0) {
        hal_VecCross(&right, &frame->up, &frame->fwd);
        if (reuseWobble == 0) {
            f32 spread = (f32)ai->guns[0].cone * 0.35433072f;
            f32 r = (f32)(Rand_Next() & 0x7F);
            f32 div = 64.0f / spread;
            g_AiWobblePitch = (r - 64.0f) / div;
            g_AiWobbleRoll = ((f32)(Rand_Next() & 0x7F) - 64.0f) / div;
        }
        quat_from_unit_axis_angle(&pitchRot, &right, g_AiWobblePitch);
        quat_from_unit_axis_angle(&yawRot, &frame->up, g_AiWobbleRoll);
        hal_QuatMul(&yawRot, &pitchRot, &rot);
        quat_rotate_vector(&rot, &frame->fwd, &frame->fwd);
        quat_rotate_vector(&rot, &frame->up, &frame->up);
    }
}

u8 ai_check_line_of_fire_offset(AiRec *ai, void *frame, f32 fwdOffset, s32 gunOrSlot, f32 *outHitDist) {

    Body30 offsetBody;

    c_memcpy(&offsetBody, frame, sizeof(Body30));
    offsetBody.pos.x += offsetBody.fwd.x * fwdOffset;
    offsetBody.pos.y += offsetBody.fwd.y * fwdOffset;
    offsetBody.pos.z += offsetBody.fwd.z * fwdOffset;
    return ai_check_line_of_fire(ai, &offsetBody, F5_PTR(AiGun, gunOrSlot), outHitDist);
}

f32 ai_get_weapon_rate_scale(AiRec *ai) {
    return ai->guns[0].damageScale;
}

s32 ai_set_weapon_rate_scale(AiRec *ai, f32 scale) {
    ai->guns[0].damageScale = scale;
    return 1;
}

u16 ai_fire_projectile(AiRec *ai, s32 weaponType, void *frame, void *vel, u8 flags, f32 speed, f32 homingTime) {
    MsgFire msg;
    u16 id;
    id = weapon_fire_projectile(weaponType, ai->myId, frame, vel, flags, speed, ai_get_weapon_rate_scale(ai));
    if (homingTime >= 0.0f) {
        msg.homingTime = homingTime;
        msg.homingMode = (homingTime == 0.0f) ? 2 : 1;
        msg.kind = 2;
        actor_send_msg(id, 0xA, &msg);
    }
    return id;
}

s32 Ai_GetChoice(u8 *choices, s32 index, u8 *outBuf) {
    s32 count = 0;

    choices++;
    while (*choices != 0) {
        if (*choices == '|') {
            choices++;
            count++;
        } else if (choices[1] == 0) {
            count++;
        }
        if (count == index) {
            while (*choices != 0 && *choices != '|') {
                *outBuf++ = *choices++;
            }
            *outBuf = 0;
            if (*choices != 0) {
                return index + 1;
            }
            return 0;
        }
        choices++;
    }
    return 0;
}

s32 Ai_GetRandomChoice(u8 *choices, u8 *outBuf) {
    if (*choices != 0) {
        s32 r;
        u8 *dst;
        u8 *p;
        u8 ch;
        s32 idx;
        s32 count;
        s32 ret;
        r = Rand_Next();
        dst = outBuf;
        p = choices;
        p++;
        ch = *p;
        idx = r % *choices;
        count = 0;

        while (ch != 0) {
            if (ch == '|') {
                p++;
                count++;
            } else if (p[1] == 0) {
                count++;
            }
            if (count == idx) {
                while (*p != 0 && *p != '|') {
                    *dst++ = *p++;
                }
                *dst = 0;
                if (*p == 0) {
                    ret = 0;
                } else {
                    ret = idx + 1;
                }
                goto done;
            }
            p++;
            ch = *p;
        }
        ret = 0;
done:
        return ret;
    }
    *outBuf = 0;
    return 0;
}

u8 Ai_ReturnFalse(void *obj, s32 param) {
    return 0;
}

void Ai_CountMode1(GameObj *obj) {
    if ((obj->f.bytes.lo >> 6) == 2) {
        g_MissionStats.kills++;
    }
}
