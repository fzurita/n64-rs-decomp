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
    char *actorName;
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
typedef struct {
    f32 period;
    f32 pause;
    f32 variance;
    f32 timer;
    f32 delay;
    f32 damageScale;
    s32 (*callback)(s32, s8);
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
    s32 health;
    s32 maxHealth;
    u16 myId;
    s16 side;
    s32 *aliveCount;
    s32 *deadCount;
    u8 despawnFlag;
    u8 applyFlags;
    u8 noRespawn;
    u8 isClone;
} AiRec;
typedef struct {
    u8 pad0[8];
    Body30 *frame;
    void *inst;
    AiRec *ai;
    union {
        u16 flags;
        struct {
            u8 hi;
            u8 lo;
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
    u8 *lists;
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
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    s8 f1C;
    u8 pad1D[3];
} MsgFire;
typedef struct { u8 pad[0xC]; u16 f_c; } MissionStats;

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
extern s32 World_GetHeightEx(f32, f32, void *, WorldHit *);
extern f32 coll_ray_vs_model_sphere_t(void *, Vec3 *, Vec3 *);
extern void Map_AllocNode(LevelActor *, Vec3 *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Frame_GetEuler(Vec3 *, Vec3 *);
extern u8 frustum_sphere_test(void *, s32, void *, f32, void *);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern u16 weapon_fire_projectile(s32, u16, s32, s32, u8, f32, f32);
extern void actor_send_msg(u16, s32, void *);
s32 actor_get_faction(u16 arg0);
void ai_predict_target_pos(Body30 *arg0, Body30 *arg1, f32 arg2, Vec3 *arg3);

static inline void ai_target_link_clear(AiTarget *t) {
    extern void actor_list_remove(u16, GameObj *);
    extern u16 actor_list_iter_begin(u16, ObjListIter *);
    extern GameObj *Obj_Get(u16);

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
    extern GameObj *Obj_Get(u16);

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
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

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
    extern s32 Rand_Next(void);
    extern u16 List_Next(ObjListIter *);
    extern u16 actor_list_iter_begin(u16, ObjListIter *);
    extern GameObj *Obj_Get(u16);
    extern ObjFrame *Obj_GetFrame(u16);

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
    if (t->actorName != NULL) {
        LevelActor *a = Actor_Find(t->actorName);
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

s32 ai_has_valid_target(AiRec *arg0) {
    extern s32 actor_list_remove(u16, void *);
    extern u16 actor_list_iter_begin(u16, s32);
    extern GameObj *Obj_Get(u16);

    AiTarget *s0 = &arg0->target;
    if (s0->enabled == 0) return 0;
    if (s0->active == 0) return 0;
    {
        s32 inv = 0xFFFF;
        if (s0->group == 0xFFFF) return 0;
        if (s0->node == inv) return 0;
        if (s0->id == inv) return 0;
        {
            u16 id = actor_list_iter_begin(s0->group, 0);
            if (id != inv && (Obj_Get(id)->f.flags & 0x10) == 0) {
                return 1;
            }
        }
        if (s0->active == 1 && s0->id != inv) {
            if (actor_list_iter_begin(s0->group, 0) != inv) {
                actor_list_remove(s0->node, Obj_Get(s0->node));
            }
            s0->id = inv;
            s0->node = inv;
            s0->active = 0;
        }
    }
    return 0;
}

s32 ai_is_target_in_alt_cone(AiRec *arg0) {
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern void actor_list_remove(u16, GameObj *);
    extern u16 actor_list_iter_begin(u16, s32);
    extern GameObj *Obj_Get(u16);
    extern Frame18 *Obj_GetFrame(u16);

    AiTarget *t = &arg0->target;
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
            Frame18 *me = Obj_GetFrame(arg0->myId);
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
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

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

s32 ai_is_target_in_cone(AiRec *arg0) {
    extern s32 actor_list_remove(u16, void *);
    extern u16 actor_list_iter_begin(u16, s32);
    extern GameObj *Obj_Get(u16);
    extern Frame18 *Obj_GetFrame(u16);

    AiTarget *s0 = &arg0->target;
    u16 id;

    if (s0->enabled == 0 || s0->active == 0 || s0->group == 0xFFFF || s0->node == 0xFFFF || s0->id == 0xFFFF) {
        return 0;
    }
    id = actor_list_iter_begin(s0->group, 0);
    if (id == 0xFFFF || (Obj_Get(id)->f.flags & 0x10) != 0) {
        if (s0->active == 1 && s0->id != 0xFFFF) {
            if (actor_list_iter_begin(s0->group, 0) != 0xFFFF) {
                actor_list_remove(s0->node, Obj_Get(s0->node));
            }
            s0->id = 0xFFFF;
            s0->node = 0xFFFF;
            s0->active = 0;
        }
        return 0;
    }
    {
        Frame18 *myFrame = Obj_GetFrame(arg0->myId);
        Frame18 *tgtFrame = Obj_GetFrame(id);

        return ai_target_in_range_xz(myFrame, s0->range, s0->cosLimit, tgtFrame) == 1 ? 1 : 0;
    }
}

s32 Ai_TargetInCone(AiRec *arg0, f32 arg1, f32 arg2) {
    extern s32 actor_list_remove(u16, void *);
    extern u16 actor_list_iter_begin(u16, s32);
    extern GameObj *Obj_Get(u16);
    extern Frame18 *Obj_GetFrame(u16);

    AiTarget *s0 = &arg0->target;
    u16 id;

    if (s0->enabled == 0 || s0->active == 0 || s0->group == 0xFFFF || s0->node == 0xFFFF || s0->id == 0xFFFF) {
        return 0;
    }
    id = actor_list_iter_begin(s0->group, 0);
    if (id == 0xFFFF || (Obj_Get(id)->f.flags & 0x10) != 0) {
        if (s0->active == 1 && s0->id != 0xFFFF) {
            if (actor_list_iter_begin(s0->group, 0) != 0xFFFF) {
                actor_list_remove(s0->node, Obj_Get(s0->node));
            }
            s0->id = 0xFFFF;
            s0->node = 0xFFFF;
            s0->active = 0;
        }
        return 0;
    }
    return ai_target_in_range_xz(Obj_GetFrame(arg0->myId), arg1 * 0.25f, __cosf(arg2 * 0.017453292f), Obj_GetFrame(id)) == 1 ? 1 : 0;
}

void ai_weapon_burst_update(AiRec *ai, AiGun *gun, f32 arg2, f32 arg3) {
    extern s32 Rand_Next(void);
    extern s32 Obj_Get(u16);

    if (gun->callback != NULL && ((gun->timer -= arg2) <= 0.0f || gun->delay > 0.0f)) {
        if (gun->delay > 0.0f) {
            gun->delay -= arg2;
            if (gun->delay <= 0.0f && gun->armed != 0) {
                gun->delay = 0.0f;
                gun->burst++;
                if (gun->callback(Obj_Get(ai->myId), (s8)gun->burst) != 0) {
                    gun->callback = NULL;
                }
            }
        } else if (gun->armed != 0) {
            gun->delay = 0.0f;
            gun->burst = 0;
            if (gun->callback(Obj_Get(ai->myId), 0) != 0) {
                gun->callback = NULL;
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

static inline f32 calc_ang(Body30 *arg1, Vec3 *target, Vec3 *outAxis) {
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern f32 vec3_length(Vec3 *);
    extern void hal_VecNormalize(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    Vec3 diff;
    Vec3 axis;
    f32 dot, len, ang;
    diff.x = target->x - arg1->pos.x;
    diff.y = target->y - arg1->pos.y;
    diff.z = target->z - arg1->pos.z;
    dot = three_component_dot_product(&arg1->fwd, &diff);
    len = vec3_length(&arg1->fwd);
    ang = math_acos_via_asin_complement(dot / (len * vec3_length(&diff))) * 57.29578f;
    hal_VecCross(&axis, &arg1->fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        hal_VecNormalize(&axis);
    }
    *outAxis = axis;
    return ang;
}

static inline Body30 *get_target_frame(AiRec *arg0, Body30 *buf) {
    extern u16 actor_list_iter_begin(u16, s32);
    extern GameObj *Obj_Get(u16);
    extern void coll_model_world_center_get(void *, Body30 *);

    GameObj *obj = Obj_Get(actor_list_iter_begin(arg0->target.group, 0));
    if (obj->inst == NULL) {
        return obj->frame;
    }
    c_memcpy(buf, obj->frame, 0x30);
    coll_model_world_center_get(obj->inst, buf);
    return buf;
}

void ai_turn_toward_lead_target(AiRec *arg0, Body30 *arg1, f32 arg2, f32 arg3) {
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);

    Body30 tmpBody;
    Vec3 target;
    Body30 *src;
    f32 ang;
    src = get_target_frame(arg0, &tmpBody);
    ai_predict_target_pos(arg1, src, arg2, &target);
    tmpBody.pos = target;
    ang = calc_ang(arg1, &tmpBody.pos, &target);
    if (__builtin_fabs((f64)ang) > (f64)0.1f) {
        Quat rot;
        if (ang > arg3) {
            ang = arg3;
        } else if (ang < -arg3) {
            ang = -arg3;
        }
        drive_trig_pair_step(&rot, &target, ang);
        quat_rotate_vector(&rot, &arg1->fwd, &arg1->fwd);
        quat_rotate_vector(&rot, &arg1->up, &arg1->up);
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

s32 spatial_raycast_entity_list(Frame18 *arg0, u16 arg1, AiRayQuery *arg2) {
    extern u16 List_Next(void *);
    extern u16 actor_list_iter_begin(u16, void *);
    extern GameObj *Obj_Get(u16);
    extern s32 World_LineOfSight(Vec3 *, Vec3 *, void *, WorldHit *);
    extern s32 coll_ray_vs_model(void *, Vec3 *, Vec3 *, WorldHit *);

    WorldHit hit;
    s32 id;
    u16 cur;

    arg2->done = 0;
    arg2->rayPos = arg0->pos;
    arg2->curHit = 0.0f;
    arg2->count = 0;
    arg2->rayDir.x = arg0->fwd.x * arg2->range;
    arg2->rayDir.y = arg0->fwd.y * arg2->range;
    arg2->rayDir.z = arg0->fwd.z * arg2->range;
    if (World_LineOfSight(&arg2->rayPos, &arg2->rayDir, &g_HeightCache, &hit) != 0) {
        arg2->rayDir.x = hit.pos.x - arg2->rayPos.x;
        arg2->rayDir.y = hit.pos.y - arg2->rayPos.y;
        arg2->rayDir.z = hit.pos.z - arg2->rayPos.z;
        arg2->range = hit.dist;
    }

    cur = actor_list_iter_begin(arg1, arg2->iter);
    while (cur != 0xFFFF) {
        if (coll_ray_vs_model(Obj_Get(cur)->inst, &arg2->rayPos, &arg2->rayDir, &hit) != 0) {
            arg2->curHit = hit.frac;
            id = cur;
            goto loop_start;
        }
        cur = List_Next(arg2->iter);
    }
    arg2->done = 1;
    id = 0xFFFF;

loop_start:
    while (arg2->count < 8 && id != 0xFFFF) {
        arg2->dists[arg2->count] = arg2->curHit;
        arg2->ids[arg2->count] = id;
        arg2->count++;

        if (arg2->done == 0) {
            cur = List_Next(arg2->iter);
            while (cur != 0xFFFF) {
                if (coll_ray_vs_model(Obj_Get(cur)->inst, &arg2->rayPos, &arg2->rayDir, &hit) != 0) {
                    arg2->curHit = hit.frac;
                    id = cur;
                    goto next_iter;
                }
                cur = List_Next(arg2->iter);
            }
            arg2->done = 1;
        }
        do { do { do { do { do { do { do { id = 0xFFFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
next_iter:
        ;
    }

    if (arg2->count > 2) {
        quicksort_f32_s32_pairs(arg2->dists, arg2->ids, 0, arg2->count - 1);
    } else if (arg2->count == 2 && arg2->dists[0] > arg2->dists[1]) {
        f32 d = arg2->dists[0];
        u16 t = arg2->ids[0];
        arg2->dists[0] = arg2->dists[1];
        arg2->dists[1] = d;
        arg2->ids[0] = arg2->ids[1];
        arg2->ids[1] = t;
    }
    return arg2->count;
}

s32 spatial_cone_query_entities(AiConeQuery *q) {
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern u16 List_Next(void *);
    extern u16 actor_list_iter_begin(u16, void *);
    extern GameObj *Obj_Get(u16);
    extern void coll_model_world_center_get(void *, Vec3 *);

    s32 it[2];
    Vec3 d;
    f32 keys[32];
    s32 n;
    f32 cosLimit;
    s32 i;

    n = 0;
    cosLimit = __cosf(q->coneDeg * 0.017453292f);
    q->ids[0] = 0xFFFF;
    for (i = 0; q->lists[i] != 0xFF; i++) {
        u16 id;
        for (id = actor_list_iter_begin(g_ObjListIds[q->lists[i]], it); id != 0xFFFF; id = List_Next(it)) {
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
            if (obj->inst != NULL) {
                coll_model_world_center_get(obj->inst, &d);
                p = &d;
            } else if (obj->frame != NULL) {
                p = &obj->frame->pos;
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
    extern GameObj *Obj_Get(u16);

    GameObj *obj = Obj_Get(id);
    if (obj->ai != NULL) {
        return obj->ai->side;
    }
    return 3 - (obj->f.bytes.lo >> 6);
}

s32 ai_check_line_of_fire(AiRec *arg0, void *arg1, AiGun *arg2, f32 *arg3) {
    AiRayQuery q;
    f32 maxRange;
    s8 hitTerrain;
    s32 n;
    s32 i;
    s32 rawRange;

    switch ((s32)arg2) {
    case AIGUN_PRIMARY:
        maxRange = (f32)arg0->guns[0].rangeX100 / 100.0f;
        break;
    case AIGUN_SECONDARY:
        maxRange = (f32)arg0->guns[1].rangeX100 / 100.0f;
        break;
    default:
        maxRange = (f32)arg2->rangeX100 / 100.0f;
        break;
    }
    hitTerrain = 0;
    q.range = maxRange;
    n = spatial_raycast_entity_list(arg1, g_ObjListSolid, &q);
    if (q.range != maxRange) {
        hitTerrain = 1;
        if (arg3 != NULL) {
            *arg3 = q.range;
        }
    } else if (arg3 != NULL) {
        *arg3 = 0.0f;
    }
    switch ((s32)arg2) {
    case AIGUN_PRIMARY:
        arg0->guns[0].blocked = hitTerrain;
        arg0->guns[0].fireRange = q.range;
        break;
    case AIGUN_SECONDARY:
        arg0->guns[1].blocked = hitTerrain;
        arg0->guns[1].fireRange = q.range;
        break;
    default:
        arg2->blocked = hitTerrain;
        arg2->fireRange = q.range;
        break;
    }
    if (n == 0) {
        return 1;
    }
    {
        if (arg0->side == 1) {
            if (arg0->target.idleOnly == 0) {
                for (i = 0; i < n; i++) {
                    if (q.ids[i] == arg0->myId) {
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
                    if (q.ids[i] == arg0->myId) {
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
                if (q.ids[i] == arg0->myId) {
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
    extern u16 List_Next(void *);
    extern u16 actor_list_iter_begin(u16, void *);
    extern GameObj *Obj_Get(u16);
    extern s32 World_LineOfSight(Vec3 *, Vec3 *, void *, WorldHit *);
    extern s32 coll_ray_vs_model(void *, Vec3 *, Vec3 *, WorldHit *);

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
                    void *inst = Obj_Get(id)->inst;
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
                    void *inst = Obj_Get(id)->inst;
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

s32 Ai_OnDestroyed(AiRec *arg0, u8 arg1, LevelActor *arg2, u8 arg3, void *arg4) {
    extern Vec3 *Obj_GetFrame(u16);

    Params6 *f = (Params6 *)arg4;
    if (arg0->isClone == 0) {
        arg2->objId = 0xFFFF;
        if (arg1 == 0 && arg0->despawnFlag == 0 && arg0->noRespawn == 0) {
            if (arg3 == 1) {
                arg2->pos = *Obj_GetFrame(arg0->myId);
            }
            Map_AllocNode(arg2, &arg2->pos);
        }
    } else {
        if (arg2->objId == arg0->myId) {
            arg2->objId = 0xFFFF;
        }
        if (arg1 == 0 && arg0->despawnFlag == 0 && arg0->noRespawn == 0) {
            if (arg0->aliveCount != NULL) {
                (*arg0->aliveCount)--;
            }
        } else {
            if (arg0->aliveCount != NULL) {
                (*arg0->aliveCount)--;
            }
            if (arg0->deadCount != NULL) {
                (*arg0->deadCount)++;
            }
        }
    }
    if (arg0->applyFlags != 0 && arg4 != NULL) {
        Actor_ApplyFlags(f->a, f->b, f->c, f->d, f->e, f->f);
    }
    return 1;
}

void Ai_SaveState(AiRec *arg0, LevelActor *arg1) {
    extern Vec3 *Obj_GetFrame(u16);

    Vec3 sp10;
    Vec3 *temp_v0;
    if (arg0->isClone == 0) {
        temp_v0 = Obj_GetFrame(arg0->myId);
        Frame_GetEuler(temp_v0, &sp10);
        arg1->pos = *temp_v0;
        arg1->euler = sp10;
    }
}

s32 Ai_InitHealth(AiRec *arg0, s32 *arg1, void *arg2) {
    LevelActor *a = (LevelActor *)arg2;
    if (arg0->isClone == 0) {
        arg0->health = (s32)arg1;
        if (((LevelActor *)arg2)->savedHealth == (s32)0x80000000) {
            ((LevelActor *)arg2)->savedHealth = arg1[g_Difficulty];
        }
        arg0->maxHealth = a->savedHealth;
    } else {
        arg0->health = arg1[g_Difficulty];
        arg0->maxHealth = arg1[g_Difficulty];
    }
    return arg1[g_Difficulty];
}

s32 ai_get_hp(void *arg0) {
    if (*(u8 *)((s8 *)arg0 + 0x1A7) != 0) {
        return *(s32 *)((s8 *)arg0 + 0x190);
    }
    return (*(s32 **)((s8 *)arg0 + 0x190))[g_Difficulty];
}

void ai_sub_hp(void *arg0, s32 arg1) {
    s32 *temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (0x1A7))) == 0) {
        temp_v1 = (g_Difficulty * 4) + (*(s32 *)((s8 *)(arg0) + (0x190)));
        *temp_v1 -= arg1;
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (0x190))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x190))) - arg1);
}

s32 ai_get_damage_taken(void *arg0) {
    if (*(u8 *)((s8 *)arg0 + 0x1A7) != 0) {
        return *(s32 *)((s8 *)arg0 + 0x194) - *(s32 *)((s8 *)arg0 + 0x190);
    }
    return *(s32 *)((s8 *)arg0 + 0x194) - (*(s32 **)((s8 *)arg0 + 0x190))[g_Difficulty];
}

f32 ai_get_hp_percent(void *arg0) {
    if (*(u8 *)((s8 *)arg0 + 0x1A7) != 0) {
        return ((f32)(*(s32 *)((s8 *)arg0 + 0x190)) / (f32)(*(s32 *)((s8 *)arg0 + 0x194))) * 100.0f;
    }
    return ((f32)((*(s32 **)((s8 *)arg0 + 0x190))[g_Difficulty]) / (f32)(*(s32 *)((s8 *)arg0 + 0x194))) * 100.0f;
}

s32 pose_point_in_xz_cone(Vec3 *arg0, f32 arg1, f32 arg2, Vec3 *arg3) {
    extern f32 vec3_length();
    extern f32 three_component_dot_product();

    f32 sp10[3];
    f32 *temp_s0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f24;
    f32 temp_f4;
    s32 var_v0;
    temp_f4 = arg3->x - arg0->x;
    sp10[0] = temp_f4;
    sp10[1] = arg3->y - arg0->y;
    temp_f0 = arg3->z - arg0->z;
    temp_f24 = (temp_f4 * temp_f4) + (temp_f0 * temp_f0);
    sp10[2] = temp_f0;
    if ((arg1 * arg1) < temp_f24) {
        return 0;
    }
    temp_s0 = (unsigned char *)(arg0) + 0xC;
    temp_f22 = three_component_dot_product(temp_s0, sp10);
    temp_f20 = vec3_length(temp_s0);
    temp_f22_2 = temp_f22 / (temp_f20 * vec3_length(sp10));
    if (!(temp_f24 < 1.0f) || (var_v0 = 1, !(temp_f22_2 >= 0.0f))) {
        var_v0 = 0;
        if (!(temp_f22_2 < arg2)) {
            var_v0 = 1;
        }
    }
    return var_v0;
}

s32 ray_point_in_cone(Vec3 *arg0, f32 arg1, f32 arg2, Vec3 *arg3, f32 *arg4) {
    extern f32 vec3_length();
    extern f32 three_component_dot_product();

    f32 sp10[3];
    f32 *temp_s0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f4;
    temp_f4 = arg3->x - arg0->x;
    sp10[0] = temp_f4;
    sp10[1] = arg3->y - arg0->y;
    temp_f0 = arg3->z - arg0->z;
    sp10[2] = temp_f0;
    if (!((arg1 * arg1) < ((temp_f4 * temp_f4) + (temp_f0 * temp_f0)))) {
        temp_s0 = (unsigned char *)(arg0) + 0xC;
        temp_f22 = three_component_dot_product(temp_s0, sp10);
        temp_f20 = vec3_length(temp_s0);
        if (!((temp_f22 / (temp_f20 * vec3_length(sp10))) < arg2)) {
            *arg4 = vec3_length(sp10);
            return 1;
        }
    }
    return 0;
}

s32 ray_point_in_xz_cone_axis(Frame18 *arg0, f32 arg1, f32 arg2, Vec3 *arg3, s32 arg4, Vec3 *arg5) {
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern f32 vec3_length(Vec3 *);
    extern f32 hal_VecNormalize(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    Vec3 sp10;
    Vec3 sp20;
    f32 dot;
    f32 len;
    f32 cosA;

    sp10.x = arg3->x - arg0->pos.x;
    sp10.y = arg3->y - arg0->pos.y;
    sp10.z = arg3->z - arg0->pos.z;
    if ((arg1 * arg1) < ((sp10.x * sp10.x) + (sp10.z * sp10.z))) {
        return 0;
    }
    hal_VecNormalize(&sp10);
    dot = three_component_dot_product(&arg0->fwd, &sp10);
    len = vec3_length(&arg0->fwd);
    cosA = dot / (len * vec3_length(&sp10));
    if (cosA < arg2) {
        return 0;
    }
    math_acos_via_asin_complement(cosA);
    hal_VecCross(&sp20, &arg0->fwd, &sp10);
    if (vec3_length(&sp20) != 0.0f) {
        hal_VecNormalize(&sp20);
    }
    *arg5 = sp20;
    return 1;
}

f32 pose_angle_and_axis_to_point(Frame18 *arg0, Vec3 *arg1, Vec3 *arg2) {
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern f32 vec3_length(Vec3 *);
    extern void hal_VecNormalize(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    Vec3 diff;
    Vec3 axis;
    f32 dot, len, ang;
    diff.x = arg1->x - arg0->pos.x;
    diff.y = arg1->y - arg0->pos.y;
    diff.z = arg1->z - arg0->pos.z;
    dot = three_component_dot_product(&arg0->fwd, &diff);
    len = vec3_length(&arg0->fwd);
    ang = math_acos_via_asin_complement(dot / (len * vec3_length(&diff))) * 57.29578f;
    hal_VecCross(&axis, &arg0->fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        hal_VecNormalize(&axis);
    }
    *arg2 = axis;
    return ang;
}

f32 pose_angle_axis_dist_to_point(Frame18 *arg0, Vec3 *arg1, Vec3 *arg2, f32 *arg3) {
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern f32 vec3_length(Vec3 *);
    extern f32 hal_VecNormalize(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    Vec3 sp10;
    Vec3 sp20;
    f32 dot;
    f32 len;
    f32 angle;

    sp10.x = arg1->x - arg0->pos.x;
    sp10.y = arg1->y - arg0->pos.y;
    sp10.z = arg1->z - arg0->pos.z;
    *arg3 = vec3_length(&sp10);
    dot = three_component_dot_product(&arg0->fwd, &sp10);
    len = vec3_length(&arg0->fwd);
    angle = math_acos_via_asin_complement(dot / (len * vec3_length(&sp10))) * 57.29578f;
    hal_VecCross(&sp20, &arg0->fwd, &sp10);
    if (vec3_length(&sp20) != 0.0f) {
        hal_VecNormalize(&sp20);
    }
    *arg2 = sp20;
    return angle;
}

s32 Ai_IsVisible(void *arg0, f32 arg1) {
    s32 i;
    for (i = 0; i < 1; i++) {
        Viewport144 *vp = &g_Viewports[i];
        f32 depth;
        if (vp->active != 0 && frustum_sphere_test(&vp->view, 0, arg0, arg1, &depth) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 actor_get_faction(u16 arg0) {
    extern void *Obj_Get(u16);

    void *temp_v0;
    void *temp_v1;

    temp_v0 = Obj_Get(arg0);
    temp_v1 = *(void **)((s8 *)temp_v0 + 0x10);
    if (temp_v1 != NULL) {
        return *(s16 *)((s8 *)temp_v1 + 0x19A);
    }
    return 3 - ((u8)(*(u8 *)((s8 *)temp_v0 + 0x15)) >> 6);
}

void Ai_SetMode(void *arg0, s16 arg1) {
    extern s32 Obj_Get();

    void *temp_v0;

    (*(s16 *)((s8 *)(arg0) + (0x19A))) = arg1;
    temp_v0 = Obj_Get((*(u16 *)((s8 *)(arg0) + (0x198))));
    (*(u16 *)((s8 *)(temp_v0) + (0x14))) = (u16) (((*(u16 *)((s8 *)(temp_v0) + (0x14))) & 0xFF3F) | ((3 - arg1) << 6));
}

s16 ai_get_faction(void *arg0) {
    return (*(s16 *)((s8 *)(arg0) + (0x19A)));
}

void ai_target_cone_init(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    extern s16 Rand_Next(void);

    f32 temp_f0;

    (*(f32 *)((s8 *)(arg0) + (0x114))) = __cosf(arg1 * 0.017453292f);
    (*(f32 *)((s8 *)(arg0) + (0x118))) = (f32) (arg2 * 0.25f);
    (*(f32 *)((s8 *)(arg0) + (0x11C))) = __cosf(arg3 * 0.017453292f);
    (*(f32 *)((s8 *)(arg0) + (0x120))) = (f32) (arg4 * 0.25f);
    temp_f0 = (f32) (Rand_Next() % 30) * 0.033333335f;
    (*(s8 *)((s8 *)(arg0) + (0x136))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x137))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x135))) = 1;
    (*(f32 *)((s8 *)(arg0) + (0x124))) = temp_f0;
}

s32 ai_get_target_pose(void *arg0, s32 arg1) {
    extern s32 actor_list_iter_begin();
    extern s32 Obj_Get();
    extern s32 coll_model_world_center_get();

    void *temp_s0;

    temp_s0 = Obj_Get(actor_list_iter_begin((*(u16 *)((s8 *)(arg0) + (0x130))), 0) & 0xFFFF);
    if ((arg1 == 0) || ((*(s32 *)((s8 *)(temp_s0) + (0xC))) == 0)) {
        return (*(s32 *)((s8 *)(temp_s0) + (8)));
    }
    c_memcpy((void *)arg1, (void *)(*(s32 *)((s8 *)(temp_s0) + (8))), 0x30);
    coll_model_world_center_get((*(s32 *)((s8 *)(temp_s0) + (0xC))), arg1);
    return arg1;
}

s32 ai_get_target_id(void *arg0) {
    extern s32 actor_list_iter_begin();

    return actor_list_iter_begin((*(u16 *)((s8 *)(arg0) + (0x130))), 0) & 0xFFFF;
}

void ai_clear_target(s32 arg0) {
    extern s32 actor_list_remove();
    extern s32 actor_list_iter_begin();
    extern s32 Obj_Get();

    void *temp_s0;

    temp_s0 = arg0 + 0x114;
    if (((*(u8 *)((s8 *)(temp_s0) + (0x20))) == 1) && ((*(u16 *)((s8 *)(temp_s0) + (0x1A))) != 0xFFFF)) {
        if ((actor_list_iter_begin((*(u16 *)((s8 *)(temp_s0) + (0x1C))), 0) & 0xFFFF) != 0xFFFF) {
            actor_list_remove((*(u16 *)((s8 *)(temp_s0) + (0x1E))), Obj_Get((*(u16 *)((s8 *)(temp_s0) + (0x1E)))));
        }
        (*(u16 *)((s8 *)(temp_s0) + (0x1A))) = 0xFFFFU;
        (*(u16 *)((s8 *)(temp_s0) + (0x1E))) = 0xFFFFU;
        (*(u8 *)((s8 *)(temp_s0) + (0x20))) = 0U;
    }
}

void actor_entry_mark_dead(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x14))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x14))) | 0x10);
}

void actor_entry_clear_dead(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x14))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x14))) & 0xFFEF);
}

void ai_predict_target_pos(Body30 *arg0, Body30 *arg1, f32 arg2, Vec3 *arg3) {
    extern f32 vec3_length(Vec3 *);

    Vec3 diff;
    f32 dist;
    f32 t;
    diff.x = arg1->pos.x - arg0->pos.x;
    diff.y = arg1->pos.y - arg0->pos.y;
    diff.z = arg1->pos.z - arg0->pos.z;
    dist = vec3_length(&diff);
    if (arg2 > 0.0f) {
        t = dist / arg2;
    } else {
        t = 0.0f;
    }
    arg3->x = arg1->pos.x + arg1->vel.x * t;
    arg3->y = arg1->pos.y + arg1->vel.y * t;
    arg3->z = arg1->pos.z + arg1->vel.z * t;
}

void ai_set_weapon_slot(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    f32 var_f8;
    s32 temp_f10;
    void *var_a0;

    if (arg6 == 0) {
        var_a0 = (void *)(arg0 + 0x138);
    } else {
        var_a0 = (void *)(arg0 + 0x164);
    }
    temp_f10 = (s32) arg3;
    var_f8 = arg9;
    (*(f32 *)(var_a0)) = arg1;
    (*(f32 *)((s8 *)(var_a0) + (4))) = arg2;
    (*(s16 *)((s8 *)(var_a0) + (0x1C))) = (s16) temp_f10;
    if ((temp_f10 << 0x10) == 0) {
        (*(s16 *)((s8 *)(var_a0) + (0x1C))) = (s16) (temp_f10 + 1);
    }
    (*(f32 *)((s8 *)(var_a0) + (8))) = arg4;
    (*(s32 *)((s8 *)(var_a0) + (0x18))) = arg5;
    (*(s32 *)((s8 *)(var_a0) + (0xC))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (0x2B))) = 1;
    (*(s16 *)((s8 *)(var_a0) + (0x1E))) = 0;
    (*(s32 *)((s8 *)(var_a0) + (0x10))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (0x28))) = 0;
    (*(f32 *)((s8 *)(var_a0) + (0x14))) = 1.0f;
    (*(s16 *)((s8 *)(var_a0) + (0x24))) = (s16) (s32) (arg8 * 100.0f);
    (*(s16 *)((s8 *)(var_a0) + (0x26))) = (s16) (s32) (arg7 * 100.0f);
    if (var_f8 > 45.0f) {
        var_f8 = 45.0f;
    }
    (*(s8 *)((s8 *)(var_a0) + (0x29))) = 0;
    (*(s32 *)((s8 *)(var_a0) + (0x20))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (0x2A))) = (s8) (s32) (var_f8 * 2.8222222f);
}

void ai_weapon_slot_init(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    f32 var_f8;
    s32 temp_f10;

    var_f8 = arg8;
    (*(s32 *)(arg0)) = arg1;
    (*(s32 *)((s8 *)(arg0) + (4))) = arg2;
    temp_f10 = (s32) arg3;
    (*(s16 *)((s8 *)(arg0) + (0x1C))) = (s16) temp_f10;
    if ((temp_f10 << 0x10) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1C))) = (s16) (temp_f10 + 1);
    }
    (*(f32 *)((s8 *)(arg0) + (8))) = arg4;
    (*(s32 *)((s8 *)(arg0) + (0x18))) = arg5;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2B))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x10))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x28))) = 0;
    (*(f32 *)((s8 *)(arg0) + (0x14))) = 1.0f;
    (*(s16 *)((s8 *)(arg0) + (0x24))) = (s16) (s32) (arg7 * 100.0f);
    (*(s16 *)((s8 *)(arg0) + (0x26))) = (s16) (s32) (arg6 * 100.0f);
    if (var_f8 > 45.0f) {
        var_f8 = 45.0f;
    }
    (*(s8 *)((s8 *)(arg0) + (0x29))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x20))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2A))) = (s8) (s32) (var_f8 * 2.8222222f);
}

