/* @rodata_f32 0x3e800000=k_techitem_rise_amp_scale,k_techitem_bob_amp_scale 0x3f800000=k_techitem_rise_t_max,k_techitem_bob_phase_max,k_techitem_hover_period 0x40490fdb=k_techitem_rise_pi,k_techitem_bob_pi,k_techitem_hover_pi 0x3f000000=k_techitem_rise_half,k_techitem_pickup_snd_min_dist,k_techitem_collect_shrink_scale,k_techitem_hover_bob_height 0x40000000=k_techitem_bob_phase_wrap 0x42b40000=k_techitem_spin_deg_per_sec 0x43b40000=k_techitem_spin_wrap_deg */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif
#include "rs_enums.h"

typedef enum TechItemKind {
    TECH_ADV_BLASTERS     = 0,
    TECH_HOMING_MISSILES  = 1,
    TECH_HOMING_TORPEDOES = 2,
    TECH_HOMING_CLUSTER   = 3,
    TECH_ADV_SHIELD       = 4,
    TECH_ADV_MISSILES     = 5,
    TECH_ADV_TORPEDOES    = 6,
    TECH_ADV_BOMBS        = 7
} TechItemKind;

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ObjFrame;

typedef struct {
    ObjFrame frame;
    Vec3f vel;
} ObjBody;

typedef struct {
    u8 pad0[0x44];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad4[0x04];
    u16 flags;
    u8 padA[0x1E];
    u8 mtx[0x30];
} ModelInst;

typedef struct {
    u8 pad0[0x1C];
    u8 local[0x30];
} ModelNode;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f offset;
} ModelNodeInfo;

typedef struct {
    u16 type;
    u16 f02;
    u16 f04;
    u16 objId;
    u8 pad8[8];
    f32 pos[3];
    f32 rot[3];
    f32 scale[3];
    u8 pad34[0x38];
    u32 kind;
    f32 riseHeight;
    f32 riseSpeed;
    f32 bobAmplitude;
    f32 bobRate;
    s32 collectCounter;
    s32 collectDelta;
    s32 collectFlag;
    s32 collectState;
} TechActor;

typedef struct {
    ModelInst *inst;
    TechActor *actor;
    ObjBody body;
    ModelNode *tnode;
    ModelNodeInfo *nodeInfo;
    f32 cullRadius;
    f32 scale;
    f32 amplitude;
    f32 riseT;
    f32 riseRate;
    f32 riseOffset;
    f32 bobPhase;
    f32 bobRate;
    f32 spin;
    f32 hoverT;
    f32 shrinkRate;
    s8 unseen;
    u8 collected;
} TechVars;

