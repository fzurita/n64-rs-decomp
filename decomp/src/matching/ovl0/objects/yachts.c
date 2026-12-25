/* Merged Pure-C TU: ovl0/objects/yachts (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z, w; } Quat;
typedef struct {
    u8 pad_0[0xC];
    Vec3 f_0xC;
    Vec3 f_0x18;
    u8 pad_1[0x34];
    f32 f_0x58;
    f32 f_0x5C;
    f32 f_0x60;
    u8 pad_2[0x4];
    f32 f_0x68;
    Vec3 f_0x6C;
    Vec3 f_0x78;
} ArgC6;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x44];
    f32 bound_radius;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x5C - 0x34];
    const char *model_name;
    u8 pad60[0x10];
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    s32 spline_speed;
    f32 lift_dist;
    f32 lift_roll;
    s32 path_start;
    s32 reset_blend;
    s32 side;
    s32 in_radar;
    s32 fireproof;
    s32 burnt[6];
    s32 hitPoints[3];
} YachtActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    const char *name;
    AppearObj *appearObj;
    Vec3f *appearPos;
    YachtActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
    Vec3f *pos;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
    } u;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    ModelInst *inst;
    YachtActor *actor;
    s32 ai;
    f32 radius;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 unk48;
    s32 farTicks;
    s32 maxHitPoints;
    s32 hitPoints;
    u8 pad58[0x6C - 0x58];
    Vec3f restFwd;
    Vec3f restUp;
    s32 engine;
    u8 pad88[0xC8 - 0x88];
    u8 engineOn;
    u8 state;
    u8 padCA[2];
    u8 glows;
    u8 padCD[0x104 - 0xCD];
} YachtVars;
typedef struct {
    u8 pad0[4];
    YachtVars *data;
    YachtVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern s32 g_Difficulty;
extern u8 g_InFrontend;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;

extern s32 Ai_InitHealth();
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern void quat_from_cardinal_axis_angle(Quat *, u8, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern f32 __sinf(f32);
extern f64 fabs(f64);
extern void *heap_alloc(s32, s32);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern f32 vec3_length(Vec3f *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern Vec3f *Obj_GetFrame(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(YachtVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(s32, ModelInst *, YachtVars *, f32);
extern void pose_to_mtx34_vec_scale(Mat3x4 *, YachtVars *, Vec3f *);
extern void pose_set_euler(YachtVars *, f32, f32, f32);
extern void ion_spark_spawn(Vec3f *, f32);
extern void explosion_spawn_tiny(Vec3f *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Sfx_AttachCraftGlows(u8 *, ModelInst *);
extern void model_flares_submit(u8 *, ModelInst *, void *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn_flat(Vec3f *, s32, s32, f32, f32);
extern void Sfx_FreeGlows(u8 *, ModelInst *);
extern void Sfx_AnimateGlows(u8 *, ModelInst *, f32);
extern void weapon_hit_fx_spawn(void *);
extern void spark_arc_actor_spawn(s32, u16, f32, s32);
extern void fx_predict_position(Vec3f *, s32, Vec3f *, f32);
extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void _sndRemoveEmitter(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void L3d_CheckZone(YachtVars *, f32, u8 *);
extern void actor_ai_create(s32 *, s32, GameObj *, void (*)(void), void *);
extern void actor_ai_destroy(s32 *);
extern void actor_ai_despawn_if_flagged(s32);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(GameObj *, void *);
extern void Ai_OnDestroyed(s32, s32, YachtActor *, s32, s32 *);
extern void Ai_SaveState(s32, YachtActor *);
extern s32 ai_get_hp(s32);
extern s32 ai_sub_hp(s32, u16);
extern s32 ai_get_faction(s32);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern void ai_movement_stop(s32);
extern void ai_path_attach_ex(s32, void *, s32, s32, f32, f32, f32);
extern void AiMove_Update(s32, f32);
extern void ai_path_set_trail_params(s32, s32, u8, u8, s32, s32);
extern void ai_path_update_flags(s32, s32, s32);
extern void ai_path_trigger_pitch_up(s32);
extern void ai_path_set_speed(s32, f32, f32, f32, s32);
extern void ai_path_apply_impulse(s32, Vec3f *);

void Yacht_OnAiReset(void *arg0, s32 arg1, void *arg2) {
    extern s32 Rand_Next(void);
    extern void Ai_SetMode();

    f32 temp_f0; f32 temp_f0_2; s32 temp_v0; s32 temp_v0_2; s32 temp_v0_3; u8 *temp_s1; u8 *temp_s2;
    temp_s1 = *(u8 **)((s8 *)arg0 + 4);
    temp_s2 = *(u8 **)(temp_s1 + 0x34);
    Ai_InitHealth(*(s32 *)(temp_s1 + 0x38), temp_s2 + 0x6C, temp_s2);
    Ai_SetMode(*(s32 *)(temp_s1 + 0x38), *(s32 *)(*(u8 **)(temp_s1 + 0x34) + 0xA4));
    if (!(*(u16 *)((s8 *)arg0 + 0x14) & 0x20)) {
        temp_v0_2 = *(s32 *)(temp_s2 + 0x58);
        *(s32 *)(temp_s1 + 0x50) = temp_v0_2;
        if (temp_v0_2 == 0) {
            temp_v0_3 = *(s32 *)((u8 *)(g_Difficulty * 4 + (u32)temp_s2) + 0xC8);
            *(s32 *)(temp_s1 + 0x50) = temp_v0_3;
            if (temp_v0_3 == 0) { *(s32 *)(temp_s1 + 0x50) = 1; }
        }
        *(s32 *)(temp_s1 + 0x54) = *(s32 *)((u8 *)(g_Difficulty * 4 + (u32)temp_s2) + 0xC8);
    } else {
        temp_s2 = *(u8 **)((s8 *)arg2 + 0xC);
        temp_v0 = *(s32 *)((u8 *)(g_Difficulty * 4 + (u32)temp_s2) + 0xC8);
        *(s32 *)(temp_s1 + 0x50) = temp_v0;
        if (temp_v0 == 0) { *(s32 *)(temp_s1 + 0x50) = 1; }
        *(s32 *)(temp_s1 + 0x54) = *(s32 *)(temp_s1 + 0x50);
    }
    if (*(s32 *)(temp_s1 + 0x54) > 0) { *(s8 *)(temp_s1 + 0xC9) = 0; } else { *(s8 *)(temp_s1 + 0xC9) = 2; }
    *(s32 *)(temp_s1 + 0x58) = 0;
    temp_f0 = (f32)(Rand_Next() & 0x7F) - 64.0f;
    *(s32 *)(temp_s1 + 0x5C) = 0;
    *(f32 *)(temp_s1 + 0x60) = __builtin_fabsf(temp_f0 / 320.0f);
    temp_f0_2 = (f32)(Rand_Next() & 0x7F) - 64.0f;
    *(s32 *)(temp_s1 + 0x68) = 0;
    *(f32 *)(temp_s1 + 0x64) = __builtin_fabsf(temp_f0_2 / 320.0f);
    *(Vec3 *)(temp_s1 + 0x6C) = *(Vec3 *)(temp_s1 + 0xC);
    *(Vec3 *)(temp_s1 + 0x78) = *(Vec3 *)(temp_s1 + 0x18);
    *(s8 *)(temp_s1 + 0xC8) = 0;
}

void Yacht_UpdateBob(ArgC6 *arg0, f32 arg1) {
    Quat sp10;
    Quat sp20;
    Quat sp30;
    Vec3 sp40;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    temp_f2 = arg0->f_0x58 + (arg1 * arg0->f_0x60);
    arg0->f_0x58 = temp_f2;
    if (temp_f2 > 1.0f) {
        arg0->f_0x58 = temp_f2 - 2.0f;
    }
    temp_f2_2 = arg0->f_0x5C + (arg1 * arg0->f_0x60);
    arg0->f_0x5C = temp_f2_2;
    if (temp_f2_2 > 1.0f) {
        arg0->f_0x5C = temp_f2_2 - 2.0f;
    }
    temp_f0 = arg0->f_0x68 + (arg1 * 0.5f);
    arg0->f_0x68 = temp_f0;
    if (temp_f0 > 1.0f) {
        arg0->f_0x68 = 1.0f;
    }
    quat_from_cardinal_axis_angle(&sp10, 0, __sinf(arg0->f_0x58 * 3.1415927f) * arg0->f_0x68);
    quat_from_cardinal_axis_angle(&sp20, 2, __sinf(arg0->f_0x5C * 3.1415927f) * arg0->f_0x68);
    hal_QuatMul(&sp20, &sp10, &sp30);
    quat_rotate_vector(&sp30, &arg0->f_0x6C, &sp40);
    arg0->f_0xC = sp40;
    quat_rotate_vector(&sp30, &arg0->f_0x78, &sp40);
    arg0->f_0x18 = sp40;
}

s32 Yacht_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern s16 Rand_Next(void);
    extern void Ai_SetMode(s32, s32);

    YachtVars *yacht = arg0->data;
    Vec3f p;
    Vec3f v;

    switch (arg1) {
    case 1:
    case 8: {
        YachtActor *a = (YachtActor *)arg2;
        SpawnAltParams *alt = (SpawnAltParams *)arg2;
        u8 *pathName;
        s32 i;

        yacht = (YachtVars *)heap_alloc(0x104, 0);
        arg0->data = yacht;
        if ((arg0->flags & 0x20) == 0) {
            yacht->actor = a;
            yacht->pos.x = a->pos.x;
            yacht->pos.y = a->pos.y;
            yacht->pos.z = a->pos.z;
            pathName = (u8 *)((u32)a->path_off + (u32)a);
        } else {
            a = alt->cloneParam;
            yacht->actor = a;
            if (alt->appearObj->noHealth == 3) {
                yacht->pos = *alt->appearPos;
                pathName = (u8 *)alt->name;
            } else {
                yacht->pos.x = 0.0f;
                yacht->pos.y = 0.0f;
                yacht->pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        yacht->inst = hob_inst_create(a->model_name);
        pose_set_euler(yacht, a->rot.x, a->rot.y, a->rot.z);
        yacht->vel.x = yacht->vel.y = yacht->vel.z = 0.0f;
        hal_MtxSetScale(&yacht->inst->mat, a->scale.x, a->scale.y, a->scale.z);
        sincos_rotate_buffer_scaled(&yacht->inst->mat, a->rot.x);
        rot_matrix_angle_neg_call(&yacht->inst->mat, a->rot.y);
        rot_matrix_angle_fill(&yacht->inst->mat, a->rot.z);
        vec3_add_inplace(&yacht->inst->mat, yacht->pos.x, yacht->pos.y, yacht->pos.z);
        arg0->frame = yacht;
        arg0->inst = yacht->inst;
        yacht->objNode = actor_list_add(g_ObjListIds[0x1C / 2], arg0);
        yacht->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : ((a->side == 0) ? (0x2C / 2) : (0x2A / 2))], arg0);
        yacht->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xA / 2) : 0], arg0);
        if (a->in_radar != 0) {
            yacht->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            yacht->radarNode = 0xFFFF;
        }
        yacht->radius = yacht->inst->def->bound_radius * yacht->actor->scale.x * 1.25f;
        actor_ai_create(&yacht->ai, 0, arg0, Yacht_OnAiReset, (arg1 != 1) ? (void *)alt : NULL);
        if (yacht->state != 2 && pathName[0] != '-') {
            void *spline = Actor_Find(pathName);
            ai_path_attach_ex(yacht->ai, spline, yacht->actor->spline_speed, yacht->actor->path_start,
                               yacht->actor->lift_dist, yacht->actor->lift_roll, 0.5f);
            ai_path_update_flags(yacht->ai, 1, 0);
            ai_path_set_speed(yacht->ai, (f32)yacht->hitPoints / (f32)yacht->maxHitPoints, 0.0f, 0.0f, 1);
            yacht->state = 1;
            if (a->reset_blend != 0) {
                ai_path_trigger_pitch_up(yacht->ai);
            }
            yacht->engineOn = 1;
            sndAddEmitterEx(&yacht->engine, &yacht->pos, &yacht->vel, 10.0f, 0.1f, 0xF, 0x35, 1, 0x6E, 0x28);
        }
        yacht->farTicks = 0;
        yacht->unk48 = 0;
        if (yacht->hitPoints <= 0) {
            for (i = 0; i < 6; i++) {
                spark_arc_actor_spawn(0, arg0->id, 0.6f, 1);
            }
        }
        Sfx_AttachCraftGlows(&yacht->glows, yacht->inst);
        break;
    }
    case 2:
        if (yacht->engineOn == 1) {
            _sndRemoveEmitter(&yacht->engine);
        }
        Ai_OnDestroyed(yacht->ai, ai_get_hp(yacht->ai) <= 0, yacht->actor, 0, yacht->actor->destroyed);
        actor_ai_destroy(&yacht->ai);
        Sfx_FreeGlows(&yacht->glows, yacht->inst);
        hob_inst_destroy(yacht->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        L3d_CheckZone(yacht, dt, yacht->actor->zones);
        switch (yacht->state) {
        case 0:
            break;
        case 1:
            AiMove_Update(yacht->ai, dt);
            break;
        case 3: {
            s32 count = (s16)(Rand_Next() % 5) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                f32 spin;
                f32 life;
                f32 scale;
                random_cone_dir(&p, &v, yacht->radius * 0.5f, 0x5A, 0, 0);
                p.x += yacht->pos.x;
                p.y += yacht->pos.y;
                p.z += yacht->pos.z;
                vec3_scale_random_range(&v, 2.0f, 4.0f);
                spin = (f32)(fabs((f64)((((f32)(Rand_Next() & 0x7F) - 64.0f) / 32.0f) * 5.0f)) + 20.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                Sfx_SpawnDebris(&p, &v, spin, life, scale);
            }
            shockwave_spawn_flat(&yacht->pos, 0, 0, 2.5f, 1.0f);
            ion_spark_spawn(&yacht->pos, yacht->radius * 3.0f);
            sndAddEmitter(0, &yacht->pos, &yacht->vel, 24.0f, 0.8f, 0, 0x22, 0x7D, 0x50);
            actor_destroy(arg0->id);
            return 1;
        }
        case 2:
            Yacht_UpdateBob(yacht, dt);
            break;
        default:
            break;
        }
        if (yacht->actor->removeWhenFar == 0 || level_obj_in_despawn_range(yacht) != 0) {
            yacht->farTicks = 0;
        } else {
            yacht->farTicks++;
            if (yacht->farTicks > 0x14) {
                actor_destroy(arg0->id);
                return 1;
            }
        }
        if (yacht->glows != 0xFF) {
            Sfx_AnimateGlows(&yacht->glows, yacht->inst, *(f32 *)arg2);
        }
        actor_ai_despawn_if_flagged(yacht->ai);
        break;
    }
    case 4:
        pose_to_mtx34_vec_scale(&yacht->inst->mat, yacht, &yacht->actor->scale);
        if (Model_Draw(*(s32 *)arg2, yacht->inst, yacht, yacht->radius) != 0 && yacht->glows != 0xFF) {
            model_flares_submit(&yacht->glows, yacht->inst, arg2);
        }
        if (yacht->engineOn == 1) {
            sndUpdateEmitter(&yacht->engine, &yacht->pos, &yacht->vel, 0x6E);
        }
        break;
    case 6: {
        u16 *who = (u16 *)arg2;
        if (*who != 0xFFFF) {
            Vec3f *other = Obj_GetFrame(*who);
            f32 len;
            p.x = yacht->pos.x - other->x;
            p.y = yacht->pos.y - other->y;
            p.z = yacht->pos.z - other->z;
            len = vec3_length(&p);
            if (len > 0.0f) {
                p.x = (p.x / len) * 0.2f;
                p.y = (p.y / len) * 0.2f;
                p.z = (p.z / len) * 0.2f;
                ai_path_apply_impulse(yacht->ai, &p);
            }
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (hit->type == 0xC && yacht->actor->fireproof == 0) {
            if (hit->pos != NULL) {
                fx_predict_position(hit->pos, 0, &p, 0.2f);
                explosion_spawn_tiny(&p, 0.4f);
            }
            if (yacht->hitPoints > 0) {
                sndAddEmitter(0, &yacht->pos, &yacht->vel, 20.0f, 0.3f, 0, 0x34, 0x7D, 0x50);
                if (ai_get_faction(yacht->ai) == 1 && g_InFrontend == 0) {
                    Speech_Stub(0x1F4);
                }
                yacht->hitPoints -= hit->damage;
                if (yacht->hitPoints <= 0) {
                    s32 i;
                    yacht->hitPoints = 0;
                    if ((arg0->flags & 0x20) == 0) {
                        ((YachtActor *)((u32)(g_Difficulty * 4) + (u32)yacht->actor))->hitPoints[0] = 0;
                        Ai_SaveState(yacht->ai, yacht->actor);
                    }
                    sndAddEmitter(0, &yacht->pos, &yacht->vel, 24.0f, 0.8f, 0, 0x43, 0x7E, 0x5A);
                    Actor_ApplyFlags(yacht->actor->burnt[2], yacht->actor->burnt[3], yacht->actor->burnt[0],
                                  yacht->actor->burnt[1], yacht->actor->burnt[4], yacht->actor->burnt[5]);
                    for (i = 0; i < 6; i++) {
                        spark_arc_actor_spawn(0, arg0->id, 0.6f, 1);
                    }
                }
                ai_path_set_speed(yacht->ai, (f32)yacht->hitPoints / (f32)yacht->maxHitPoints,
                                   (yacht->hitPoints > 0) ? 0.1f : 0.0f, 4.0f, 1);
            }
        } else if (ai_get_hp(yacht->ai) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(0, &yacht->pos, &yacht->vel, 18.0f, 0.3f, 0, 0x4E, 0x78, 0x28);
            if (ai_get_faction(yacht->ai) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(yacht->ai, hit->damage) <= 0) {
                yacht->state = 3;
                actor_list_remove(yacht->objNode, arg0);
                actor_list_remove(yacht->targetNode, arg0);
                actor_list_remove(yacht->sideNode, arg0);
                if (yacht->radarNode != 0xFFFF) {
                    actor_list_remove(yacht->radarNode, arg0);
                }
                actor_list_add(g_ObjListMisc, arg0);
                Actor_ApplyFlags(yacht->actor->destroyed[2], yacht->actor->destroyed[3], yacht->actor->destroyed[0],
                              yacht->actor->destroyed[1], yacht->actor->destroyed[4], yacht->actor->destroyed[5]);
                Ai_CountMode1(arg0);
                actor_entry_mark_dead(arg0);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case 9: {
        NoteMsg *note = (NoteMsg *)arg2;
        switch (note->kind) {
        case 1:
            ai_path_set_trail_params(yacht->ai, note->u.i, note->f9, note->fA, note->f8, note->f4);
            break;
        case 2:
            if (note->u.f == 0.0f) {
                ai_movement_stop(yacht->ai);
                yacht->state = 2;
                yacht->restFwd = yacht->fwd;
                yacht->restUp = yacht->up;
            }
            break;
        case 8:
            if (ai_get_hp(yacht->ai) > 0) {
                actor_list_remove(yacht->targetNode, arg0);
                yacht->targetNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                actor_list_remove(yacht->sideNode, arg0);
                yacht->sideNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (yacht->radarNode != 0xFFFF) {
                    actor_list_remove(yacht->radarNode, arg0);
                    if (yacht->actor->in_radar != 0) {
                        yacht->radarNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                Ai_SetMode(yacht->ai, note->u.i);
            }
            break;
        default:
            break;
        }
        break;
    }
    case 7:
        Ai_ForwardHit(arg0, arg2);
        break;
    default:
        break;
    }
    return 1;
}