void ai_update_weapon(s32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 var_a1;

    if (arg3 == 0) {
        var_a1 = arg0 + 0x138;
    } else {
        var_a1 = arg0 + 0x164;
    }
    ai_weapon_burst_update((AiRec *)arg0, (AiGun *)var_a1, arg1, arg2);
}

void ai_set_weapon_sub_delay(s32 arg0, f32 arg1, s32 arg2) {
    void *var_a0;

    if (arg2 == 0) {
        var_a0 = (void *)(arg0 + 0x138);
    } else {
        var_a0 = (void *)(arg0 + 0x164);
    }
    if (((*(s32 *)((s8 *)(var_a0) + (0x18))) != 0) && ((*(u8 *)((s8 *)(var_a0) + (0x2B))) != 0)) {
        (*(f32 *)((s8 *)(var_a0) + (0x10))) = arg1;
    }
}

void ai_weapon_slot_set_sub_delay(void *arg0, f32 arg1) {
    if (((*(s32 *)((s8 *)(arg0) + (0x18))) != 0) && ((*(u8 *)((s8 *)(arg0) + (0x2B))) != 0)) {
        (*(f32 *)((s8 *)(arg0) + (0x10))) = arg1;
    }
}

void ai_apply_aim_spread(AiRec *arg0, ObjFrame *arg1, u8 arg2) {
    extern s32 Rand_Next(void);
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);

    Vec3 sp10;
    Quat sp20;
    Quat sp30;
    Quat sp40;

    if (arg0->guns[0].cone != 0) {
        hal_VecCross(&sp10, &arg1->up, &arg1->fwd);
        if (arg2 == 0) {
            f32 spread = (f32)arg0->guns[0].cone * 0.35433072f;
            f32 r = (f32)(Rand_Next() & 0x7F);
            f32 div = 64.0f / spread;
            g_AiWobblePitch = (r - 64.0f) / div;
            g_AiWobbleRoll = ((f32)(Rand_Next() & 0x7F) - 64.0f) / div;
        }
        quat_from_unit_axis_angle(&sp30, &sp10, g_AiWobblePitch);
        quat_from_unit_axis_angle(&sp40, &arg1->up, g_AiWobbleRoll);
        hal_QuatMul(&sp40, &sp30, &sp20);
        quat_rotate_vector(&sp20, &arg1->fwd, &arg1->fwd);
        quat_rotate_vector(&sp20, &arg1->up, &arg1->up);
    }
}

