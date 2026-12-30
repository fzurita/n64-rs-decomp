/* Merged Pure-C TU: ovl0/rs3d/ai_flight_path (36 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"
#include "rs_types.h"

typedef enum RoamBoxSide {
    BOXSIDE_X0    = 1,
    BOXSIDE_X1    = 2,
    BOXSIDE_Z0    = 4,
    BOXSIDE_X0_Z0 = 5,
    BOXSIDE_X1_Z0 = 6,
    BOXSIDE_Z1    = 8,
    BOXSIDE_X0_Z1 = 9,
    BOXSIDE_X1_Z1 = 10
} RoamBoxSide;

typedef enum AiSenseProbe {
    AISENSE_PROBE_CENTER = 0,
    AISENSE_PROBE_LEFT   = 1,
    AISENSE_PROBE_RIGHT  = 2
} AiSenseProbe;

typedef enum GameEventMode {
    GAME_EVENT_COND  = 0,
    GAME_EVENT_TIMER = 1
} GameEventMode;

typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSenseGrid;
typedef struct {
    s32 type;
    f32 p0;
    f32 p1;
    s32 nameOff;
} PathBranch;
typedef struct {
    f32 param;
    u16 pad4;
    u16 link;
} PathEvEntry;
typedef struct {
    u16 cat;
    u16 actor;
} PathActorLink;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    s32 numPoints;
    F5_PTR_CELL(Vec3f) points;
    f32 length;
    s32 numEvents;
    F5_PTR_CELL(PathEvEntry) events;
    u8 pad30[0x10];
    s32 endCounter;
    s32 endDelta;
    s32 endFlag;
    s32 endFlagTo;
    s32 reversed;
    PathBranch branches[8];
    s32 numLinks;
    s32 linksOfs;
} PathDef;
typedef struct {
    LevelActor hdr;
    s32 needFlag;
    s32 needCounter;
    s32 needCount;
    s32 counter;
    s32 delta;
    s32 flag;
    s32 flagTo;
    union {
        struct {
            s32 a0;
            f32 a1;
            f32 a2;
            f32 a3;
            f32 a4;
            f32 a5;
        } note;
        struct {
            f32 value;
            s32 relative;
            f32 time;
        } change;
        struct {
            s32 leaveOutcome;
        } leave;
        struct {
            s32 mode1;
            s32 mode2;
            s32 actorName;
            s32 weapon;
            union {
                s32 i;
                f32 f;
            } damageScale;
        } target;
        struct {
            f32 time;
            s32 flag;
            s32 flagTo;
            s32 counter;
            s32 count;
        } wait;
        struct {
            s32 up;
            f32 time;
        } pitch;
        struct {
            s32 recordOfs;
        } record;
    } u;
} PathEv;
typedef struct {
    union {
        s32 i;
        f32 f;
        F5_PTR_CELL(u8) p;
        struct {
            u16 a0;
            u16 a2;
        } h;
    } a0;
    union {
        s32 i;
        f32 f;
    } a1;
    union {
        f32 w;
        struct {
            u8 b8;
            u8 b9;
            u8 b10;
            u8 b11;
        } b;
    } a2;
    f32 a3;
    f32 a4;
    f32 a5;
    u8 kind;
} AiPathEventMsg;
typedef struct {
    u8 pad0[0x3C];
    F5_PTR_CELL(F5Ptr32) zones;
} LevelActors;
typedef struct {
    LevelActor hdr;
    Vec3f size;
} AreaActor;
typedef struct {
    Vec3f goal;
    f32 turnRate;
    f32 curTurnRate;
    f32 speed;
    f32 timer;
    f32 wanderMin;
    f32 wanderVar;
    f32 waitMin;
    f32 waitVar;
    f32 wanderTurn;
    F5_PTR_CELL(AreaActor) area;
    u8 turning;
    u8 aligned;
} AiRoam;
typedef struct {
    Vec3f targetPos;
    Vec3f goal;
    f32 cruiseSpeed;
    f32 maxTurn;
    f32 speed;
    f32 turnRate;
    f32 targetDist;
    f32 escapeSpeed;
    f32 chaseSpeed;
    f32 skill;
    f32 behindTurn;
    f32 speedGoal;
    f32 speedTime;
    f32 speedRate;
    AiSenseGrid sense;
    Vec3f escapePoint;
    f32 escapeTime;
    f32 escapePitch;
    f32 escapeYaw;
    f32 escapeClear;
    f32 escapeTimer;
    s16 sameDirCount;
    s16 newDirCount;
    s8 escapeDir;
    s8 lastDir;
    u8 escaping;
    ObjFrame idleTarget;
    Vec3f areaPos;
    Vec3f areaCentre;
    Vec3f areaSize;
    s16 areaType;
    u16 padEE;
    u16 blockerId;
    s16 returning;
    f32 straightTime;
    f32 lastGoalDist;
    f32 escapeHold;
    f32 closeTimer;
} AiChase;
typedef struct {
    s32 nPoints;
    F5_PTR_CELL(Vec3f) points;
    F5_PTR_CELL(Vec3f) pointsEnd;
    Vec3f angles;
    Vec3f groundUp;
    F5_PTR_CELL(PathDef) def;
    F5_PTR_CELL(PathDef) next;
    f32 paramRate;
    f32 param;
    s32 laps;
    f32 groundHeight;
    s32 eventIdx;
    f32 eventParam;
    f32 tangentSmooth;
    f32 speed;
    f32 blendFrom;
    f32 targetSpeed;
    f32 blendDelta;
    f32 blendT;
    f32 blendRate;
    f32 maxVariance;
    f32 overrideVar;
    f32 variance;
    f32 varianceRate;
    f32 varianceTime;
    f32 bobStep;
    f32 rollStep;
    f32 bankScale;
    f32 bob;
    f32 bobGoal;
    f32 bobTimer;
    f32 bobT;
    f32 bobDelta;
    f32 bobFrom;
    f32 roll;
    f32 rollGoal;
    f32 rollTimer;
    f32 rollT;
    f32 rollDelta;
    f32 rollFrom;
    Vec3f prevVel;
    Quat turn;
    f32 turnLimit;
    Vec3f splinePos;
    f32 liftDist;
    f32 liftRoll;
    f32 offsetAngle;
    f32 offsetLen;
    f32 offsetT;
    f32 offsetRate;
    f32 pitchRate;
    f32 pitch;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 waitCounter;
    s32 waitCount;
    f32 waitTime;
} AiPath;
typedef union {
    AiPath path;
    AiRoam roam;
    AiChase chase;
} AiMoveUnion;
typedef struct {
    f32 cosLimit;
    f32 range;
    f32 playerCosLimit;
    f32 playerRange;
    f32 timer;
    F5_PTR_CELL(u8) actorName;
    u8 mode1;
    u8 mode2;
    u16 id;
    u16 group;
    u16 node;
    u8 active;
    u8 enabled;
    u8 idleOnly;
    u8 playerLock;
} AiTarget;
#define AI_MOVE(ai)   ((AiMoveUnion *)(ai)->moveRaw)
#define AI_TARGET(ai) ((AiTarget *)(ai)->targetRaw)
typedef struct {
    u16 flags;
    u8 pad_2[0x6];
    s32 slot;
} Camera;
typedef struct {
    F5_PTR_CELL(void) ptr;
    char name[0x20];
} Anim24;
typedef void (*DeferredCallCb)(void);
typedef struct {
    F5_FPTR_CELL(DeferredCallCb) cb;
    union {
        f32 timer;
        struct {
            u8 flagIdx;
            u8 flagVal;
            u8 cntIdx;
            u8 cntOp;
        } cond;
    } u;
    s32 cntVal;
    u8 mode;
    u8 suppressed;
    u8 active;
    u8 padF;
} DeferredCall;

extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern F5_PTR_CELL(LevelActors) g_TrigGrid;
extern F5_PTR_CELL(Camera) g_ViewCamera;
extern u16 g_ObjListSolid;
extern AiPathEventMsg g_AiPathEventMsg;
extern Anim24 g_AnimHandles[16];
extern DeferredCall g_DeferredCalls[48];
extern s32 g_HeightCache;

extern s32 Ai_GetChoice(void *, s32, void *);
extern s32 Ai_GetRandomChoice(void *, void *);
extern float fabsf(float);
extern s32 Rand_Next(void);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern f32 float_fmod_wrap(f32, f32);
extern f32 math_acos_via_asin_complement(f32);
extern f32 __cosf(f32);
extern s32 ai_set_weapon_rate_scale(void *, f32);
extern f32 math_scalar_util(f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void hal_MtxSetRotZ(Mat3x4 *, f32);
extern f32 __sinf(f32);
extern void Camera_SplineLookAtEx(AiPath *, Vec3 *, Vec3 *, Vec3 *, f32, f32, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern f32 World_GetHeightEx(f32, f32, void *, WorldHit *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern f32 AiMove_AvoidTerrain(Vec3 *, Vec3 *, u16, u16 *, f32, f32, f32 *, Vec3 *, u8, u8 *);
extern void pose_orthonormalize_clamp(ObjFrame *);
extern ObjFrame *Player_GetFrame(s32);
extern ObjFrame *Player_GetFrame2(s32);
extern u16 Player_GetObjId(s32);
extern f32 math_scalar_util_1(f32, f32);
extern u16 Weapon_FindTargetNear(void *, u16, f32, u16, u16, void *);
extern void * name_table_entry_walk(void *, const void *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern void *asset_load_file(const char *);
extern void asys_Relocate(void *);
extern s32 asys_Init(void);
extern void heap_free(void *);

extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern void basis_orthonormalize(ObjFrame *);
extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern void *Actor_Find(const void *);
extern u8 Ai_ReturnFalse(void *, s32);
extern void Camera_SplineLookAt(void *, void *, void *, void *, f32);
extern void *Obj_Get(u16);
extern void *Obj_GetFrame(u16);
extern s32 actor_send_msg(u16, u32, void *);
extern f64 fabs(f64);
extern void hal_MtxInverse(void *, void *);
extern void hal_MtxRotateVector(void *, void *, Vec3 *);
extern f32 hal_VecNormalize(Vec3 *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void quat_from_cardinal_axis_angle(void *, s32, f32);
extern f32 vec3_length(void *);

static inline u8 ai_branch_test_flag(AiRec *ai, s32 idx) {
    if (idx == 0) {
        return 1;
    }
    if (idx < 0x81) {
        return g_ScriptFlags[idx - 1] != 0;
    }
    return Ai_ReturnFalse(ai, idx);
}

u8 ai_path_select_next_branch(AiRec *ai, AiPath *path) {
    u8 nameBuf[0x40];
    PathBranch *b;
    s32 i;

    b = F5_PTR_GET(path->def, PathDef)->branches;
    i = 0;
    while (i < 8) {
        PathDef *cur = F5_PTR_GET(path->def, PathDef);
        void *target = F5_PTR(void, F5_PTR_ADDR(cur) + b->nameOff);

        switch (b->type) {
        case PATHCHOICE_LAPS:
            if (path->laps <= (s32)b->p0) {
                F5_PTR_SET(path->next, PathDef, F5_PTR_GET(path->def, PathDef));
                return 1;
            }
            break;
        case PATHCHOICE_FLAG:
            if (ai_branch_test_flag(ai, (s32)b->p0) == (u32)(s32)b->p1) {
                Ai_GetChoice(target, 0, nameBuf);
                F5_PTR_SET(path->next, PathDef, Actor_Find(nameBuf));
                path->laps = 0;
                return 1;
            }
            break;
        case PATHCHOICE_COUNTER:
            if ((s32)b->p0 > 0 && g_GameCounters[(s32)b->p0 - 1] >= (s32)b->p1) {
                Ai_GetChoice(target, 0, nameBuf);
                F5_PTR_SET(path->next, PathDef, Actor_Find(nameBuf));
                path->laps = 0;
                return 1;
            }
            break;
        case PATHCHOICE_RANDOM:
            Ai_GetRandomChoice(target, nameBuf);
            F5_PTR_SET(path->next, PathDef, Actor_Find(nameBuf));
            path->laps = 0;
            return 1;
        case PATHCHOICE_ALWAYS:
            Ai_GetChoice(target, 0, nameBuf);
            F5_PTR_SET(path->next, PathDef, Actor_Find(nameBuf));
            path->laps = 0;
            return 1;
        case PATHCHOICE_END:
            if ((s32)b->p0 == 1) {
                ai->applyFlags = 1;
            }
            return 0;
        case PATHCHOICE_TURN:
            Ai_GetChoice(target, 0, nameBuf);
            F5_PTR_SET(path->next, PathDef, Actor_Find(nameBuf));
            path->laps = 0;
            path->waitTime = b->p0;
            if (F5_PTR_GET(path->next, PathDef)->reversed == 1) {
                path->angles.z += 180.0f;
            }
            return 1;
        default:
            F5_PTR_SET(path->next, PathDef, cur);
            return 1;
        }
        b++;
        i++;
    }
    F5_PTR_SET(path->next, PathDef, F5_PTR_GET(path->def, PathDef));
    return 1;
}

void ai_path_update_turbulence(void *ai, AiPath *p, ObjFrame *body, f32 dt) {
    Quat q;
    Vec3 d;
    Vec3 bob;
    Vec3 dv;
    Vec3 vel;
    f32 goal;

    if (p->maxVariance != 0.0f || p->overrideVar != 0.0f || p->variance != 0.0f) {
        if (p->overrideVar != 0.0f) {
            goal = p->overrideVar;
        } else {
            goal = p->maxVariance;
        }
    if (p->variance != goal) {
        if (p->varianceRate == 0.0f) {
            if (p->varianceTime != 0.0f) {
                p->varianceRate = fabs(goal - p->variance) / p->varianceTime;
            } else {
                p->varianceRate = 100000.0f;
            }
        }
        if (p->variance < goal) {
            p->variance += p->varianceRate * dt;
            if (p->variance > goal - 0.01f) {
                p->variance = goal;
                p->varianceRate = 0.0f;
            }
        } else {
            p->variance -= p->varianceRate * dt;
            if (p->variance < goal + 0.01f) {
                p->variance = goal;
                p->varianceRate = 0.0f;
            }
        }
    }

    p->bobTimer -= dt;
    if (p->bobTimer <= 0.0f) {
        f32 step;
        p->bobTimer = 120.0f;
        step = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 160.0f) + 0.10000000149011612;
        if (p->bobDelta > 0.0f) {
            p->bobGoal -= step;
            if (p->bobGoal < 0.0f) {
                p->bobGoal = 0.0f;
            }
        } else {
            p->bobGoal += step;
            if (p->bobGoal > 1.0f) {
                p->bobGoal = 1.0f;
            }
        }
        p->bobT = 0.0f;
        p->bobFrom = p->bob;
        p->bobDelta = p->bobGoal - p->bobFrom;
    }
    if (p->bob != p->bobGoal) {
        p->bobT += p->bobStep * (p->speed * 0.25f);
        if (p->bobT >= 1.0f) {
            p->bob = p->bobGoal;
            p->bobTimer = 0.0f;
        } else {
            p->bob = p->bobFrom + (1.0f - __cosf(p->bobT * 3.1415927f)) * 0.5f * p->bobDelta;
        }
    } else {
        p->bobTimer = 0.0f;
    }

    p->rollTimer -= dt;
    if (p->rollTimer <= 0.0f) {
        f32 delta;
        f32 end;
        f32 ten = 10.0f;
        p->rollTimer = 120.0f;
        if (p->rollDelta < 0.0f) {
            delta = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.3764706f) + ten;
        } else {
            delta = -(fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.3764706f) + ten);
        }
        delta *= p->speed * 0.25f;
        p->rollGoal = float_fmod_wrap(p->roll + delta + 360.0f, 360.0f);
        p->rollT = 0.0f;
        p->rollFrom = p->roll;
        delta = fabsf(p->rollGoal - p->rollFrom);
        if (delta > 180.0f) {
            delta = 360.0f - delta;
        }
        end = float_fmod_wrap(p->rollFrom + delta, 360.0f);
        if (end < p->rollGoal - 1.0f || end > p->rollGoal + 1.0f) {
            delta = -delta;
        }
        p->rollDelta = delta;
    }
    if (p->roll != p->rollGoal) {
        p->rollT += p->rollStep;
        if (p->rollT >= 1.0f) {
            p->roll = p->rollGoal;
            p->rollTimer = 0.0f;
        } else {
            p->roll = p->rollFrom + (1.0f - __cosf(p->rollT * 3.1415927f)) * 0.5f * p->rollDelta;
        }
    } else {
        p->rollTimer = 0.0f;
    }
    p->roll = float_fmod_wrap(p->roll, 360.0f);

    bob.x = 0.0f;
    bob.y = __cosf(p->bob * 3.1415927f) * p->variance * 0.25f;
    {
        f32 bank = p->angles.z * (p->bankScale * (p->speed * 0.25f));
        if (bank < 90.0f) {
            bob.y *= __cosf(bank * 0.017453292f);
        } else {
            bob.y = 0.0f;
        }
    }
    bob.y *= p->speed * 0.25f;
    bob.z = 0.0f;
    quat_from_unit_axis_angle(&q, &body->fwd, -p->roll);
    quat_rotate_vector(&q, &bob, &d);
    body->pos.x += d.x;
    body->pos.y += d.y;
    body->pos.z += d.z;

    vel.x = body->vel.x + d.x;
    vel.y = body->vel.y + d.y;
    vel.z = body->vel.z + d.z;
    dv.x = vel.x - p->prevVel.x;
    dv.y = vel.y - p->prevVel.y;
    dv.z = vel.z - p->prevVel.z;
    p->prevVel.x = vel.x;
    p->prevVel.y = vel.y;
    p->prevVel.z = vel.z;
    if (vec3_length(&vel) > 0.00001f && vec3_length(&dv) > 0.00001f) {
        Vec3 axis;
        Quat t;
        Quat s;
        f32 a;

        hal_VecNormalize(&vel);
        hal_VecNormalize(&dv);
        hal_VecCross(&axis, &dv, &body->fwd);
        a = math_acos_via_asin_complement(three_component_dot_product(&vel, &body->fwd)) * 57.29578f;
        a *= p->speed * 0.25f;
        quat_from_unit_axis_angle(&t, &axis, -a);
        if (a > p->turnLimit) {
            quat_slerp_step(&p->turn, &t, p->turnLimit / a, &s);
            t = s;
        }
        p->turn = t;
        quat_rotate_vector(&t, &body->fwd, &dv);
        body->fwd = dv;
        quat_rotate_vector(&t, &body->up, &dv);
        body->up = dv;
        basis_orthonormalize(body);
    }
    } else {
        quat_from_cardinal_axis_angle(&p->turn, 2, 0.0f);
        p->prevVel.x = 0.0f;
        p->prevVel.y = 0.0f;
        p->prevVel.z = 0.0f;
    }
}

static inline u8 ai_event_test_flag(AiRec *ai, s32 flag) {
    if (flag < 0x81) {
        return g_ScriptFlags[flag - 1] != 0;
    }
    return Ai_ReturnFalse(ai, flag);
}

u8 ai_path_trigger_event(AiRec *ai, void *evPtr) {
    AiPathEventMsg m;
    PathEv *ev = (PathEv *)evPtr;

    if (ev->needFlag != 0 && ai_event_test_flag(ai, ev->needFlag) == 0) {
        return 0;
    }
    if (ev->needCounter != 0 && g_GameCounters[ev->needCounter - 1] < ev->needCount) {
        return 0;
    }
    if (ev->flag != 0) {
        g_ScriptFlags[ev->flag - 1] = (u8)ev->flagTo;
    }
    if (ev->counter != 0) {
        g_GameCounters[ev->counter - 1] += ev->delta;
    }

    switch (((PathEv *)evPtr)->hdr.baseType) {
    case PATHEV_NOTE: {
        PathEv *e = (PathEv *)evPtr;
        m.kind = 0;
        m.a0.i = e->u.note.a0;
        m.a1.f = e->u.note.a1;
        m.a2.w = e->u.note.a2;
        m.a3 = e->u.note.a3;
        m.a4 = e->u.note.a4;
        m.a5 = e->u.note.a5;
        actor_send_msg(ai->myId, 9, &m);
        break;
    }
    case PATHEV_SPEED: {
        PathEv *e = (PathEv *)evPtr;
        if (!(ai->moveFlags & 0x20)) {
            AiPath *p = &AI_MOVE(ai)->path;
            if (e->u.change.relative != 0) {
                p->targetSpeed = p->speed * e->u.change.value;
            } else {
                p->targetSpeed = e->u.change.value;
            }
            if (p->targetSpeed <= 0.0f) {
                p->targetSpeed = 0.1f;
            }
            p->blendFrom = p->speed;
            p->blendDelta = p->targetSpeed - p->speed;
            if (p->blendDelta != 0.0f) {
                p->blendT = 0.0f;
                if (e->u.change.time > 0.0f) {
                    p->blendRate = 1.0f / e->u.change.time;
                } else {
                    p->speed = p->targetSpeed;
                    p->paramRate = p->speed / F5_PTR_GET(p->def, PathDef)->length;
                }
            }
        }
        break;
    }
    case PATHEV_VARIANCE: {
        if (!(ai->moveFlags & 0x20)) {
            PathEv *e = (PathEv *)evPtr;
            if (e->u.change.relative == 0) {
                AI_MOVE(ai)->path.maxVariance = e->u.change.value * 0.25f;
            } else {
                AI_MOVE(ai)->path.maxVariance *= e->u.change.value * 0.25f;
            }
            AI_MOVE(ai)->path.varianceTime = e->u.change.time;
        }
        break;
    }
    case PATHEV_LEAVE: {
        PathEv *e = (PathEv *)evPtr;
        if (e->u.leave.leaveOutcome != 0) {
            ai->applyFlags = 1;
        }
        ai->leftByPath = 1;
        break;
    }
    case PATHEV_TARGET: {
        PathEv *e = (PathEv *)evPtr;
        u8 *name;
        AI_TARGET(ai)->mode1 = (u8)e->u.target.mode1;
        AI_TARGET(ai)->mode2 = (u8)e->u.target.mode2;
        ai_set_weapon_rate_scale(ai, e->u.target.damageScale.f);
        name = F5_PTR(u8, (u32)e->u.target.actorName + F5_PTR_ADDR(evPtr));
        if (*name == 0 || *name == '-') {
            F5_PTR_SET(AI_TARGET(ai)->actorName, u8, NULL);
        } else {
            F5_PTR_SET(AI_TARGET(ai)->actorName, u8, name);
        }
        AI_TARGET(ai)->timer = 0.0f;
        m.kind = 4;
        m.a0.i = e->u.target.weapon;
        m.a1.f = e->u.target.damageScale.f;
        actor_send_msg(ai->myId, 9, &m);
        break;
    }
    case PATHEV_WAIT: {
        if (!(ai->moveFlags & 0x20)) {
            PathEv *e = (PathEv *)evPtr;
            m.kind = 1;
            m.a0.f = e->u.wait.time;
            if (e->u.wait.flag != 0 && (s32)g_ScriptFlags[e->u.wait.flag - 1] == e->u.wait.flagTo) {
                m.a2.b.b9 = 0;
                m.a2.b.b10 = 0;
            } else {
                m.a2.b.b9 = (u8)e->u.wait.flag;
                m.a2.b.b10 = (u8)e->u.wait.flagTo;
            }
            if (e->u.wait.counter != 0 && g_GameCounters[e->u.wait.counter - 1] >= e->u.wait.count) {
                m.a2.b.b8 = 0;
                m.a1.i = 0;
            } else {
                m.a2.b.b8 = (u8)e->u.wait.counter;
                m.a1.i = e->u.wait.count;
            }
            if (m.a0.f != 0.0f || m.a2.b.b8 != 0 || m.a2.b.b9 != 0) {
                actor_send_msg(ai->myId, 9, &m);
            }
        }
        break;
    }
    case PATHEV_PITCH: {
        PathEv *e = (PathEv *)evPtr;
        if (e->u.pitch.up != 0) {
            AI_MOVE(ai)->path.pitchRate = 1.0f / e->u.pitch.time;
            AI_MOVE(ai)->path.pitch = 0.0f;
        } else {
            AI_MOVE(ai)->path.pitchRate = -1.0f / e->u.pitch.time;
            AI_MOVE(ai)->path.pitch = 1.0f;
        }
        break;
    }
    case PATHEV_RECORD: {
        PathEv *e = (PathEv *)evPtr;
        g_AiPathEventMsg.kind = 7;
        F5_PTR_SET(g_AiPathEventMsg.a0.p, u8, F5_PTR(u8, (u32)e->u.record.recordOfs + F5_PTR_ADDR(evPtr)));
        return 1;
    }
    }
    return 0;
}

#define AI_PATH_FOLLOW_GROUND(path_, body_, normal_, dt_) { \
    Vec3 v_; \
    Quat q_; \
    f32 a_ = math_acos_via_asin_complement(three_component_dot_product(&(path_)->groundUp, (normal_))) * 57.29578f; \
    if (a_ > 0.0001f) { \
        f32 limit_ = (dt_) * 30.0f; \
        if (a_ > limit_) { \
            a_ = limit_; \
        } \
        hal_VecCross(&v_, &(path_)->groundUp, (normal_)); \
        drive_trig_pair_step(&q_, &v_, a_); \
        quat_rotate_vector(&q_, &(path_)->groundUp, &v_); \
        (path_)->groundUp = v_; \
    } else { \
        (path_)->groundUp = *(normal_); \
    } \
    a_ = math_acos_via_asin_complement(three_component_dot_product(&(path_)->groundUp, &(body_)->up)) * 57.29578f; \
    if (a_ > 0.0001f) { \
        hal_VecCross(&v_, &(body_)->up, &(path_)->groundUp); \
        drive_trig_pair_step(&q_, &v_, a_); \
        quat_rotate_vector(&q_, &(body_)->fwd, &v_); \
        (body_)->fwd = v_; \
        quat_rotate_vector(&q_, &(body_)->up, &v_); \
        (body_)->up = v_; \
    } \
}
s32 ai_path_update(AiRec *ai, f32 dt) {
    Mat3x4 m;
    Vec3 prev;
    AiPathEventMsg msg;
    AiPath *sp = &AI_MOVE(ai)->path;
    ObjFrame *body = Obj_GetFrame(ai->myId);
    u8 holding = 0;
    u8 eventFired = 0;

    prev = sp->splinePos;

    if (sp->waitTime != 0.0f || sp->waitFlag != 0 || sp->waitCounter != 0) {
        if (sp->waitTime > 0.0f) {
            sp->waitTime -= dt;
            if (sp->waitTime > 0.0f) {
                holding = 1;
                goto after_advance;
            }
            sp->waitTime = 0.0f;
        }
        if (sp->waitFlag != 0 && g_ScriptFlags[sp->waitFlag - 1] != sp->waitFlagValue) {
            holding = 1;
            goto after_advance;
        }
        if (sp->waitCounter != 0 && g_GameCounters[sp->waitCounter - 1] < sp->waitCount) {
            holding = 1;
            goto after_advance;
        }
        if (ai->moveFlags & 2) {
            sp->waitCounter = 0;
            sp->waitFlag = 0;
            msg.kind = 3;
            actor_send_msg(ai->myId, 9, &msg);
        }
    }

    if (sp->speed != sp->targetSpeed) {
        sp->blendT += sp->blendRate * dt;
        if (sp->blendT >= 1.0f) {
            sp->speed = sp->targetSpeed;
        } else {
            sp->speed = sp->blendFrom + __sinf(sp->blendT * 3.1415927f * 0.5f) * sp->blendDelta;
        }
        sp->paramRate = sp->speed / F5_PTR_GET(sp->def, PathDef)->length;
        if (ai->moveFlags & 1) {
            msg.kind = 2;
            msg.a0.f = sp->speed;
            actor_send_msg(ai->myId, 9, &msg);
        }
    }

    sp->param += sp->paramRate * dt;
    if (sp->param > 1.0f) {
        PathDef *def = F5_PTR_GET(sp->def, PathDef);
        f32 roll;
        sp->laps++;
        if (def->endCounter != 0) {
            g_GameCounters[def->endCounter - 1] += def->endDelta;
        }
        if (def->endFlag != 0) {
            g_ScriptFlags[def->endFlag - 1] = (u8)def->endFlagTo;
        }
        if (!ai_path_select_next_branch(ai, sp)) {
            ai->ownsObject = 1;
            return 0;
        }
        sp->param = ((sp->param - 1.0f) / sp->paramRate) * (sp->speed / F5_PTR_GET(sp->next, PathDef)->length);
        sp->paramRate = sp->speed / F5_PTR_GET(sp->next, PathDef)->length;
        F5_PTR_SET(sp->def, PathDef, F5_PTR_GET(sp->next, PathDef));
        F5_PTR_SET(sp->next, PathDef, NULL);
        sp->nPoints = F5_PTR_GET(sp->def, PathDef)->numPoints;
        F5_PTR_SET(sp->points, Vec3f, F5_PTR_GET(F5_PTR_GET(sp->def, PathDef)->points, Vec3f));
        F5_PTR_SET(sp->pointsEnd, Vec3f, F5_PTR_GET(F5_PTR_GET(sp->def, PathDef)->points, Vec3f) + sp->nPoints);
        roll = sp->angles.z;
        Camera_SplineLookAt(sp, &F5_PTR_GET(sp->def, PathDef)->pos, &sp->splinePos, &sp->angles, sp->param);
        sp->angles.z = roll;
        if (Obj_Get(ai->myId) != NULL) {
            ModelInst *inst = F5_PTR_GET(((GameObj *)Obj_Get(ai->myId))->inst, ModelInst);
            if (inst != NULL) {
                inst->flags &= 0xFC7F;
            }
        }
        sp->eventIdx = 0;
        if (F5_PTR_GET(sp->def, PathDef)->numEvents != 0) {
            sp->eventParam = F5_PTR_GET(F5_PTR_GET(sp->def, PathDef)->events, PathEvEntry)[0].param;
        } else {
            sp->eventParam = 10.0f;
        }
    }

after_advance:
    Camera_SplineLookAtEx(sp, &F5_PTR_GET(sp->def, PathDef)->pos, &sp->splinePos, &sp->angles, sp->tangentSmooth, 1.0f, sp->param);
    body->vel.x = (sp->splinePos.x - prev.x) / dt;
    body->vel.y = (sp->splinePos.y - prev.y) / dt;
    body->vel.z = (sp->splinePos.z - prev.z) / dt;
    hal_MtxSetRotZ(&m, sp->angles.z);
    sincos_rotate_buffer_scaled(&m, sp->angles.x);
    rot_matrix_angle_neg_call(&m, sp->angles.y);
    body->up.x = m.m[1];
    body->up.y = m.m[4];
    body->up.z = m.m[7];
    body->fwd.x = m.m[2];
    body->fwd.y = m.m[5];
    body->fwd.z = m.m[8];

    if (ai->moveFlags & 8) {
        Vec3 v = { 0.0f, 1.0f, 0.0f };
        Vec3 side;
        Vec3 level;
        Quat q;

        hal_VecCross(&side, &body->up, &body->fwd);
        hal_VecCross(&level, &v, &side);
        hal_VecNormalize(&level);
        hal_VecCross(&v, &side, &level);
        hal_VecNormalize(&v);
        quat_from_unit_axis_angle(&q, &side, math_scalar_util(three_component_dot_product(&body->fwd, &v)) * 57.29578f);
        quat_rotate_vector(&q, &body->up, &v);
        body->up = v;
        quat_rotate_vector(&q, &body->fwd, &v);
        body->fwd = v;
    }

    if (sp->param >= sp->eventParam) {
        PathDef *def = F5_PTR_GET(sp->def, PathDef);
        s32 linksOff = def->linksOfs + 0xD4;
        PathActorLink *links = F5_PTR(PathActorLink, F5_PTR_ADDR(def) + linksOff);
        u16 linkIdx = F5_PTR_GET(F5_PTR_GET(sp->def, PathDef)->events, PathEvEntry)[sp->eventIdx].link;
        eventFired = ai_path_trigger_event(ai, F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActors)->zones, F5Ptr32), links[linkIdx].actor, void));
        sp->eventIdx++;
        if (sp->eventIdx < F5_PTR_GET(sp->def, PathDef)->numEvents) {
            sp->eventParam = F5_PTR_GET(F5_PTR_GET(sp->def, PathDef)->events, PathEvEntry)[sp->eventIdx].param;
        } else {
            sp->eventParam = 10.0f;
        }
    }

    if (sp->liftDist > 0.0f) {
        Vec3 d;
        Vec3 v;
        Quat q;

        v.x = 0.0f;
        v.y = sp->liftDist * 0.25f;
        v.z = 0.0f;
        quat_from_unit_axis_angle(&q, &body->fwd, -sp->liftRoll);
        quat_rotate_vector(&q, &v, &d);
        body->pos.x = sp->splinePos.x + d.x;
        body->pos.y = sp->splinePos.y + d.y;
        body->pos.z = sp->splinePos.z + d.z;
    } else {
        body->pos = sp->splinePos;
    }

    if (sp->offsetLen > 0.0f) {
        sp->offsetT += dt * sp->offsetRate;
        if (sp->offsetT < 1.0f) {
            Vec3 v;
            Quat q;

            v.z = 0.0f;
            v.x = 0.0f;
            v.y = -sp->offsetLen * (1.0f - (__cosf(2.0f * sp->offsetT * 3.1415927f) + 1.0f) * 0.5f);
            quat_from_unit_axis_angle(&q, &body->fwd, sp->offsetAngle);
            quat_rotate_vector(&q, &v, &v);
            body->pos.x += v.x;
            body->pos.y += v.y;
            body->pos.z += v.z;
            if (World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL) < body->pos.y) {
                HitMsg hit;
                hit.sourceId = 0xFFFF;
                hit.shooterId = 0xFFFF;
                hit.type = 7;
                hit.damage = 0xFFFF;
                F5_PTR_SET(hit.pos, void, NULL);
                actor_send_msg(ai->myId, 5, &hit);
            }
        } else {
            sp->offsetLen = 0.0f;
        }
    }

    if (!holding) {
        ai_path_update_turbulence(ai, sp, body, dt);
    }

    if (sp->pitch != 0.0f || sp->pitchRate != 0.0f) {
        Vec3 v;
        Quat q;

        if (sp->pitchRate > 0.0f) {
            sp->pitch += sp->pitchRate * dt;
            if (sp->pitch > 1.0f) {
                sp->pitch = 1.0f;
                sp->pitchRate = 0.0f;
            }
        } else if (sp->pitchRate < 0.0f) {
            sp->pitch += sp->pitchRate * dt;
            if (sp->pitch < 0.0f) {
                sp->pitch = 0.0f;
                sp->pitchRate = 0.0f;
            }
        }
        hal_VecCross(&v, &body->up, &body->fwd);
        if (F5_PTR_GET(sp->def, PathDef)->reversed == 0) {
            quat_from_unit_axis_angle(&q, &v, math_acos_via_asin_complement(__cosf(sp->pitch * 3.1415927f)) * 57.29578f * 0.5f);
        } else {
            quat_from_unit_axis_angle(&q, &v, -math_acos_via_asin_complement(__cosf(sp->pitch * 3.1415927f)) * 57.29578f * 0.5f);
        }
        quat_rotate_vector(&q, &body->fwd, &v);
        body->fwd = v;
        quat_rotate_vector(&q, &body->up, &v);
        body->up = v;
    }

    if (eventFired != 0) {
        actor_send_msg(ai->myId, 9, &g_AiPathEventMsg);
        return 1;
    }

    if (ai->moveFlags & 4) {
        if (!(ai->moveFlags & 0x10)) {
            body->pos.y = World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL) - sp->groundHeight * 0.25f;
        } else {
            WorldHit hit;
            body->pos.y = World_GetHeightEx(body->pos.x, body->pos.z, &g_HeightCache, &hit) - sp->groundHeight * 0.25f;
            AI_PATH_FOLLOW_GROUND(sp, body, &hit.normal, dt)
        }
    } else if (ai->moveFlags & 0x10) {
        WorldHit hit;
        World_GetHeightEx(body->pos.x, body->pos.z, &g_HeightCache, &hit);
        AI_PATH_FOLLOW_GROUND(sp, body, &hit.normal, dt)
    }

    return 0;
}

void ai_wander_sphere_update(AiRec *ai, f32 dt) {
    Vec3 off;
    Vec3 dir;
    Quat q;
    Vec3 axis;
    AiRoam *r = &AI_MOVE(ai)->roam;
    ObjFrame *body = Obj_GetFrame(ai->myId);
    f32 len;
    f32 angle;
    f32 maxStep;

    {
        f32 t = 1.0f;
        off.x = (body->pos.x + body->vel.x * t) - F5_PTR_GET(r->area, AreaActor)->hdr.pos.x;
        off.y = (body->pos.y + body->vel.y * t) - F5_PTR_GET(r->area, AreaActor)->hdr.pos.y;
        off.z = (body->pos.z + body->vel.z * t) - F5_PTR_GET(r->area, AreaActor)->hdr.pos.z;
    }
    len = vec3_length(&off);
    if (len == 0.0f) {
        len = 1.0f;
    }
    dir.x = off.x / len;
    dir.y = off.y / len;
    dir.z = off.z / len;
    angle = math_acos_via_asin_complement(three_component_dot_product(&dir, &body->fwd)) * 57.29578f;
    len = vec3_length(&off);
    if (len >= F5_PTR_GET(r->area, AreaActor)->hdr.euler.x) {
        if (r->turning == 0) {
            if (r->aligned == 0) {
                quat_from_unit_axis_angle(&q, &dir, 180.0f);
                quat_rotate_vector(&q, &body->fwd, &dir);
                r->goal.x = -dir.x;
                r->goal.y = -dir.y;
                r->goal.z = -dir.z;
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            } else if (angle < 112.5f) {
                hal_VecCross(&axis, &dir, &body->fwd);
                drive_trig_pair_step(&q, &axis, 180.0f - angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            }
        } else if (len >= F5_PTR_GET(r->area, AreaActor)->hdr.euler.x + 0.25f) {
            r->turning = 0;
            r->aligned = 0;
        }
    } else {
        if (r->waitMin != 0.0f) {
            r->timer -= dt;
            if (r->turning == 0 && r->timer <= 0.0f) {
                r->timer = r->waitMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->waitVar)));
                angle = r->wanderMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->wanderVar)));
                quat_from_unit_axis_angle(&q, &body->up, (Rand_Next() & 1) ? angle : -angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->curTurnRate = r->wanderTurn;
            }
        }
        r->aligned = 0;
    }

    maxStep = r->curTurnRate * 30.0f * dt;
    if ((ai->moveFlags & 4) != 0) {
        r->goal.y = 0.0f;
        hal_VecNormalize(&r->goal);
    }
    if (r->turning != 0) {
        angle = math_acos_via_asin_complement(three_component_dot_product(&r->goal, &body->fwd)) * 57.29578f;
        if (angle > 0.01f) {
            hal_VecCross(&axis, &body->fwd, &r->goal);
            if (angle > maxStep) {
                angle = maxStep;
            }
            drive_trig_pair_step(&q, &axis, angle);
            quat_rotate_vector(&q, &body->fwd, &dir);
            body->fwd = dir;
            quat_rotate_vector(&q, &body->up, &dir);
            body->up = dir;
            basis_orthonormalize(body);
        } else {
            body->fwd = r->goal;
            r->turning = 0;
            r->aligned = 1;
        }
    }
    body->vel.x = body->fwd.x * r->speed;
    body->vel.y = body->fwd.y * r->speed;
    body->vel.z = body->fwd.z * r->speed;
    body->pos.x += body->vel.x * dt;
    body->pos.y += body->vel.y * dt;
    body->pos.z += body->vel.z * dt;
    if ((ai->moveFlags & 4) != 0) {
        body->pos.y = World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL);
    }
}

void ai_wander_box_update(AiRec *ai, f32 dt) {
    Vec3 off;
    Vec3 dir;
    Vec3 normal;
    Quat q;
    Vec3 axis;
    AiRoam *r = &AI_MOVE(ai)->roam;
    ObjFrame *body = Obj_GetFrame(ai->myId);
    s32 out;
    f32 angle;
    f32 maxStep;

    {
        f32 t = 1.0f;
        off.x = (body->pos.x + body->vel.x * t) - F5_PTR_GET(r->area, AreaActor)->hdr.pos.x;
        off.y = (body->pos.y + body->vel.y * t) - F5_PTR_GET(r->area, AreaActor)->hdr.pos.y;
        off.z = (body->pos.z + body->vel.z * t) - F5_PTR_GET(r->area, AreaActor)->hdr.pos.z;
    }
    dir.x = body->pos.x - (F5_PTR_GET(r->area, AreaActor)->hdr.pos.x + F5_PTR_GET(r->area, AreaActor)->size.x * 0.5f);
    dir.y = body->pos.y - (F5_PTR_GET(r->area, AreaActor)->hdr.pos.y + F5_PTR_GET(r->area, AreaActor)->size.y * 0.5f);
    dir.z = body->pos.z - (F5_PTR_GET(r->area, AreaActor)->hdr.pos.z + F5_PTR_GET(r->area, AreaActor)->size.z * 0.5f);
    hal_VecNormalize(&dir);

    out = 0;
    if (off.x < 0.0f) {
        out = 1;
    } else if (off.x > F5_PTR_GET(r->area, AreaActor)->size.x) {
        out = 2;
    }
    if (off.z < 0.0f) {
        out |= 4;
    } else if (off.z > F5_PTR_GET(r->area, AreaActor)->size.z) {
        out |= 8;
    }

    if (out != 0) {
        normal.y = 0.0f;
        switch (out) {
        case BOXSIDE_X0:
            normal.z = 0.0f;
            normal.x = 1.0f;
            break;
        case BOXSIDE_X1:
            normal.z = 0.0f;
            normal.x = -1.0f;
            break;
        case BOXSIDE_X0_Z0:
            normal.z = 0.70710677f;
            normal.x = 0.70710677f;
            break;
        case BOXSIDE_X1_Z0:
            normal.x = -0.70710677f;
            normal.z = 0.70710677f;
            break;
        case BOXSIDE_Z0:
            normal.x = 0.0f;
            normal.z = 1.0f;
            break;
        case BOXSIDE_Z1:
            normal.x = 0.0f;
            normal.z = -1.0f;
            break;
        case BOXSIDE_X0_Z1:
            normal.x = 0.70710677f;
            normal.z = -0.70710677f;
            break;
        case BOXSIDE_X1_Z1:
            normal.z = -0.70710677f;
            normal.x = -0.70710677f;
            break;
        }
        angle = math_acos_via_asin_complement(three_component_dot_product(&dir, &body->fwd)) * 57.29578f;
        if (r->turning == 0) {
            if (r->aligned == 0) {
                quat_from_unit_axis_angle(&q, &normal, 180.0f);
                quat_rotate_vector(&q, &body->fwd, &dir);
                r->goal.x = -dir.x;
                r->goal.y = -dir.y;
                r->goal.z = -dir.z;
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            } else if (angle < 112.5f) {
            reaim:
                hal_VecCross(&axis, &dir, &body->fwd);
                drive_trig_pair_step(&q, &axis, 180.0f - angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            }
        } else if (off.x < -0.25f || off.x > F5_PTR_GET(r->area, AreaActor)->size.x + 0.25f || off.z < -0.25f || off.z > F5_PTR_GET(r->area, AreaActor)->size.z + 0.25f) {
            goto reaim;
        }
    } else {
        if (r->waitMin != 0.0f) {
            r->timer -= dt;
            if (r->turning == 0 && r->timer <= 0.0f) {
                r->timer = r->waitMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->waitVar)));
                angle = r->wanderMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->wanderVar)));
                quat_from_unit_axis_angle(&q, &body->up, (Rand_Next() & 1) ? angle : -angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->curTurnRate = r->wanderTurn;
            }
        }
        r->aligned = 0;
    }

    maxStep = r->curTurnRate * 30.0f * dt;
    if ((ai->moveFlags & 4) != 0) {
        r->goal.y = 0.0f;
        hal_VecNormalize(&r->goal);
    }
    if (r->turning != 0) {
        angle = math_acos_via_asin_complement(three_component_dot_product(&r->goal, &body->fwd)) * 57.29578f;
        if (angle > 0.01f) {
            hal_VecCross(&axis, &body->fwd, &r->goal);
            if (angle > maxStep) {
                angle = maxStep;
            }
            drive_trig_pair_step(&q, &axis, angle);
            quat_rotate_vector(&q, &body->fwd, &dir);
            body->fwd = dir;
            quat_rotate_vector(&q, &body->up, &dir);
            body->up = dir;
            basis_orthonormalize(body);
        } else {
            body->fwd = r->goal;
            r->turning = 0;
            r->aligned = 1;
        }
    }
    body->vel.x = body->fwd.x * r->speed;
    body->vel.y = body->fwd.y * r->speed;
    body->vel.z = body->fwd.z * r->speed;
    body->pos.x += body->vel.x * dt;
    body->pos.y += body->vel.y * dt;
    body->pos.z += body->vel.z * dt;
    if ((ai->moveFlags & 4) != 0) {
        body->pos.y = World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL);
    }
}

s32 AiMove_StartFollow(AiRec *ai, const u8 *areaName, f32 cruiseSpeed, f32 turnRate, s32 skillLevel) {
    AiChase *s0 = &AI_MOVE(ai)->chase;
    AiSenseGrid *s2 = &AI_MOVE(ai)->chase.sense;
    f32 clampedTurn = turnRate;
    f32 scale;
    ai->moveMode = 4;
    if (*areaName != 0) {
        AreaActor *act = Actor_Find(areaName);
        if (act != NULL) {
            switch (act->hdr.noHealth) {
            case ACTORCAT_BOX:
                s0->areaType = 1;
                AI_MOVE(ai)->chase.areaPos = act->hdr.pos;
                AI_MOVE(ai)->chase.areaSize = act->size;
                s0->areaCentre.x = act->hdr.pos.x + act->size.x * 0.5f;
                s0->areaCentre.y = act->hdr.pos.y + act->size.y * 0.5f;
                s0->areaCentre.z = act->hdr.pos.z + act->size.z * 0.5f;
                goto done_area;
            case ACTORCAT_SPHERE:
                s0->areaType = 2;
                AI_MOVE(ai)->chase.areaPos = act->hdr.pos;
                s0->areaSize.x = act->hdr.euler.x;
                s0->areaCentre.x = s0->areaPos.x;
                s0->areaCentre.z = s0->areaPos.z;
                s0->areaCentre.y = s0->areaPos.y - s0->areaSize.x * 0.5f;
                goto done_area;
            }
        }
    }
    {
        Vec3 *pos = Obj_GetFrame(ai->myId);
        s0->areaCentre = *pos;
        s0->areaPos = s0->areaCentre;
        s0->areaType = 0;
    }
done_area:
    s0->idleTarget.pos = s0->areaCentre;
    s0->idleTarget.fwd.x = 0.0f;
    s0->idleTarget.fwd.y = 0.0f;
    s0->idleTarget.up.x = 0.0f;
    s0->idleTarget.up.z = 0.0f;
    s0->idleTarget.vel.x = 0.0f;
    s0->idleTarget.vel.y = 0.0f;
    s0->idleTarget.vel.z = 0.0f;
    s0->escaping = 0;
    s0->cruiseSpeed = cruiseSpeed;
    s0->speed = cruiseSpeed;
    s0->speedGoal = cruiseSpeed;
    s0->escapeSpeed = 0.0f;
    s0->chaseSpeed = 0.0f;
    s0->idleTarget.fwd.z = 1.0f;
    s0->idleTarget.up.y = 1.0f;
    if (clampedTurn < 10.0f) {
        clampedTurn = 10.0f;
    }
    if (clampedTurn > 180.0f) {
        clampedTurn = 180.0f;
    }
    scale = (f32)skillLevel / 10.0f;
    s0->maxTurn = clampedTurn;
    s0->turnRate = clampedTurn;
    s0->skill = 1.0f - scale;
    if (s0->skill < 0.1f) {
        s0->skill = 0.1f;
    }
    s0->lastGoalDist = 10000000.0f;
    s0->targetDist = 10000000.0f;
    s0->straightTime = 0.0f;
    s0->returning = 0;
    s0->behindTurn = scale + 1.0f;
    s2->yawSpread = 11.25f;
    s2->pitchSpread = 22.5f;
    s2->range = s0->skill * 5.0f;
    if (s2->range < 1.8f) {
        s2->range = 1.0f;
    }
    s2->minClear = s0->skill + s0->skill;
    if (s2->minClear < 1.0f) {
        s2->minClear = 0.4f;
    }
    s0->closeTimer = 0.0f;
    mem_fill_byte_fast(s2->grid, 0xFF, 0x15);
    return 1;
}

void AiMove_SenseHit(s32 probe, Vec3 *n, f32 dist, AiSenseGrid *s) {
    f32 dirs[8];
    f32 range = s->range;
    f32 toByte = 255.0f / range;
    f32 k;

    k = (1.0f - (math_scalar_util(n->z) / 1.5707964f)) * dist;
    dirs[0] = dist + k;
    if (dirs[0] < 0.0f) {
        dirs[0] = 0.0f;
    }
    if (dirs[0] > range) {
        dirs[0] = range;
    }
    dirs[4] = dist - k;
    if (dirs[4] < 0.0f) {
        dirs[4] = 0.0f;
    }
    if (dirs[4] > range) {
        dirs[4] = range;
    }
    k = (math_scalar_util(n->x) / 1.5707964f) * (range - dist);
    dirs[6] = dist + k;
    dirs[2] = dist - k;

    switch (probe) {
    case AISENSE_PROBE_CENTER:
        s->grid[3][0] = (u8)(dirs[0] * toByte);
        s->grid[3][2] = (u8)(dirs[4] * toByte);
        if (s->grid[1][1] == 0xFF) {
            s->grid[2][1] = (u8)(dirs[6] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[1][1] + (f32)s->grid[3][1]) * 0.5f);
        }
        if (s->grid[5][1] == 0xFF) {
            s->grid[4][1] = (u8)(dirs[2] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[5][1] + (f32)s->grid[3][1]) * 0.5f);
        }
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[2][0] = (u8)(dirs[7] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[4][0] = (u8)(dirs[1] * toByte);
        dirs[5] = dirs[4] * (dirs[6] / dist);
        if (dirs[5] > range) {
            dirs[5] = range;
        }
        s->grid[2][2] = (u8)(dirs[5] * toByte);
        dirs[3] = dirs[4] * (dirs[2] / dist);
        if (dirs[3] > range) {
            dirs[3] = range;
        }
        s->grid[4][2] = (u8)(dirs[3] * toByte);
        break;
    case AISENSE_PROBE_LEFT:
        s->grid[1][0] = (u8)(dirs[0] * toByte);
        s->grid[1][2] = (u8)(dirs[4] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[2][1] = (u8)(dirs[2] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[1][1]) * 0.5f);
        }
        s->grid[0][1] = (u8)(dirs[6] * toByte);
        if (s->grid[2][0] == 0xFF) {
            dirs[1] = dirs[0] * (dirs[2] / dist);
            if (dirs[1] > range) {
                dirs[1] = range;
            }
            s->grid[2][0] = (u8)(dirs[1] * toByte);
        } else {
            s->grid[2][0] = (u8)(((f32)s->grid[1][0] + (f32)s->grid[3][0]) * 0.5f);
        }
        if (s->grid[2][2] == 0xFF) {
            dirs[3] = dirs[4] * (dirs[2] / dist);
            if (dirs[3] > range) {
                dirs[3] = range;
            }
            s->grid[2][2] = (u8)(dirs[3] * toByte);
        } else {
            s->grid[2][2] = (u8)(((f32)s->grid[1][2] + (f32)s->grid[3][2]) * 0.5f);
        }
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[0][0] = (u8)(dirs[7] * toByte);
        dirs[5] = dirs[4] * (dirs[6] / dist);
        if (dirs[5] > range) {
            dirs[5] = range;
        }
        s->grid[0][2] = (u8)(dirs[5] * toByte);
        break;
    case AISENSE_PROBE_RIGHT:
        s->grid[5][0] = (u8)(dirs[0] * toByte);
        s->grid[5][2] = (u8)(dirs[4] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[4][1] = (u8)(dirs[6] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[5][1]) * 0.5f);
        }
        s->grid[6][1] = (u8)(dirs[2] * toByte);
        if (s->grid[4][0] == 0xFF) {
            dirs[7] = dirs[0] * (dirs[6] / dist);
            if (dirs[7] > range) {
                dirs[7] = range;
            }
            s->grid[4][0] = (u8)(dirs[7] * toByte);
        } else {
            s->grid[4][0] = (u8)(((f32)s->grid[5][0] + (f32)s->grid[3][0]) * 0.5f);
        }
        if (s->grid[4][2] == 0xFF) {
            dirs[5] = dirs[4] * (dirs[6] / dist);
            if (dirs[5] > range) {
                dirs[5] = range;
            }
            s->grid[4][2] = (u8)(dirs[5] * toByte);
        } else {
            s->grid[4][2] = (u8)(((f32)s->grid[5][2] + (f32)s->grid[3][2]) * 0.5f);
        }
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[6][0] = (u8)(dirs[1] * toByte);
        dirs[3] = dirs[4] * (dirs[2] / dist);
        if (dirs[3] > range) {
            dirs[3] = range;
        }
        s->grid[6][2] = (u8)(dirs[3] * toByte);
        break;
    }
}

void AiMove_SenseHitLow(s32 probe, Vec3 *n, f32 dist, AiSenseGrid *s) {
    f32 dirs[8];
    f32 range = s->range;
    f32 toByte = 255.0f / range;
    f32 k;

    k = (1.0f - (math_scalar_util(n->z) / 1.5707964f)) * dist;
    dirs[0] = dist + k;
    if (dirs[0] < 0.0f) {
        dirs[0] = 0.0f;
    }
    if (dirs[0] > range) {
        dirs[0] = range;
    }
    dirs[4] = dist - k;
    if (dirs[4] < 0.0f) {
        dirs[4] = 0.0f;
    }
    if (dirs[4] > range) {
        dirs[4] = range;
    }
    k = (math_scalar_util(n->x) / 1.5707964f) * (range - dist);
    dirs[6] = dist + k;
    dirs[2] = dist - k;

    switch (probe) {
    case AISENSE_PROBE_CENTER:
        s->grid[3][1] = (u8)(dirs[0] * toByte);
        s->grid[2][2] = (u8)(dirs[6] * toByte);
        s->grid[4][2] = (u8)(dirs[2] * toByte);
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[2][1] = (u8)(dirs[7] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[4][1] = (u8)(dirs[1] * toByte);
        break;
    case AISENSE_PROBE_LEFT:
        s->grid[1][1] = (u8)(dirs[0] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[2][2] = (u8)(dirs[2] * toByte);
            dirs[1] = dirs[0] * (dirs[2] / dist);
            if (dirs[1] > range) {
                dirs[1] = range;
            }
            s->grid[2][1] = (u8)(dirs[1] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[1][1]) * 0.5f);
            s->grid[2][2] = (u8)(((f32)s->grid[3][2] + (f32)s->grid[1][2]) * 0.5f);
        }
        s->grid[0][2] = (u8)(dirs[6] * toByte);
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[0][1] = (u8)(dirs[7] * toByte);
        break;
    case AISENSE_PROBE_RIGHT:
        s->grid[5][1] = (u8)(dirs[0] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[4][2] = (u8)(dirs[6] * toByte);
            dirs[7] = dirs[0] * (dirs[6] / dist);
            if (dirs[7] > range) {
                dirs[7] = range;
            }
            s->grid[4][1] = (u8)(dirs[7] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[5][1]) * 0.5f);
            s->grid[4][2] = (u8)(((f32)s->grid[3][2] + (f32)s->grid[5][2]) * 0.5f);
        }
        s->grid[6][2] = (u8)(dirs[2] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[6][1] = (u8)(dirs[1] * toByte);
        break;
    }
}

void AiMove_Sense(AiRec *ai, f32 dt) {
    Mat3x4 m;
    Mat3x4 inv;
    Quat qLeft;
    Quat qRight;
    Quat qDown;
    Quat q;
    Vec3 normals[3];
    Vec3 dir;
    Vec3 side;
    ObjFrame b;
    ObjFrame *bp;
    f32 dists[3];
    u8 hits[3];
    u16 hitId;
    AiChase *c = &AI_MOVE(ai)->chase;
    AiSenseGrid *s = &c->sense;
    u8 haveSide = 0;
    s32 i;
    u8 ptype;

    { ObjFrame *src = Obj_GetFrame(ai->myId); bp = &b; *bp = *src; }
    pose_to_mtx34_scaled(&m, bp, 1.0f);
    hal_MtxInverse(&inv, &m);
    mem_fill_byte_fast(s->grid, 0xFF, 0x15);

    if (!(ai->moveFlags & 0x40)) {
        ptype = 1;
        s->grid[3][1] = (u8)(AiMove_AvoidTerrain(&bp->pos, &bp->fwd, ai->myId, &hitId, s->range, 0.0f, &dists[0], &normals[0], ptype, &hits[0]) * (255.0f / s->range));
        quat_from_unit_axis_angle(&qLeft, &bp->up, s->yawSpread * -0.6666667f);
        quat_rotate_vector(&qLeft, &bp->fwd, &dir);
        s->grid[1][1] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[1], &normals[1], ptype, &hits[1]) * (255.0f / s->range));
        quat_from_unit_axis_angle(&qRight, &bp->up, s->yawSpread * 0.6666667f);
        quat_rotate_vector(&qRight, &bp->fwd, &dir);
        s->grid[5][1] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[2], &normals[2], ptype, &hits[2]) * (255.0f / s->range));

        for (i = 0; i < 3; i++) {
            { u8 _h; do { do { _h = hits[i]; } while (0); } while (0); if (_h & 1) {
                { Vec3 *_np1 = &normals[i]; do { hal_MtxRotateVector(&inv, _np1, _np1); } while (0); { f32 _d1; do { do { _d1 = dists[i]; } while (0); } while (0); AiMove_SenseHit(i, _np1, _d1, s); } }
            } else {
                switch (i) {
                case AISENSE_PROBE_CENTER:
                    if (!haveSide) {
                        haveSide = 1;
                        hal_VecCross(&side, &bp->up, &bp->fwd);
                        quat_from_unit_axis_angle(&qDown, &side, -s->pitchSpread);
                    }
                    quat_rotate_vector(&qDown, &bp->fwd, &dir);
                    s->grid[3][2] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[0], &normals[0], ptype, &hits[0]) * (255.0f / s->range));
                    break;
                case AISENSE_PROBE_LEFT:
                    if (!haveSide) {
                        haveSide = 1;
                        hal_VecCross(&side, &bp->up, &bp->fwd);
                        quat_from_unit_axis_angle(&qDown, &side, -s->pitchSpread);
                    }
                    hal_QuatMul(&qLeft, &qDown, &q);
                    quat_rotate_vector(&q, &bp->fwd, &dir);
                    s->grid[1][2] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[1], &normals[1], ptype, &hits[1]) * (255.0f / s->range));
                    break;
                case AISENSE_PROBE_RIGHT:
                    if (!haveSide) {
                        haveSide = 1;
                        hal_VecCross(&side, &bp->up, &bp->fwd);
                        quat_from_unit_axis_angle(&qDown, &side, -s->pitchSpread);
                    }
                    hal_QuatMul(&qRight, &qDown, &q);
                    quat_rotate_vector(&q, &bp->fwd, &dir);
                    s->grid[5][2] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[2], &normals[2], ptype, &hits[2]) * (255.0f / s->range));
                    break;
                default:
                    continue;
                }
                { u8 _h; do { do { _h = hits[i]; } while (0); } while (0); if (_h & 1) {
                    { Vec3 *_np2 = &normals[i]; do { hal_MtxRotateVector(&inv, _np2, _np2); } while (0); { f32 _d2; do { do { _d2 = dists[i]; } while (0); } while (0); AiMove_SenseHitLow(i, _np2, _d2, s); } }
                } }
            } }
        }
    }

    if (!(ai->moveFlags & 0x80)) {
        f32 d;
        if (!haveSide) {
            hal_VecCross(&side, &bp->up, &bp->fwd);
        }
        d = AiMove_AvoidTerrain(&bp->pos, &bp->fwd, ai->myId, &hitId, (f32)s->grid[3][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][1] = (u8)(d * (255.0f / s->range));
            c->blockerId = hitId;
        } else {
            c->blockerId = 0xFFFF;
        }
        quat_from_unit_axis_angle(&q, &side, s->pitchSpread);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[3][0] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][0] = (u8)(d * (255.0f / s->range));
        }
        quat_from_unit_axis_angle(&q, &side, -s->pitchSpread);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[3][2] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][2] = (u8)(d * (255.0f / s->range));
        }
        quat_from_unit_axis_angle(&q, &bp->up, s->yawSpread * -0.33333334f);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[2][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[2][1] = (u8)(d * (255.0f / s->range));
        }
        quat_from_unit_axis_angle(&q, &bp->up, s->yawSpread * 0.33333334f);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[4][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[4][1] = (u8)(d * (255.0f / s->range));
        }
    }
}

s32 AiMove_PickDirection(AiRec *ai, f32 dt, f32 *outPitch, f32 *outYaw) {
    AiSenseGrid *s = &AI_MOVE(ai)->chase.sense;
    s32 row = 0;
    s32 pitchSign = 0;
    f32 pitch = 0.0f;
    f32 yaw = 0.0f;
    s32 code = 8;
    f32 ahead;

    if (s->grid[3][1] != 0xFF && (ahead = ((f32)s->grid[3][1] / 255.0f) * s->range) < s->minClear) {
        f32 bestLV[3];
        f32 bestRV[3];
        f32 firstLV[3];
        f32 firstRV[3];
        s32 bestL[3];
        s32 bestR[3];
        s32 firstL[3];
        s32 firstR[3];
        s32 i, j;
        f32 best;

        for (i = 0; i < 3; i++) {
            bestR[i] = 3;
            bestL[i] = 3;
            firstR[i] = -1;
            firstL[i] = -1;
        }
        bestLV[1] = bestRV[1] = firstLV[1] = firstRV[1] = ahead;
        bestLV[0] = bestRV[0] = firstLV[0] = firstRV[0] = ((f32)s->grid[3][0] / 255.0f) * s->range;
        bestLV[2] = bestRV[2] = firstLV[2] = firstRV[2] = ((f32)s->grid[3][2] / 255.0f) * s->range;

        for (i = 2; i >= 0; i--) {
            for (j = 0; j < 3; j++) {
                f32 v = ((f32)s->grid[i][j] / 255.0f) * s->range;
                if (v > s->minClear && firstL[j] == -1) {
                    firstL[j] = i;
                    firstLV[j] = v;
                }
                if (v > bestLV[j]) {
                    bestLV[j] = v;
                    bestL[j] = i;
                }
                v = ((f32)s->grid[6 - i][j] / 255.0f) * s->range;
                if (v > s->minClear && firstR[j] == -1) {
                    firstR[j] = 6 - i;
                    firstRV[j] = v;
                }
                if (v > bestRV[j]) {
                    bestRV[j] = v;
                    bestR[j] = 6 - i;
                }
            }
        }

        if (firstL[1] != -1 || firstR[1] != -1 || firstL[0] != -1 || firstR[0] != -1) {
            best = -1.0f;
            if (firstL[1] != -1 && firstLV[1] > best) {
                row = firstL[1];
                best = firstLV[1];
                pitchSign = 0;
            }
            if (firstR[1] != -1 && (firstRV[1] > best || (firstRV[1] == best && (Rand_Next() & 1)))) {
                row = firstR[1];
                best = firstRV[1];
                pitchSign = 0;
            }
            if (firstL[0] != -1 && (firstLV[0] > best || (firstLV[0] == best && (Rand_Next() & 1)))) {
                row = firstL[0];
                best = firstLV[0];
                pitchSign = 1;
            }
            if (firstR[0] != -1 && (firstRV[0] > best || (firstRV[0] == best && (Rand_Next() & 1)))) {
                row = firstR[0];
                best = firstRV[0];
                pitchSign = 1;
            }
        } else {
            best = -1.0f;
            if (bestLV[1] > best) {
                row = bestL[1];
                best = bestLV[1];
                pitchSign = 0;
            }
            if (bestRV[1] > best || (bestRV[1] == best && (Rand_Next() & 1))) {
                row = bestR[1];
                best = bestRV[1];
                pitchSign = 0;
            }
            if (bestLV[0] > best || (bestLV[0] == best && (Rand_Next() & 1))) {
                row = bestL[0];
                best = bestLV[0];
                pitchSign = 1;
            }
            if (bestRV[0] > best || (bestRV[0] == best && (Rand_Next() & 1))) {
                row = bestR[0];
                best = bestRV[0];
                pitchSign = 1;
            }
            if (best < s->minClear) {
                if (firstL[2] != -1 && firstLV[2] > best) {
                    row = firstL[2];
                    best = firstLV[2];
                    pitchSign = -1;
                }
                if (firstR[2] != -1 && (firstRV[2] > best || (firstRV[2] == best && (Rand_Next() & 1)))) {
                    row = firstR[2];
                    best = firstRV[2];
                    pitchSign = -1;
                }
                if (best < s->minClear) {
                    if (bestLV[2] > best || (bestLV[2] == best && (Rand_Next() & 1))) {
                        row = bestL[2];
                        best = bestLV[2];
                        pitchSign = -1;
                    }
                    if (bestRV[2] > best || (bestRV[2] == best && (Rand_Next() & 1))) {
                        row = bestR[2];
                        best = bestRV[2];
                        pitchSign = -1;
                    }
                }
            }
        }

        yaw = (s->yawSpread / 3.0f) * (f32)(row - 3);
        pitch = s->pitchSpread * (f32)pitchSign;
        if (pitch == 0.0f) {
            if (yaw == 0.0f) {
                code = 8;
            } else if (yaw < 0.0f) {
                code = 6;
            } else {
                code = 2;
            }
        } else if (pitch > 0.0f) {
            if (yaw == 0.0f) {
                code = 0;
            } else if (yaw < 0.0f) {
                code = 7;
            } else {
                code = 1;
            }
        } else {
            if (yaw == 0.0f) {
                code = 4;
            } else if (yaw < 0.0f) {
                code = 5;
            } else {
                code = 3;
            }
        }
    }
    *outPitch = pitch;
    *outYaw = yaw;
    return code;
}

void AiMove_UpdateFollow(AiRec *ai, f32 dt) {
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 v4;
    Quat q;
    Quat qy;
    Quat qp;
    AiPathEventMsg noteMsg;
    HitMsg hitMsg;
    f32 pitch;
    f32 yaw;
    u8 haveTarget;
    AiChase *c = &AI_MOVE(ai)->chase;
    AiSenseGrid *s = &AI_MOVE(ai)->chase.sense;
    ObjFrame *f = Obj_GetFrame(ai->myId);
    ObjFrame *target;
    s32 dir;
    f32 limit;
    f32 dist;
    f32 dodgeScale;
    f32 ground;
    f32 turnK;

    if ((((GameObj *)Obj_Get(Player_GetObjId(0)))->flags & 0x10) == 0) {
        c->targetPos = Player_GetFrame(0)->pos;
        target = Player_GetFrame2(0);
        haveTarget = 1;
    } else {
        target = &c->idleTarget;
        c->targetPos = c->idleTarget.pos;
        haveTarget = 0;
    }

    AiMove_Sense(ai, dt);
    dir = AiMove_PickDirection(ai, dt, &pitch, &yaw);
    dodgeScale = c->skill * 0.4f;
    c->turnRate = c->maxTurn;

    if (dir >= 0 && dir <= 7) {
        if (c->escaping == 0) {
do_dodge:
            c->escaping = 1;
            c->lastDir = (s8)dir;
            c->escapeDir = (s8)dir;
            c->sameDirCount = 1;
            c->newDirCount = 0;
            c->escapeClear = (f32)s->grid[3][1] * (s->range / 255.0f);
            if (c->escapeClear < s->minClear) {
                c->escapeSpeed = c->speed / 3.0f;
            }
            c->escapeTime = 0.0f;
            c->escapeTimer = 0.2f;
            c->escapePitch = pitch;
            c->escapeYaw = yaw;
            hal_VecCross(&v4, &f->up, &f->fwd);
            quat_from_unit_axis_angle(&qp, &v4, pitch);
            quat_from_unit_axis_angle(&qy, &f->up, yaw);
            hal_QuatMul(&qy, &qp, &q);
            quat_rotate_vector(&q, &f->fwd, &v3);
            c->escapePoint.x = f->pos.x + v3.x * c->speed * dodgeScale * c->skill;
            c->escapePoint.y = f->pos.y + v3.y * c->speed * dodgeScale * c->skill;
            c->escapePoint.z = f->pos.z + v3.z * c->speed * dodgeScale * c->skill;
            c->goal = c->escapePoint;
            c->escapeHold = s->range / c->speed;
        } else {
            c->escapeTime = c->escapeTime + dt;
            dist = (f32)s->grid[3][1] * (s->range / 255.0f);
            if (dir == c->escapeDir) {
                c->sameDirCount++;
                c->escapeTimer = c->escapeTimer - dt;
                if (c->escapeTimer <= 0.0f) {
                    c->escapeTimer = 0.2f;
                    if (dist > c->escapeClear) {
                        dodgeScale = c->skill * 0.4f;
                    } else {
                        dodgeScale = c->skill;
                        c->turnRate = 100.0f;
                    }
                    goto do_dodge;
                } else {
                    c->newDirCount = 0;
                    c->lastDir = c->escapeDir;
                }
            } else if (dir == c->lastDir) {
                c->newDirCount++;
                if (c->newDirCount >= 20 || dist < 1.0f) {
                    goto do_dodge;
                }
            } else {
                c->lastDir = (s8)dir;
                c->newDirCount = 1;
            }
        }
    } else {
        if (c->escaping != 0) {
            c->escapeHold = c->escapeHold - dt;
            if (c->escapeHold > 0.0f) {
                c->escapePoint.x = f->pos.x + f->fwd.x * c->speed * dodgeScale * c->skill;
                c->escapePoint.y = f->pos.y + f->fwd.y * c->speed * dodgeScale * c->skill;
                c->escapePoint.z = f->pos.z + f->fwd.z * c->speed * dodgeScale * c->skill;
                c->goal = c->escapePoint;
            } else {
                c->escaping = 0;
            }
        } else {
            c->goal = c->targetPos;
        }
        c->escapeSpeed = 0.0f;
    }

    ground = World_GetHeight(f->pos.x, f->pos.z, &g_HeightCache, NULL);
    if (f->pos.y + 0.5f >= ground) {
        c->goal.x = f->pos.x;
        c->goal.y = ground - 10.0f;
        c->goal.z = f->pos.z;
        c->turnRate = 100.0f;
    }

    if (c->areaType != 0) {
        if (c->areaType != 1) {
            if (c->areaType == 2) {
                v3.x = f->pos.x - c->areaPos.x;
                v3.y = f->pos.y - c->areaPos.y;
                v3.z = f->pos.z - c->areaPos.z;
                dist = vec3_length(&v3);
                if (c->returning == 1) {
                    limit = c->areaSize.x - 4.0f;
                    if (limit <= 0.0f) {
                        limit = 0.5f;
                    }
                    if (dist < limit) {
                        c->returning = 0;
                    } else {
                        c->goal = c->areaCentre;
                    }
                } else if (dist >= c->areaSize.x) {
                    c->returning = 1;
                    c->goal = c->areaCentre;
                }
            }
        } else {
            if (c->returning == 1) {
                f32 hx = c->areaSize.x * 0.5f - 4.0f;
                f32 hy;
                f32 hz;
                if (hx <= 0.0f) {
                    hx = 0.5f;
                }
                hy = c->areaSize.y * 0.5f - 4.0f;
                if (hy <= 0.0f) {
                    hy = 0.5f;
                }
                hz = c->areaSize.z * 0.5f - 4.0f;
                if (hz <= 0.0f) {
                    hz = 0.5f;
                }
                if (c->areaCentre.x - hx < f->pos.x && c->areaCentre.x + hx > f->pos.x &&
                    c->areaCentre.y - hy < f->pos.y && c->areaCentre.y + hy > f->pos.y &&
                    c->areaCentre.z - hz < f->pos.z && c->areaCentre.z + hz > f->pos.z) {
                    c->returning = 0;
                } else {
                    c->goal = c->areaCentre;
                }
            } else if (f->pos.x < c->areaPos.x || c->areaPos.x + c->areaSize.x < f->pos.x ||
                       f->pos.y < c->areaPos.y || c->areaPos.y + c->areaSize.y < f->pos.y ||
                       f->pos.z < c->areaPos.z || c->areaPos.z + c->areaSize.z < f->pos.z) {
                c->returning = 1;
                c->goal = c->areaCentre;
            }
        }
    }

    v1.x = c->targetPos.x - f->pos.x;
    v1.y = c->targetPos.y - f->pos.y;
    v1.z = c->targetPos.z - f->pos.z;
    if (c->closeTimer > 0.0f) {
        c->closeTimer = c->closeTimer - dt;
        if (c->closeTimer < 0.0f) {
            c->closeTimer = 0.0f;
        }
    }

    if (haveTarget) {
        c->targetDist = vec3_length(&v1);
        if (three_component_dot_product(&v1, &f->fwd) >= 0.0f) {
            u8 watched;
            turnK = 1.0f;
            limit = s->range + 0.1f;
            watched = (F5_PTR_GET(g_ViewCamera, Camera)->slot >= 4 || (F5_PTR_GET(g_ViewCamera, Camera)->flags & 0x10) != 0) ? 1 : 0;
            if (watched) {
                if (limit < 3.0f) {
                    limit = 3.0f;
                }
                if (c->targetDist <= limit) {
                    c->chaseSpeed = vec3_length(&target->vel);
                    if (c->cruiseSpeed + 1.0f < c->chaseSpeed) {
                        c->chaseSpeed = c->cruiseSpeed + 1.0f;
                    }
                } else if (c->targetDist >= 18.0f) {
                    c->chaseSpeed = c->cruiseSpeed + 1.0f;
                } else {
                    c->chaseSpeed = 0.0f;
                }
            } else {
                dist = c->closeTimer > 0.0f ? 4.0f + c->skill : 3.0f;
                if (limit < dist) {
                    limit = dist;
                }
                if (c->targetDist <= limit) {
                    c->chaseSpeed = vec3_length(&target->vel);
                    if (c->closeTimer > 0.0f) {
                        c->chaseSpeed = c->chaseSpeed - c->chaseSpeed / 0.075f;
                    } else {
                        c->closeTimer = 2.0f + c->skill;
                    }
                    if (c->cruiseSpeed + 1.0f < c->chaseSpeed) {
                        c->chaseSpeed = c->cruiseSpeed + 1.0f;
                    }
                } else if (c->targetDist >= 18.0f) {
                    c->chaseSpeed = c->cruiseSpeed + 1.0f;
                } else if (c->closeTimer == 0.0f) {
                    c->chaseSpeed = 0.0f;
                } else {
                    c->closeTimer = 0.0f;
                }
            }
        } else {
            turnK = c->behindTurn;
            c->chaseSpeed = 0.0f;
        }
    } else {
        turnK = 1.0f;
        c->targetDist = 1000000.0f;
        c->chaseSpeed = 0.0f;
    }

    if (c->speed != c->speedGoal) {
        c->speedTime = c->speedTime - dt;
        if (c->speedTime > 0.0f) {
            c->speed = c->speed + c->speedRate * dt;
        } else {
            c->speed = c->speedGoal;
        }
    } else {
        if (c->chaseSpeed == 0.0f && c->escapeSpeed == 0.0f) {
            dist = 0.0f;
        } else if (c->chaseSpeed == 0.0f && c->escapeSpeed != 0.0f) {
            dist = c->escapeSpeed;
        } else if (c->chaseSpeed != 0.0f && c->escapeSpeed == 0.0f) {
            dist = c->chaseSpeed;
        } else {
            dist = c->escapeSpeed > c->chaseSpeed ? c->escapeSpeed : c->chaseSpeed;
        }
        if (dist != 0.0f) {
            c->speedGoal = dist;
            if (dist < 1.0f) {
                c->speedGoal = 1.0f;
            }
            if (c->speedGoal > c->speed) {
                c->speedTime = 2.0f * c->skill * 0.5f;
            } else {
                c->speedTime = 1.0f * c->skill * 0.5f;
            }
            c->speedRate = (c->speedGoal - c->speed) / c->speedTime;
        } else if (c->speedGoal != c->cruiseSpeed) {
            c->speedGoal = c->cruiseSpeed;
            if (c->speedGoal < 1.0f) {
                c->speedGoal = 1.0f;
            }
            if (c->speedGoal > c->speed) {
                c->speedTime = 2.0f * c->skill * 0.5f;
            } else {
                c->speedTime = 1.8f * c->skill * 0.5f;
            }
            c->speedRate = (c->speedGoal - c->speed) / c->speedTime;
        } else {
            c->speed = c->speedGoal;
        }
    }

    v1.x = c->goal.x - f->pos.x;
    v1.y = c->goal.y - f->pos.y;
    v1.z = c->goal.z - f->pos.z;
    dist = vec3_length(&v1);
    if (dist != 0.0f) {
        hal_VecNormalize(&v1);
        limit = math_acos_via_asin_complement(three_component_dot_product(&v1, &f->fwd)) * 57.29578f;
        if (limit != 0.0f) {
            if (c->turnRate * turnK * dt < limit) {
                limit = c->turnRate * turnK * dt;
            }
            hal_VecCross(&v2, &f->fwd, &v1);
            drive_trig_pair_step(&q, &v2, limit);
            quat_rotate_vector(&q, &f->fwd, &v2);
            f->fwd = v2;
            quat_rotate_vector(&q, &f->up, &v2);
            f->up = v2;
            pose_orthonormalize_clamp(f);
            c->straightTime = 0.0f;
            c->lastGoalDist = dist;
        } else {
            c->straightTime = c->straightTime + dt;
            if (dist > c->lastGoalDist && c->straightTime > 0.5f) {
                f32 r = (f32)(Rand_Next() & 0x7f) - 64.0f;
                quat_from_unit_axis_angle(&q, &f->up, r / (64.0f / (c->turnRate * dt)));
                quat_rotate_vector(&q, &f->fwd, &v2);
                f->fwd = v2;
                quat_rotate_vector(&q, &f->up, &v2);
                f->up = v2;
                pose_orthonormalize_clamp(f);
            }
            c->lastGoalDist = dist;
        }
    }

    f->vel.x = f->fwd.x * c->speed;
    f->vel.y = f->fwd.y * c->speed;
    f->vel.z = f->fwd.z * c->speed;
    f->pos.x = f->pos.x + f->vel.x * dt;
    f->pos.y = f->pos.y + f->vel.y * dt;
    f->pos.z = f->pos.z + f->vel.z * dt;

    v1.x = 0.0f;
    v1.y = 1.0f;
    v1.z = 0.0f;
    hal_VecCross(&v3, &f->up, &f->fwd);
    hal_VecCross(&v4, &v1, &f->fwd);
    dist = vec3_length(&v4);
    if (dist > 0.000001f) {
        f32 maxRoll;
        v4.x = v4.x / dist;
        v4.y = v4.y / dist;
        v4.z = v4.z / dist;
        hal_VecCross(&v1, &f->fwd, &v4);
        hal_VecNormalize(&v1);
        limit = -math_scalar_util(three_component_dot_product(&v3, &v1)) * 57.29578f;
        maxRoll = c->turnRate * dt;
        if (fabs((f64)limit) > (f64)maxRoll) {
            limit = maxRoll * (limit < 0.0f ? -1.0f : 1.0f);
        }
        quat_from_unit_axis_angle(&q, &f->fwd, limit);
        quat_rotate_vector(&q, &f->up, &v4);
        f->up = v4;
    }

    if (ground <= f->pos.y) {
crash:
        noteMsg.kind = 6;
        noteMsg.a0.h.a0 = 0xFFFF;
        noteMsg.a0.h.a2 = 0xFFFF;
        actor_send_msg(ai->myId, 9, &noteMsg);
    } else if (s->grid[3][1] == 0 && c->blockerId != 0xFFFF) {
        GameObj *hit = Obj_Get(c->blockerId);
        ModelInst *inst = F5_PTR_GET(hit->inst, ModelInst);
        if (inst != NULL) {
            dist = 3.0f - F5_PTR_GET(inst->def, ModelDef)->radiusSq;
            if (dist > 0.0f) {
                hitMsg.sourceId = 0xFFFF;
                hitMsg.shooterId = 0xFFFF;
                hitMsg.type = 0;
                hitMsg.damage = (u16)(u32)(66.666664f * dist);
                F5_PTR_SET(hitMsg.pos, void, NULL);
                actor_send_msg(c->blockerId, 5, &hitMsg);
            }
        }
        goto crash;
    }
}

void ai_movement_stop(AiRec *ai) {
    ai->moveMode = 0;
}

s32 ai_path_attach_ex(AiRec *ai, PathDef *def, f32 speed, f32 startFrac, f32 liftDist, f32 liftRoll, f32 tangentSmooth) {
    AiPath *p = &AI_MOVE(ai)->path;
    Vec3 *pos;
    ai->moveMode = 1;
    F5_PTR_SET(p->def, PathDef, def);
    F5_PTR_SET(p->next, PathDef, NULL);
    p->nPoints = def->numPoints;
    F5_PTR_SET(p->points, Vec3f, F5_PTR_GET(def->points, Vec3f));
    F5_PTR_SET(p->pointsEnd, Vec3f, F5_PTR_GET(def->points, Vec3f) + def->numPoints);
    p->angles.z = 0.0f;
    p->angles.y = 0.0f;
    p->angles.x = 0.0f;
    p->laps = 0;
    p->groundUp.z = 0.0f;
    p->groundUp.x = 0.0f;
    p->groundUp.y = 1.0f;
    p->speed = speed;
    p->targetSpeed = speed;
    p->paramRate = speed / def->length;
    p->waitTime = 0.0f;
    p->waitFlag = 0;
    p->waitCounter = 0;
    p->param = startFrac * p->paramRate;
    if (p->param > 1.0f) {
        p->param = 0.0f;
    }
    if (def->numEvents != 0) {
        p->eventParam = F5_PTR_GET(def->events, PathEvEntry)[0].param;
    } else {
        p->eventParam = 10.0f;
    }
    p->eventIdx = 0;
    p->tangentSmooth = tangentSmooth;
    p->groundHeight = 0.0f;
    pos = Obj_GetFrame(ai->myId);
    Camera_SplineLookAt(p, &def->pos, pos, &p->angles, p->param);
    p->rollDelta = 0.0f;
    p->maxVariance = 0.0f;
    p->overrideVar = 0.0f;
    p->variance = 0.0f;
    p->varianceRate = 0.0f;
    p->bobTimer = 0.0f;
    p->roll = 0.0f;
    p->rollGoal = 0.0f;
    p->rollTimer = 0.0f;
    p->bobDelta = 0.0f;
    p->varianceTime = 2.0f;
    p->bobStep = 0.05f;
    p->rollStep = 0.022f;
    p->bob = 0.5f;
    p->bobGoal = 0.5f;
    quat_from_cardinal_axis_angle(&p->turn, 2, p->rollDelta);
    p->prevVel.x = 0.0f;
    p->prevVel.y = 0.0f;
    p->prevVel.z = 0.0f;
    p->bankScale = 0.0f;
    p->liftDist = liftDist;
    p->turnLimit = 360.0f;
    p->liftRoll = liftRoll;
    p->splinePos = *pos;
    *(s32 *)&p->offsetLen = 0;
    *(s32 *)&p->pitchRate = 0;
    *(s32 *)&p->pitch = 0;
    return 1;
}

u8 ai_path_attach_keep_state(AiRec *ai, PathDef *def, f32 speed, f32 startFrac, f32 liftDist, f32 liftRoll, f32 tangentSmooth) {
    AiPath *s0 = &AI_MOVE(ai)->path;

    ai->moveMode = 1;
    F5_PTR_SET(s0->def, PathDef, def);
    F5_PTR_SET(s0->next, PathDef, NULL);
    s0->nPoints = def->numPoints;
    F5_PTR_SET(s0->points, Vec3f, F5_PTR_GET(def->points, Vec3f));
    F5_PTR_SET(s0->pointsEnd, Vec3f, F5_PTR_GET(def->points, Vec3f) + def->numPoints);
    *(s32 *)&s0->angles.z = 0;
    *(s32 *)&s0->angles.y = 0;
    *(s32 *)&s0->angles.x = 0;
    s0->laps = 0;
    *(s32 *)&s0->groundUp.z = 0;
    *(s32 *)&s0->groundUp.x = 0;
    s0->groundUp.y = 1.0f;
    s0->speed = speed;
    s0->targetSpeed = speed;
    s0->paramRate = speed / def->length;
    *(s32 *)&s0->waitTime = 0;
    s0->waitFlag = 0;
    s0->waitCounter = 0;
    s0->param = startFrac * s0->paramRate;
    if (s0->param > 1.0f) {
        s0->param = 0.0f;
    }
    if (def->numEvents != 0) {
        s0->eventParam = F5_PTR_GET(def->events, PathEvEntry)[0].param;
    } else {
        s0->eventParam = 10.0f;
    }
    s0->eventIdx = 0;
    s0->tangentSmooth = tangentSmooth;
    *(s32 *)&s0->groundHeight = 0;
    Camera_SplineLookAt(s0, &def->pos, Obj_GetFrame(ai->myId), &s0->angles, s0->param);
    *(s32 *)&s0->pitchRate = 0;
    *(s32 *)&s0->pitch = 0;
    return 1;
}

s32 ai_path_set_turbulence(AiRec *ai, f32 maxVar, f32 bankScale, f32 turnLimit) {
    if (ai->moveMode == 1) {
        AiPath *p = &AI_MOVE(ai)->path;
        p->bankScale = bankScale;
        p->turnLimit = turnLimit;
        p->maxVariance = maxVar * 0.25f;
        return 1;
    }
    return 0;
}

f32 ai_path_set_hover_height(AiRec *ai, f32 height) {
    f32 prevHeight;

    prevHeight = 0.0f;
    if (ai->moveMode == 1) {
        prevHeight = AI_MOVE(ai)->path.groundHeight;
        AI_MOVE(ai)->path.groundHeight = height;
    }
    return prevHeight;
}

u8 ai_wander_sphere_init(AiRec *ai, void *area, f32 speed, f32 turnRate) {
    f32 zero;
    AiRoam *roam;
    ObjFrame *body;

    roam = &AI_MOVE(ai)->roam;
    ai->moveMode = 2;
    body = Obj_GetFrame(ai->myId);
    AI_MOVE(ai)->roam.goal = body->fwd;
    roam->timer = 0.0f;
    zero = roam->timer;
    roam->curTurnRate = turnRate;
    roam->turnRate = turnRate;
    roam->speed = speed;
    F5_PTR_SET(roam->area, AreaActor, area);
    roam->aligned = 0;
    roam->turning = 0;
    roam->waitVar = zero;
    roam->waitMin = zero;
    roam->wanderVar = zero;
    roam->wanderMin = zero;
    roam->wanderTurn = zero;
    return 1;
}

s32 ai_wander_sphere_set_random(AiRec *ai, f32 period, f32 periodVar, f32 angle, f32 angleVar, f32 turnRate) {
    if (ai->moveMode == 2) {
        AiRoam *p = &AI_MOVE(ai)->roam;
        p->timer = 0.0f;
        p->waitMin = period;
        p->waitVar = periodVar;
        p->wanderMin = angle;
        p->wanderVar = angleVar;
        p->wanderTurn = turnRate;
        return 1;
    }
    return 0;
}

u8 ai_wander_box_init(AiRec *ai, void *area, f32 speed, f32 turnRate) {
    f32 zero;
    AiRoam *roam;
    ObjFrame *body;

    roam = &AI_MOVE(ai)->roam;
    ai->moveMode = 3;
    body = Obj_GetFrame(ai->myId);
    AI_MOVE(ai)->roam.goal = body->fwd;
    roam->timer = 0.0f;
    zero = roam->timer;
    roam->curTurnRate = turnRate;
    roam->turnRate = turnRate;
    roam->speed = speed;
    F5_PTR_SET(roam->area, AreaActor, area);
    roam->aligned = 0;
    roam->turning = 0;
    roam->waitVar = zero;
    roam->waitMin = zero;
    roam->wanderVar = zero;
    roam->wanderMin = zero;
    roam->wanderTurn = zero;
    return 1;
}

s32 ai_wander_box_set_random(AiRec *ai, f32 period, f32 periodVar, f32 angle, f32 angleVar, f32 turnRate) {
    if (ai->moveMode == 3) {
        AiRoam *p = &AI_MOVE(ai)->roam;
        p->timer = 0.0f;
        p->waitMin = period;
        p->waitVar = periodVar;
        p->wanderMin = angle;
        p->wanderVar = angleVar;
        p->wanderTurn = turnRate;
        return 1;
    }
    return 0;
}

void AiMove_Update(AiRec *ai, f32 dt) {
    u8 mode;

    mode = ai->moveMode;
    switch (mode) {
    case AIMOVE_PATH:
        ai_path_update(ai, dt);
        return;
    case AIMOVE_ROAM:
        ai_wander_sphere_update(ai, dt);
        return;
    case AIMOVE_ROAM_BOX:
        ai_wander_box_update(ai, dt);
        return;
    case AIMOVE_CHASE:
        AiMove_UpdateFollow(ai, dt);
        return;
    }
}

s32 ai_path_set_trail_params(AiRec *ai, f32 waitTime, u8 waitFlag, u8 waitFlagValue, u8 waitCounter, s32 waitCount) {
    if (ai->moveMode == 1) {
        AI_MOVE(ai)->path.waitTime = waitTime;
        AI_MOVE(ai)->path.waitFlag = waitFlag;
        AI_MOVE(ai)->path.waitFlagValue = waitFlagValue;
        AI_MOVE(ai)->path.waitCounter = waitCounter;
        AI_MOVE(ai)->path.waitCount = waitCount;
        return 1;
    }
    return 0;
}

void ai_path_update_flags(AiRec *ai, s32 setMask, s32 clearMask) {
    ai->moveFlags = (s16) (((u16)ai->moveFlags | setMask) & ~clearMask);
}

void ai_path_trigger_pitch_up(AiRec *ai) {
    if (ai->moveMode == 1) {
        AI_MOVE(ai)->path.pitchRate = 0.0f;
        AI_MOVE(ai)->path.pitch = 1.0f;
    }
}

void ai_path_set_speed(AiRec *ai, f32 speed, f32 minSpeed, f32 blendTime, u8 relative) {
    f32 delta;
    f32 newSpeed;
    u8 mode;
    AiPath *path;

    mode = ai->moveMode;
    if (mode == 1) {
        path = &AI_MOVE(ai)->path;
        if (relative == mode) {
            path->targetSpeed = path->speed * speed;
        } else {
            path->targetSpeed = speed;
        }
        if (path->targetSpeed < minSpeed) {
            path->targetSpeed = minSpeed;
        }
        delta = path->targetSpeed - path->speed;
        path->blendFrom = path->speed;
        path->blendDelta = delta;
        if (delta != 0.0f) {
            path->blendT = 0.0f;
            if (blendTime > 0.0f) {
                path->blendRate = 1.0f / blendTime;
                return;
            }
            newSpeed = path->targetSpeed;
            path->speed = newSpeed;
            path->paramRate = newSpeed / F5_PTR_GET(path->def, PathDef)->length;
        }
    }
}

f32 ai_path_get_speed(AiRec *ai) {
    u8 mode;

    mode = ai->moveMode;
    switch (mode) {                              
    case AIMOVE_PATH:
        return AI_MOVE(ai)->path.speed;
    case AIMOVE_CHASE:
        return AI_MOVE(ai)->chase.speed;
    default:
        return 0.0f;
    }
}

void ai_path_apply_impulse(AiRec *ai, void *impulseVec) {
    if (ai->moveMode == 1) {
        AiPath *sub = &AI_MOVE(ai)->path;
        if (sub->offsetLen == 0.0f) {
            Mat3x4 m1, m2;
            Vec3 v;
            pose_to_mtx34_scaled(&m1, Obj_GetFrame(ai->myId), 1.0f);
            hal_MtxInverse(&m2, &m1);
            hal_MtxRotateVector(&m2, impulseVec, &v);
            if (v.x != 0.0f || v.y != 0.0f) {
                f32 ang, s;
                hal_VecNormalize(&v);
                ang = math_scalar_util_1(v.x, v.y);
                s = __sinf(ang + ang) * 45.0f;
                sub->offsetAngle = ang * 57.29578f;
                sub->offsetLen = vec3_length(impulseVec);
                sub->offsetT = 0.0f;
                sub->offsetRate = 0.5f;
                sub->angles.z += s;
            }
        }
    }
}

s32 Ai_FindTargetNear(AiRec *ai, f32 radius, s32 damage) {
    HitMsg hitMsg;
    u16 rammerId;
    ObjFrame *inst;
    u16 id;
    s32 ret;

    inst = Obj_GetFrame(ai->myId);
    if ((inst->vel.x * inst->vel.x) + (inst->vel.y * inst->vel.y) + (inst->vel.z * inst->vel.z) <= 0.0f) {
        return 0;
    }
    ret = 0;
    id = Weapon_FindTargetNear(inst, ai->myId, radius, 0xFFFF, g_ObjListSolid, 0);
    if (id != 0xFFFF) {
        rammerId = ai->myId;
        actor_send_msg(id, 6, &rammerId);
        if (damage != 0) {
            hitMsg.sourceId = 0xFFFF;
            hitMsg.shooterId = 0xFFFF;
            hitMsg.type = 7;
            hitMsg.damage = damage;
            F5_PTR_SET(hitMsg.pos, void, NULL);
            actor_send_msg(id, 5, &hitMsg);
        }
        ret = 1;
    }
    return ret;
}

void *AnimSystem_Load(const char *path) {
    s32 i;
    s32 slot;
    i = 0;
    slot = -1;
    for (; i < 16; i++) {
        if (F5_PTR_GET(g_AnimHandles[i].ptr, void) != NULL) {
            if (string_compare_strlen_bound(g_AnimHandles[i].name, path) == 0) {
                return F5_PTR_GET(g_AnimHandles[i].ptr, void);
            }
        } else {
            slot = i;
        }
    }
    if (slot == -1) {
        return NULL;
    }
    name_table_entry_walk(g_AnimHandles[slot].name, path);
    F5_PTR_SET(g_AnimHandles[slot].ptr, void, asset_load_file(path));
    asys_Relocate(F5_PTR_GET(g_AnimHandles[slot].ptr, void));
    return F5_PTR_GET(g_AnimHandles[slot].ptr, void);
}

s32 AnimSystem_Init(void) {
    s32 i;
    asys_Init();
    for (i = 0xF; i >= 0; i--) {
        F5_PTR_SET(g_AnimHandles[i].ptr, void, NULL);
    }
    return 1;
}

s32 AnimSystem_Shutdown(void) {
    Anim24 *entry;
    void *animPtr;
    s32 i;

    i = 0;
    entry = g_AnimHandles;
    do {
        animPtr = F5_PTR_GET(entry->ptr, void);
        if (animPtr != NULL) {
            heap_free(animPtr);
        }
        F5_PTR_SET(entry->ptr, void, NULL);
        i += 1;
        entry += 1;
    } while (i < 0x10);
    asys_Init();
    return 1;
}

s32 GameEvents_Update(f32 dt) {
    s32 i;
    DeferredCall *p;
    for (i = 0, p = g_DeferredCalls; i < 48; i++, p++) {
        if (p->active == 1) {
            switch (p->mode) {
            case GAME_EVENT_COND:
                if (p->u.cond.flagIdx != 0 && g_ScriptFlags[p->u.cond.flagIdx - 1] != p->u.cond.flagVal) {
                    continue;
                }
                if (p->u.cond.cntIdx != 0) {
                    if (p->u.cond.cntOp == 0 && g_GameCounters[p->u.cond.cntIdx - 1] < p->cntVal) {
                        continue;
                    }
                    if (p->u.cond.cntOp == 1 && g_GameCounters[p->u.cond.cntIdx - 1] >= p->cntVal) {
                        continue;
                    }
                }
                break;
            case GAME_EVENT_TIMER:
                p->u.timer -= dt;
                if (p->u.timer > 0.0f) {
                    continue;
                }
                break;
            default:
                continue;
            }
            p->active = 0;
            if (p->suppressed == 0) {
                F5_FPTR_GET(p->cb, DeferredCallCb)();
            }
        }
    }
    return 1;
}

s32 GameEvents_Reset(void) {
    s32 i;
    for (i = 0x2F; i >= 0; i--) {
        g_DeferredCalls[i].active = 0;
    }
    return 1;
}

s32 GameEvents_Add(s32 cbAddr, s8 flagIdx, s8 flagVal, s8 cntIdx, s32 cntVal, u8 cntOp) {
    s32 i;

    for (i = 0; i < 48; i++) {
        if (g_DeferredCalls[i].active == 0) {
            break;
        }
    }
    if (i == 48) {
        return 0;
    }
    g_DeferredCalls[i].active = 1;
    g_DeferredCalls[i].suppressed = 0;
    g_DeferredCalls[i].mode = 0;
    F5_FPTR_SET(g_DeferredCalls[i].cb, DeferredCallCb, (DeferredCallCb)F5_PTR(void, cbAddr));
    g_DeferredCalls[i].u.cond.flagIdx = (u8)flagIdx;
    g_DeferredCalls[i].u.cond.flagVal = (u8)flagVal;
    g_DeferredCalls[i].u.cond.cntIdx = (u8)cntIdx;
    g_DeferredCalls[i].cntVal = cntVal;
    g_DeferredCalls[i].u.cond.cntOp = cntOp;
    return 1;
}

s32 GameLoop_AddDeferredCall(s32 cbAddr, f32 delay) {
    s32 i;
    for (i = 0; i < 0x30; i++) {
        if (g_DeferredCalls[i].active == 0) {
            break;
        }
    }
    if (i == 0x30) {
        return 0;
    }
    g_DeferredCalls[i].active = 1;
    g_DeferredCalls[i].suppressed = 0;
    g_DeferredCalls[i].mode = 1;
    F5_FPTR_SET(g_DeferredCalls[i].cb, DeferredCallCb, (DeferredCallCb)F5_PTR(void, cbAddr));
    g_DeferredCalls[i].u.timer = delay;
    return 1;
}