typedef struct {
    u8 pad0[4];
    TechVars *data;
    ObjFrame *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

typedef struct {
    u8 pad0[0x0C];
    s32 cheatFlags;
} GameInfo;

typedef struct {
    u8 pad0[0x0F];
    u8 techPickups;
} MissionStats;

extern f32 float_fmod_wrap(f32, f32);
extern void hal_MtxIdentity(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void quat_to_matrix_convert_b(void *, f32 *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void actor_list_add(u16, GameObj *);
extern void actor_destroy(u16);
extern void Map_AllocNode(TechActor *, f32 *);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern ModelInst *hob_inst_create(char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(s32, ModelInst *, ObjFrame *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, char *, ModelNodeInfo **);
extern void pose_to_mtx34_scaled(void *, ObjFrame *, f32);
extern void pose_set_euler(ObjFrame *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern ObjFrame *Player_GetFrame(s32);
extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern char k_techitem_model_name[];
extern char k_techitem_node_rot_a[];
extern GameInfo g_GameInfo;
extern MissionStats g_MissionStats;
extern u16 g_ObjListIds[];

s32 actor_powerup_handler(GameObj *arg0, u16 arg1, void *arg2) {
    TechVars *item = arg0->data;

    switch (arg1) {
    case MSG_CREATE: {
        TechActor *a = (TechActor *)arg2;
        f32 largest;

        arg0->flags |= 0x110;
        arg0->frame = &item->body.frame;
        pose_set_euler(&item->body.frame, a->rot[0], a->rot[1], a->rot[2]);
        item->body.frame.pos.x = a->pos[0];
        item->body.frame.pos.y = a->pos[1];
        item->body.frame.pos.z = a->pos[2];
        item->body.vel.x = item->body.vel.y = item->body.vel.z = 0.0f;
        item->unseen = 0;
        item->actor = a;
        item->inst = hob_inst_create(k_techitem_model_name);
        item->scale = a->scale[0];
        item->amplitude = a->riseHeight * 0.25f;
        item->riseT = 0.0f;
        item->riseRate = a->riseSpeed;
        item->riseOffset = 0.0f;
        item->bobPhase = 0.0f;
        item->bobRate = 0.0f;
        item->spin = 0.0f;
        item->hoverT = 0.0f;
        item->collected = 0;
        pose_to_mtx34_scaled(item->inst->mtx, &item->body.frame, item->scale);
        arg0->inst = item->inst;

        if (item->actor->scale[1] > item->actor->scale[0]) {
            if (item->actor->scale[1] > item->actor->scale[2]) {
                item->inst->flags |= 0x400;
                largest = item->actor->scale[1];
            } else {
                item->inst->flags |= 0x800;
                largest = item->actor->scale[2];
            }
        } else if (item->actor->scale[0] < item->actor->scale[2]) {
            item->inst->flags |= 0x800;
            largest = item->actor->scale[2];
        } else {
            largest = item->actor->scale[0];
        }
        item->cullRadius = item->inst->def->sphereScale * largest;
        actor_list_add(g_ObjListIds[10], arg0);
        item->tnode = hob_inst_find_node_by_name(item->inst, k_techitem_node_rot_a, &item->nodeInfo);
        break;
    }
    case MSG_DESTROY:
        item->actor->objId = 0xFFFF;
        if (item->collected == 0) {
            Map_AllocNode(item->actor, item->actor->pos);
        }
        hob_inst_destroy(item->inst);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)arg2;

        if (item->collected == 0) {
            f32 lift = 0.0f;
            ObjFrame *pf;
            Vec3f diff;

            if (item->amplitude != 0.0f) {
                item->riseT += dt * item->riseRate;
                if (item->riseT > 1.0f) {
                    item->riseT = 1.0f;
                    item->bobRate = item->actor->bobRate;
                }
                item->riseOffset = (1.0f - __cosf(item->riseT * 3.1415927f * 0.5f)) * item->amplitude;
                lift += item->riseOffset;
            }
            item->bobPhase += dt * item->bobRate;
            if (item->bobPhase > 1.0f) {
                item->bobPhase -= 2.0f;
            }
            lift += __sinf(item->bobPhase * 3.1415927f) * (item->actor->bobAmplitude * 0.25f);
            item->body.frame.pos.y = item->actor->pos[1] - lift;
            pf = Player_GetFrame(0);
            diff.x = pf->pos.x - item->body.frame.pos.x;
            diff.y = pf->pos.y - item->body.frame.pos.y;
            diff.z = pf->pos.z - item->body.frame.pos.z;
            if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z <= item->cullRadius * item->cullRadius) {
                g_MissionStats.techPickups++;
                sndAddEmitter(0, &item->body.frame.pos, &item->body.vel, 18.0f, 0.5f, 0, 0x17, 0x50, 0x14);
                switch (item->actor->kind) {
                case TECH_ADV_BLASTERS:
                    g_GameInfo.cheatFlags |= 0x200;
                    break;
                case TECH_HOMING_MISSILES:
                    g_GameInfo.cheatFlags |= 0x800;
                    break;
                case TECH_HOMING_TORPEDOES:
                    g_GameInfo.cheatFlags |= 0x2000;
                    break;
                case TECH_HOMING_CLUSTER:
                    g_GameInfo.cheatFlags |= 0x4000;
                    break;
                case TECH_ADV_SHIELD:
                    g_GameInfo.cheatFlags |= 0x10000;
                    break;
                case TECH_ADV_MISSILES:
                    g_GameInfo.cheatFlags |= 0x400;
                    break;
                case TECH_ADV_TORPEDOES:
                    g_GameInfo.cheatFlags |= 0x1000;
                    break;
                case TECH_ADV_BOMBS:
                    g_GameInfo.cheatFlags |= 0x8000;
                    break;
                }
                item->collected = 1;
                item->shrinkRate = item->scale * 0.5f;
                Actor_ApplyFlags(item->actor->collectFlag, item->actor->collectState, item->actor->collectCounter, item->actor->collectDelta, 0, 0);
            }
        } else {
            item->scale -= item->shrinkRate;
            if (item->scale <= 0.0f) {
                actor_destroy(arg0->id);
                return 1;
            }
        }
        item->spin += dt * 90.0f;
        item->spin = float_fmod_wrap(item->spin, 360.0f);
        item->hoverT += dt;
        if (item->hoverT >= 1.0f) {
            item->hoverT = 0.0f;
        }
        if (level_obj_in_despawn_range(&item->body.frame.pos) != 0) {
            item->unseen = 0;
        } else {
            item->unseen++;
            if (item->unseen > 0x14) {
                actor_destroy(arg0->id);
                return 1;
            }
        }
        break;
    }
    case MSG_DRAW: {
        void *m = item->tnode->local;
        ModelNodeInfo *info = item->nodeInfo;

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
        rot_matrix_angle_neg_call(m, item->spin);
        vec3_add_inplace(m, 0.0f, __sinf(2.0f * item->hoverT * 3.1415927f) * 0.5f, 0.0f);
        if ((info->flags & 8) && (info->flags & 1)) {
            vec3_add_inplace(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
        } else if ((info->flags & 8) && !(info->flags & 1)) {
            vec3_add_inplace(m, info->offset.x, info->offset.y, info->offset.z);
        } else if (info->flags & 1) {
            vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
        }
        pose_to_mtx34_scaled(item->inst->mtx, &item->body.frame, item->scale);
        Model_Draw(*(s32 *)arg2, item->inst, &item->body.frame, item->cullRadius);
        break;
    }
    }
    return 1;
}