u8 ai_check_line_of_fire_offset(s32 arg0, void *arg1, f32 arg2, s32 arg3, s32 arg4) {

    Body30 sp10;

    c_memcpy(&sp10, arg1, sizeof(Body30));
    sp10.pos.x += sp10.fwd.x * arg2;
    sp10.pos.y += sp10.fwd.y * arg2;
    sp10.pos.z += sp10.fwd.z * arg2;
    return ai_check_line_of_fire((AiRec *)arg0, &sp10, (AiGun *)arg3, (f32 *)arg4);
}

f32 ai_get_weapon_rate_scale(void *arg0) {
    return (*(f32 *)((s8 *)(arg0) + (0x14C)));
}

s32 ai_set_weapon_rate_scale(void *arg0, s32 arg1) {
    (*(s32 *)((s8 *)(arg0) + (0x14C))) = arg1;
    return 1;
}

u16 ai_fire_projectile(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, f32 arg5, f32 arg6) {
    MsgFire msg;
    u16 id;
    id = weapon_fire_projectile(arg1, *(u16 *)((u8 *)arg0 + 0x198), arg2, arg3, arg4, arg5, ai_get_weapon_rate_scale(arg0));
    if (arg6 >= 0.0f) {
        msg.f18 = arg6;
        msg.f1C = (arg6 == 0.0f) ? 2 : 1;
        msg.f0 = 2;
        actor_send_msg(id, 0xA, &msg);
    }
    return id;
}

