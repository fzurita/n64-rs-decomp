/* Merged Pure-C TU: main/text2/frontend/cutscene (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    u32 f_0x0;
    u8 pad_4[0x20];
    u32 f_0x24;
    u8 pad_28[0xc];
} UnkEntry;
typedef struct { u32 unk0; f32 unk4[3]; u8 pad[0x290]; } Viewer_80061320;
typedef struct { u32 unk0; f32 unk4[3]; u8 pad[0x290]; } Viewer_80061348;
typedef struct M2cAutoElem_func_80061370_D_80128988 { u8 pad_0[0x294]; s32 f_0x294; u8 pad_end[0x8]; } M2cAutoElem_func_80061370_D_80128988;
typedef struct { u8 pad0[0x34]; f32 unk34[3]; u8 pad1[0x260]; } Viewer_8006139c;
typedef struct M2cAutoElem_func_800613c4_D_80128988 { u8 pad_0[0x2]; u16 f_0x2; u8 pad_end[0x29C]; } M2cAutoElem_func_800613c4_D_80128988;
typedef struct {
    u8 pad_0x00[0x34];
    f32 scale;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad_0x04[0x24];
    u8 mtx[0x30];
} ModelInst;
typedef struct {
    u8 pad_0x00[0x1c];
    f32 rx;
    f32 ry;
    f32 rz;
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pad_0x34[0x28];
    char *modelName;
    u8 pad_0x60[0x30];
    s32 destroyType;
    f32 dstSx;
    f32 dstSy;
    f32 dstSz;
} ObjVars;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0x0c[0x24];
    ModelInst *model;
    ObjVars *vars;
} Obj613f0;
typedef struct {
    u8 pad_0x00[0x0c];
    u32 f_0x0c;
} UnkArg0;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
    f32 radiusSq;
} ModelDef_u7;
typedef struct {
    ModelDef_u7 *def;
    u32 pad04;
    u16 flags;
    u8 pad0A[0x1E];
    f32 local[12];
} ModelInst_u7;
typedef struct {
    u8 pad00[0x06];
    u16 objId;
    u8 pad08[0x08];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 pad34[0x28];
    char *modelName;
    u8 pad60[0x0C];
    s32 health;
    s32 ev2;
    s32 ev3;
    s32 ev0;
    s32 ev1;
    s32 ev4;
    s32 ev5;
    s32 side;
    s32 inRadarList;
    u8 pad90[3];
    u8 wreck;
    u8 pad94[0x0C];
    s32 playerProof;
    s32 noTarget;
} DestroyableActor;
typedef struct {
    Vec3 pos;
    u8 pad0C[0x18];
    Vec3 vel;
    ModelInst_u7 *inst;
    DestroyableActor *actor;
    f32 radius;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    u8 farTicks;
    u8 isWreck;
    u8 hasGlows;
    u8 pad47;
    u8 glows[1];
} DestroyableVars;
typedef struct {
    u32 pad00;
    DestroyableVars *data;
    void *frame;
    ModelInst_u7 *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    Vec3 *pos;
} ObjHitMsg;
typedef struct {
    Vec3 pos;
    u8 pad0C[0x14];
    f32 impact;
} WorldHit;
typedef struct {
    s32 side;
    u8 pad04[0x14];
    u8 kind;
} ActorNote;
typedef struct {
    u16 pad00;
    u16 type;
    s32 health;
} ActorQuery;

extern char k_str_koelsch_hmt[];
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern u8 g_Players;
extern u16 g_ObjListMisc;
extern s32 g_LoopMode;
extern u8 g_InFrontend;
extern s32 g_GameInfoFlags;
extern u8 g_ExpansionPakPresent;
extern s32 g_CurrentLevelId;
extern s32 g_Difficulty;
extern s32 g_HeightCache;
extern u16 g_ObjListIds[];
extern u16 g_ObjListSolid;

extern u32 drive_entry_stored_size(s32, char *);
extern u8 *heap_alloc(u32, s32);
extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, void *);
extern u8 gsys_UnloadResource(s32, s32);
extern void cutscene_XorDecrypt(void *, u32, s32);
extern void heap_free(void *);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern s16 Rand_Next(void);
extern void c_memcpy(void *, void *, s32);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern void Map_AllocNode(DestroyableActor *, Vec3 *);
extern s32 level_obj_in_despawn_range(Vec3 *);
extern u8 Model_Draw(void *, ModelInst_u7 *, Vec3 *, f32);
extern void pose_to_mtx34_vec_scale(f32 *, Vec3 *, Vec3 *);
extern void pose_set_euler(Vec3 *, f32, f32, f32);
extern void ion_spark_spawn(Vec3 *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern void coll_model_world_center_get(ModelInst_u7 *, Vec3 *);
extern void Sfx_AttachCraftGlows(u8 *, ModelInst_u7 *);
extern void model_flares_submit(u8 *, ModelInst_u7 *, void *);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, f32 *, void *, f32, f32, f32);
extern void Sfx_FreeGlows(u8 *, ModelInst_u7 *);
extern void Sfx_AnimateGlows(u8 *, ModelInst_u7 *, f32);
extern u16 dust_cloud_emitter_spawn(Vec3 *, u16, f32, f32, f32, f32);
extern void Sfx_SpawnSmokePuff(Vec3 *, f32, f32);
extern void actor_local_to_world_pos(u16, f32 *, void *);
extern void fx_random_dir_toward_camera(void *, Vec3 *, f32, s32, s32, u8);
extern void spark_arc_actor_spawn(Vec3 *, u16, f32, s32);
extern void fx_predict_position(Vec3 *, void *, Vec3 *, f32);
extern void sndAddEmitter(s32, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern u8 Cutscene_SpawnTurretActor(char *, void *, Vec3 *, u8);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern f64 fabs(f64);

s32 AddCraft_LoadKoelsch(s32 arg0) {
    u32 sz;
    u8 *buf;
    s32 fh;
    u32 off;
    u16 cnt;
    u16 i;
    s32 res = 0;

    sz = drive_entry_stored_size(g_data_drive, k_str_koelsch_hmt);
    buf = heap_alloc(sz, 0);
    fh = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, k_str_koelsch_hmt, 0);
    drive_ring_post_read(g_GameThreadId, 0, fh, 0, sz, buf);
    gsys_UnloadResource(g_GameThreadId, fh);
    cutscene_XorDecrypt(buf, sz, arg0);

    off = *(u32 *)(buf + 4);
    if (off <= sz && (off & 3) == 0) {
        cnt = *(u16 *)(buf + off);
        if (cnt < 0x29) {
            for (i = 0; i < cnt; i++) {
                UnkEntry *e;
                if (off >= sz) break;
                e = (UnkEntry *)((u8 *)(off + (u32)buf) + 4);
                if (e->f_0x0 == 0 || (e->f_0x0 & 3) != 0 || e->f_0x0 > sz) break;
                if (e->f_0x24 == 0 || (e->f_0x24 & 3) != 0 || e->f_0x24 > sz) break;
                off += 0x34;
            }
            if (i == cnt) {
                res = arg0;
            }
        }
    }
    heap_free(buf);
    return res;
}

static inline void *get_f4(Viewer_80061320 *p) { return &p->unk4; }

void *Player_GetFrame(s32 arg0) {
    extern Viewer_80061320 g_PlayerCraftVars[];

    return get_f4(&g_PlayerCraftVars[arg0]);
}

static inline void *get_f4_u2(Viewer_80061348 *p) { return &p->unk4; }

void *Player_GetFrame2(s32 arg0) {
    extern Viewer_80061348 g_PlayerCraftVars[];

    return get_f4_u2(&g_PlayerCraftVars[arg0]);
}

s32 Player_GetCraftType(s32 arg0) {
    return ((M2cAutoElem_func_80061370_D_80128988 *)&g_Players)[arg0].f_0x294;
}

static inline void *get_f34(Viewer_8006139c *p) { return &p->unk34; }

void *Player_GetZoneList(s32 arg0) {
    extern Viewer_8006139c g_PlayerCraftVars[];

    return get_f34(&g_PlayerCraftVars[arg0]);
}

u16 Player_GetObjId(s32 arg0) {
    return ((M2cAutoElem_func_800613c4_D_80128988 *)&g_Players)[arg0].f_0x2;
}

u8 Cutscene_CreateTurret(UnkArg0 *arg0, Obj613f0 *arg1) {
    extern void hob_inst_destroy(ModelInst *);
    extern ModelInst *hob_inst_create(char *);
    extern void actor_list_add(u16, UnkArg0 *);

    f32 scale;
    char *name;
    f32 sx, sy, sz;

    scale = arg1->model->def->scale;
    hob_inst_destroy(arg1->model);

    switch (arg1->vars->destroyType) {
        default:
            name = arg1->vars->modelName;
            break;
        case 1:
            name = "bld_a_dst";
            break;
        case 2:
            name = "bld_b_dst";
            break;
        case 3:
            name = "bld_c_dst";
            break;
        case 4:
            name = "fueltnk_dst";
            break;
        case 5:
            arg1->model = NULL;
            return 0;
    }

    arg0->f_0x0c = 0;
    arg1->model = hob_inst_create(name);
    hal_MtxSetScale(
        arg1->model->mtx,
        (arg1->vars->dstSx != 0.0f) ? (arg1->vars->dstSx * 0.25f) : (arg1->vars->sx * scale),
        (arg1->vars->dstSy != 0.0f) ? (arg1->vars->dstSy * 0.25f) : (arg1->vars->sy * scale),
        (arg1->vars->dstSz != 0.0f) ? (arg1->vars->dstSz * 0.25f) : (arg1->vars->sz * scale)
    );
    sincos_rotate_buffer_scaled(arg1->model->mtx, arg1->vars->rx);
    rot_matrix_angle_neg_call(arg1->model->mtx, arg1->vars->ry);
    rot_matrix_angle_fill(arg1->model->mtx, arg1->vars->rz);
    vec3_add_inplace(arg1->model->mtx, arg1->x, arg1->y, arg1->z);
    actor_list_add(g_ObjListMisc, arg0);
    return 1;
}

s32 Destroyable_Handler(GameObj *obj, u16 msg, void *data) {
    extern u16 actor_list_add(u16, GameObj *);
    extern ModelInst_u7 *hob_inst_create(char *);
    extern void hob_inst_destroy(ModelInst_u7 *);

    DestroyableVars *generic = obj->data;

    switch (msg) {
    case 1: {
        DestroyableActor *a = (DestroyableActor *)data;
        ModelInst_u7 *inst;
        f32 big;
        u8 swap;

        obj->frame = generic;
        generic->actor = a;
        generic->pos.x = a->pos.x;
        generic->pos.y = a->pos.y;
        generic->pos.z = a->pos.z;
        pose_set_euler(&generic->pos, a->euler.x, a->euler.y, a->euler.z);
        generic->farTicks = 0;
        generic->isWreck = 0;
        generic->vel.x = generic->vel.y = generic->vel.z = 0.0f;
        inst = hob_inst_create(a->modelName);
        generic->inst = inst;
        if (generic->actor->scale.y > generic->actor->scale.x) {
            if (generic->actor->scale.z < generic->actor->scale.y) {
                inst->flags |= 0x400;
                big = generic->actor->scale.y;
            } else {
                inst->flags |= 0x800;
                big = generic->actor->scale.z;
            }
        } else if (generic->actor->scale.x < generic->actor->scale.z) {
            inst->flags |= 0x800;
            big = generic->actor->scale.z;
        } else {
            big = generic->actor->scale.x;
        }
        generic->radius = generic->inst->def->sphereScale * big;
        if (g_InFrontend != 0) {
            swap = Cutscene_SpawnTurretActor(a->modelName, NULL, &a->pos, generic->actor->wreck);
        } else {
            swap = (&generic->actor->health)[g_Difficulty] <= 0;
        }
        if (swap == 0) {
            pose_to_mtx34_vec_scale(generic->inst->local, &generic->pos, &a->scale);
            generic->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 6 : 8], obj);
            if (a->noTarget == 0) {
                generic->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 19 : (a->side == 0 ? 20 : 21)], obj);
            } else {
                generic->targetNode = 0xFFFF;
                obj->flags |= 0x100;
            }
            if (a->inRadarList != 0) {
                generic->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 13 : 12], obj);
            } else {
                generic->radarNode = 0xFFFF;
            }
            generic->objNode = actor_list_add(g_ObjListSolid, obj);
            obj->inst = generic->inst;
            generic->inst->flags |= 0x20;
        } else {
            Cutscene_CreateTurret(obj, generic);
        }
        Sfx_AttachCraftGlows(generic->glows, generic->inst);
        generic->hasGlows = 1;
        break;
    }
    case 2:
        generic->actor->objId = 0xFFFF;
        if (generic->isWreck == 0) {
            Map_AllocNode(generic->actor, &generic->actor->pos);
        }
        Sfx_FreeGlows(generic->glows, generic->inst);
        if (generic->inst != NULL) {
            hob_inst_destroy(generic->inst);
        }
        break;
    case 3:
        if (level_obj_in_despawn_range(&generic->pos) != 0) {
            generic->farTicks = 0;
        } else {
            generic->farTicks++;
            if (generic->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        if (generic->hasGlows != 0 && generic->glows[0] != 0xFF) {
            Sfx_AnimateGlows(generic->glows, generic->inst, *(f32 *)data);
        }
        break;
    case 4:
        generic->hasGlows = Model_Draw(*(void **)data, generic->inst, &generic->pos, generic->radius);
        if (generic->hasGlows != 0 && generic->glows[0] != 0xFF) {
            model_flares_submit(generic->glows, generic->inst, data);
        }
        break;
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        DestroyableActor *a = generic->actor;
        s32 *health = &a->health;
        Vec3 p;
        Vec3 p2;
        Vec3 vel;
        Vec3 center;
        f32 frame[12];

        if (health[g_Difficulty] > 0) {
            if (a->playerProof == 0 || hit->shooterId != Player_GetObjId(0)) {
                health[g_Difficulty] -= hit->damage;
            }
            if (hit->pos != NULL) {
                u8 debris = 0;
                if (g_InFrontend == 0) {
                    if (g_LoopMode == 0) {
                        fx_predict_position(hit->pos, NULL, &p, 0.2f);
                    } else {
                        p = *hit->pos;
                    }
                } else {
                    p = *hit->pos;
                }
                switch (hit->type) {
                case 8:
                case 9:
                    break;
                case 12:
                    spark_arc_actor_spawn(&p, 0xFFFF, 0.4f, 0);
                    break;
                case 10:
                case 11:
                case 13:
                case 14:
                    ion_spark_spawn(&p, 0.6f);
                    debris = 1;
                    break;
                default:
                    ion_spark_spawn(&p, 0.2f);
                    Sfx_SpawnSmokePuff(&p, 0.05f, 0.2f);
                    debris = 1;
                    break;
                }
                if (debris != 0 && (Rand_Next() % 100) < 5) {
                    f32 spin, life, scale;
                    fx_random_dir_toward_camera(NULL, &vel, 0.0f, 0x14, 5, 1);
                    vec3_scale_random_range(&vel, -0.7f, -1.5f);
                    spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                    life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + 0.6f);
                    scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                    Sfx_SpawnDebris(&p, &vel, spin, life, scale);
                }
            }
            sndAddEmitter(0, &generic->pos, &generic->vel, 24.0f, 0.8f, 0, 11, 0x7F, 0x50);
            if (health[g_Difficulty] <= 0) {
                f32 v;
                f32 big;
                f32 half;
                f32 atLeast1;
                s32 count;
                s32 i;
                f32 size;
                f32 life;

                v = sqrtf(generic->inst->def->radiusSq);
                coll_model_world_center_get(generic->inst, &center);
                ion_spark_spawn(&center, v);
                v = (hit->pos != NULL) ? ((WorldHit *)hit->pos)->impact : 1.0f;
                if (v > 3.0f) {
                    c_memcpy(frame, generic, 0x30);
                    actor_local_to_world_pos(obj->id, &frame[9], NULL);
                    shockwave_spawn_raw(2, frame, NULL, 0.8f, 1.0f, 0.4f);
                }
                if (v > 6.0f) {
                    v = 6.0f;
                }
                big = (v > 3.0f) ? 3.0f : ((v < 1.0f) ? 1.0f : v);
                half = v / 2.0f;
                atLeast1 = (v < 1.0f) ? 1.0f : v;
                count = (Rand_Next() % 3) + 4;
                count = (s32)((f32)count * atLeast1);
                if (g_CurrentLevelId == 3 || g_CurrentLevelId == 6 || g_CurrentLevelId == 9 || g_CurrentLevelId == 0xD) {
                    if (g_ExpansionPakPresent == 0 && count > 12) {
                        count = 12;
                    }
                }
                for (i = 0; i < count; i++) {
                    f32 spin, life2, scale2;
                    random_cone_dir(&p2, &vel, generic->radius / 2.0f, 0x3C, 0, 0);
                    p2.x += generic->pos.x;
                    p2.y += generic->pos.y;
                    p2.z += generic->pos.z;
                    vec3_scale_random_range(&vel, 2.0f, 3.5f);
                    spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                    life2 = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + 1.0) * (f64)big);
                    scale2 = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.2f) * (f64)half);
                    Sfx_SpawnDebris(&p2, &vel, spin, life2, scale2);
                }
                v = 2.5f * half;
                if (v < 1.0f) {
                    v = 1.0f;
                }
                if (v > 3.0f) {
                    v = 3.0f;
                }
                coll_model_world_center_get(generic->inst, &center);
                center.y = World_GetHeight(center.x, center.z, &g_HeightCache, NULL);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f)) + 1.5);
                size = (g_GameInfoFlags & 1) ? (v / 1.5f) : v;
                dust_cloud_emitter_spawn(&center, 0xFFFF, size, 0.8f * big, 0.8f * big, life);
                sndAddEmitter(0, &generic->pos, &generic->vel, 24.0f, 0.8f, 0, 0x21, 0x7F, 0x50);
                actor_list_remove(generic->objNode, obj);
                actor_list_remove(generic->sideNode, obj);
                if (generic->radarNode != 0xFFFF) {
                    actor_list_remove(generic->radarNode, obj);
                }
                if (generic->targetNode != 0xFFFF) {
                    actor_list_remove(generic->targetNode, obj);
                }
                if (g_InFrontend == 0) {
                    Actor_ApplyFlags(generic->actor->ev0, generic->actor->ev1, generic->actor->ev2, generic->actor->ev3, generic->actor->ev4, generic->actor->ev5);
                    Ai_CountMode1(obj);
                    actor_entry_mark_dead(obj);
                }
                if (Cutscene_CreateTurret(obj, generic) == 0) {
                    generic->isWreck = 1;
                    if (hit->sourceId != 0xFFFF) {
                        actor_destroy(hit->sourceId);
                    }
                    actor_destroy(obj->id);
                    return 1;
                }
                Sfx_FreeGlows(generic->glows, generic->inst);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case 9: {
        ActorNote *note = (ActorNote *)data;
        if ((u8)note->kind == 8 && (&generic->actor->health)[g_Difficulty] > 0) {
            if (generic->targetNode != 0xFFFF) {
                actor_list_remove(generic->targetNode, obj);
            }
            if (generic->actor->noTarget == 0) {
                generic->targetNode = actor_list_add(g_ObjListIds[note->side == 1 ? 23 : 22], obj);
            }
            actor_list_remove(generic->sideNode, obj);
            generic->sideNode = actor_list_add(g_ObjListIds[note->side == 1 ? 7 : 9], obj);
            if (generic->radarNode != 0xFFFF) {
                actor_list_remove(generic->radarNode, obj);
                if (generic->actor->inRadarList != 0) {
                    generic->radarNode = actor_list_add(g_ObjListIds[note->side == 1 ? 13 : 12], obj);
                }
            }
            obj->flags |= (u16)((3 - (u16)note->side) << 6);
        }
    }
    case 11:
        ((ActorQuery *)data)->type = 0x14;
        ((ActorQuery *)data)->health = (&generic->actor->health)[g_Difficulty];
        return 1;
    }
    return 1;
}