s32 Ai_GetChoice(u8 *arg0, s32 arg1, u8 *arg2) {
    s32 count = 0;

    arg0++;
    while (*arg0 != 0) {
        if (*arg0 == '|') {
            arg0++;
            count++;
        } else if (arg0[1] == 0) {
            count++;
        }
        if (count == arg1) {
            while (*arg0 != 0 && *arg0 != '|') {
                *arg2++ = *arg0++;
            }
            *arg2 = 0;
            if (*arg0 != 0) {
                return arg1 + 1;
            }
            return 0;
        }
        arg0++;
    }
    return 0;
}

s32 Ai_GetRandomChoice(u8 *arg0, u8 *arg1) {
    extern s16 Rand_Next(void);

    if (*arg0 != 0) {
        s32 r;
        u8 *dst;
        u8 *p;
        u8 ch;
        s32 idx;
        s32 count;
        s32 ret;
        r = Rand_Next();
        dst = arg1;
        p = arg0;
        p++;
        ch = *p;
        idx = r % *arg0;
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
    *arg1 = 0;
    return 0;
}

s32 Ai_ReturnFalse(void) {
    return 0;
}

void Ai_CountMode1(void *arg0) {
    if (((u8) (*(u8 *)((s8 *)(arg0) + (0x15))) >> 6) == 2) {
        g_MissionStats.f_c++;
    }
}
