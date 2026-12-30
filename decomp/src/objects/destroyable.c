/* Merged Pure-C TU: main/text2/frontend/cutscene (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

#ifdef PC_PORT
#define WRECK_BYTE_IDX 0
#else
#define WRECK_BYTE_IDX 3
#endif

typedef enum DestroyableWreckType {
    WRECK_BLD_A    = 1,
    WRECK_BLD_B    = 2,
    WRECK_BLD_C    = 3,
    WRECK_FUELTANK = 4,
    WRECK_NONE     = 5
} DestroyableWreckType;

typedef struct {
    CraftVars craft;
    u8 nextHeader[4];
} PlayerCraftSlot;
typedef struct {
    LevelActor hdr;
    Vec3 scale;
    u16 zones[12];
    u32 flags;
    u32 reserved50;
    u32 stateFlags;
    u32 reserved58;
    F5_PTR_CELL(char) modelName;
    s32 validateFlag;
    s32 validateCounter;
    s32 counterMin;
    s32 health;
    s32 ev2;
    s32 ev3;
    s32 ev0;
    s32 ev1;
    s32 ev4;
    s32 ev5;
    s32 side;
    s32 inRadarList;
    union {
        s32 destroyType;
        u8 bytes[4];
    } wreck;
    Vec3 dstScale;
    s32 playerProof;
    s32 noTarget;
} DestroyableActor;
typedef struct {
    ObjFrame frame;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(DestroyableActor) actor;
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
extern PlayerCraftSlot g_PlayerCraftVars[];

extern u32 drive_entry_stored_size(s32, char *);
extern u8 *heap_alloc(u32, s32);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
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
extern u8 Model_Draw(void *, ModelInst *, Vec3 *, f32);
extern void pose_to_mtx34_vec_scale(f32 *, Vec3 *, Vec3 *);
extern void pose_set_euler(Vec3 *, f32, f32, f32);
extern void ion_spark_spawn(Vec3 *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern void coll_model_world_center_get(ModelInst *, Vec3 *);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(u8 *, ModelInst *, void *);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, f32 *, void *, f32, f32, f32);
extern void Sfx_FreeGlows(u8 *, ModelInst *);
extern void Sfx_AnimateGlows(u8 *, ModelInst *, f32);
extern u16 dust_cloud_emitter_spawn(Vec3 *, u16, f32, f32, f32, f32);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void actor_local_to_world_pos(u16, f32 *, void *);
extern void fx_random_dir_toward_camera(void *, Vec3 *, f32, s32, s32, u8);
extern void spark_arc_actor_spawn(Vec3 *, u16, f32, s32);
extern void fx_predict_position(Vec3 *, void *, Vec3 *, f32);
extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern u8 Cutscene_SpawnTurretActor(char *, void *, Vec3 *, u8);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern f64 fabs(f64);
extern void hob_inst_destroy(ModelInst *);
extern ModelInst *hob_inst_create(char *);
extern u16 actor_list_add(u16, GameObj *);

s32 AddCraft_LoadKoelsch(s32 key) {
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
    cutscene_XorDecrypt(buf, sz, key);

    off = *(u32 *)(buf + 4);
    if (off <= sz && (off & 3) == 0) {
        cnt = *(u16 *)(buf + off);
        if (cnt < 0x29) {
            for (i = 0; i < cnt; i++) {
                HalTexInfo *e;
                if (off >= sz) break;
                e = (HalTexInfo *)(F5_PTR(u8, off + F5_PTR_ADDR(buf)) + 4);
                if (F5_PTR_ADDR(e->mip[0]) == 0 || (F5_PTR_ADDR(e->mip[0]) & 3) != 0 || F5_PTR_ADDR(e->mip[0]) > sz) break;
                if (F5_PTR_ADDR(e->name) == 0 || (F5_PTR_ADDR(e->name) & 3) != 0 || F5_PTR_ADDR(e->name) > sz) break;
                off += sizeof(HalTexInfo);
            }
            if (i == cnt) {
                res = key;
            }
        }
    }
    heap_free(buf);
    return res;
}

static inline void *get_player_frame(PlayerCraftSlot *p) { return &p->craft.pos; }

void *Player_GetFrame(s32 playerIdx) {

    return get_player_frame(&g_PlayerCraftVars[playerIdx]);
}

void *Player_GetFrame2(s32 playerIdx) {

    return get_player_frame(&g_PlayerCraftVars[playerIdx]);
}

s32 Player_GetCraftType(s32 playerIdx) {
    return (s32)((PlayerEntry *)&g_Players)[playerIdx].craft.craftSel;
}

static inline void *get_player_zone_list(PlayerCraftSlot *p) { return p->craft.zones; }

void *Player_GetZoneList(s32 playerIdx) {

    return get_player_zone_list(&g_PlayerCraftVars[playerIdx]);
}

u16 Player_GetObjId(s32 playerIdx) {
    return ((PlayerEntry *)&g_Players)[playerIdx].playerObjId;
}

u8 Cutscene_CreateTurret(GameObj *obj, DestroyableVars *modelObj) {
    f32 scale;
    char *name;
    f32 sx, sy, sz;

    scale = F5_PTR_GET(F5_PTR_GET(modelObj->inst, ModelInst)->def, ModelDef)->boundingRadius;
    hob_inst_destroy(F5_PTR_GET(modelObj->inst, ModelInst));

    switch (F5_PTR_GET(modelObj->actor, DestroyableActor)->wreck.destroyType) {
        default:
            name = F5_PTR_GET(F5_PTR_GET(modelObj->actor, DestroyableActor)->modelName, char);
            break;
        case WRECK_BLD_A:
            name = "bld_a_dst";
            break;
        case WRECK_BLD_B:
            name = "bld_b_dst";
            break;
        case WRECK_BLD_C:
            name = "bld_c_dst";
            break;
        case WRECK_FUELTANK:
            name = "fueltnk_dst";
            break;
        case WRECK_NONE:
            F5_PTR_SET(modelObj->inst, ModelInst, NULL);
            return 0;
    }

    F5_PTR_SET(obj->inst, void, NULL);
    F5_PTR_SET(modelObj->inst, ModelInst, hob_inst_create(name));
    hal_MtxSetScale(
        F5_PTR_GET(modelObj->inst, ModelInst)->local,
        (F5_PTR_GET(modelObj->actor, DestroyableActor)->dstScale.x != 0.0f) ? (F5_PTR_GET(modelObj->actor, DestroyableActor)->dstScale.x * 0.25f) : (F5_PTR_GET(modelObj->actor, DestroyableActor)->scale.x * scale),
        (F5_PTR_GET(modelObj->actor, DestroyableActor)->dstScale.y != 0.0f) ? (F5_PTR_GET(modelObj->actor, DestroyableActor)->dstScale.y * 0.25f) : (F5_PTR_GET(modelObj->actor, DestroyableActor)->scale.y * scale),
        (F5_PTR_GET(modelObj->actor, DestroyableActor)->dstScale.z != 0.0f) ? (F5_PTR_GET(modelObj->actor, DestroyableActor)->dstScale.z * 0.25f) : (F5_PTR_GET(modelObj->actor, DestroyableActor)->scale.z * scale)
    );
    sincos_rotate_buffer_scaled(F5_PTR_GET(modelObj->inst, ModelInst)->local, F5_PTR_GET(modelObj->actor, DestroyableActor)->hdr.euler.x);
    rot_matrix_angle_neg_call(F5_PTR_GET(modelObj->inst, ModelInst)->local, F5_PTR_GET(modelObj->actor, DestroyableActor)->hdr.euler.y);
    rot_matrix_angle_fill(F5_PTR_GET(modelObj->inst, ModelInst)->local, F5_PTR_GET(modelObj->actor, DestroyableActor)->hdr.euler.z);
    vec3_add_inplace(F5_PTR_GET(modelObj->inst, ModelInst)->local, modelObj->frame.pos.x, modelObj->frame.pos.y, modelObj->frame.pos.z);
    actor_list_add(g_ObjListMisc, obj);
    return 1;
}

s32 Destroyable_Handler(GameObj *obj, u16 msg, void *data) {
    DestroyableVars *generic = F5_PTR_GET(obj->data, DestroyableVars);

    switch (msg) {
    case MSG_CREATE: {
        DestroyableActor *a = (DestroyableActor *)data;
        ModelInst *inst;
        f32 big;
        u8 swap;

        F5_PTR_SET(obj->frame, void, generic);
        F5_PTR_SET(generic->actor, DestroyableActor, a);
        generic->frame.pos.x = a->hdr.pos.x;
        generic->frame.pos.y = a->hdr.pos.y;
        generic->frame.pos.z = a->hdr.pos.z;
        pose_set_euler(&generic->frame.pos, a->hdr.euler.x, a->hdr.euler.y, a->hdr.euler.z);
        generic->farTicks = 0;
        generic->isWreck = 0;
        generic->frame.vel.x = generic->frame.vel.y = generic->frame.vel.z = 0.0f;
        inst = hob_inst_create(F5_PTR_GET(a->modelName, char));
        F5_PTR_SET(generic->inst, ModelInst, inst);
        if (F5_PTR_GET(generic->actor, DestroyableActor)->scale.y > F5_PTR_GET(generic->actor, DestroyableActor)->scale.x) {
            if (F5_PTR_GET(generic->actor, DestroyableActor)->scale.z < F5_PTR_GET(generic->actor, DestroyableActor)->scale.y) {
                inst->flags |= 0x400;
                big = F5_PTR_GET(generic->actor, DestroyableActor)->scale.y;
            } else {
                inst->flags |= 0x800;
                big = F5_PTR_GET(generic->actor, DestroyableActor)->scale.z;
            }
        } else if (F5_PTR_GET(generic->actor, DestroyableActor)->scale.x < F5_PTR_GET(generic->actor, DestroyableActor)->scale.z) {
            inst->flags |= 0x800;
            big = F5_PTR_GET(generic->actor, DestroyableActor)->scale.z;
        } else {
            big = F5_PTR_GET(generic->actor, DestroyableActor)->scale.x;
        }
        generic->radius = F5_PTR_GET(F5_PTR_GET(generic->inst, ModelInst)->def, ModelDef)->boundRadius * big;
        if (g_InFrontend != 0) {
            swap = Cutscene_SpawnTurretActor(F5_PTR_GET(a->modelName, char), NULL, &a->hdr.pos, F5_PTR_GET(generic->actor, DestroyableActor)->wreck.bytes[WRECK_BYTE_IDX]);
        } else {
            swap = (&F5_PTR_GET(generic->actor, DestroyableActor)->health)[g_Difficulty] <= 0;
        }
        if (swap == 0) {
            pose_to_mtx34_vec_scale(F5_PTR_GET(generic->inst, ModelInst)->local, &generic->frame.pos, &a->scale);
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
            F5_PTR_SET(obj->inst, void, F5_PTR_GET(generic->inst, ModelInst));
            F5_PTR_GET(generic->inst, ModelInst)->flags |= 0x20;
        } else {
            Cutscene_CreateTurret(obj, generic);
        }
        Sfx_AttachCraftGlows(generic->glows, F5_PTR_GET(generic->inst, ModelInst));
        generic->hasGlows = 1;
        break;
    }
    case MSG_DESTROY:
        F5_PTR_GET(generic->actor, DestroyableActor)->hdr.objId = 0xFFFF;
        if (generic->isWreck == 0) {
            Map_AllocNode(F5_PTR_GET(generic->actor, DestroyableActor), &F5_PTR_GET(generic->actor, DestroyableActor)->hdr.pos);
        }
        Sfx_FreeGlows(generic->glows, F5_PTR_GET(generic->inst, ModelInst));
        if (F5_PTR_GET(generic->inst, ModelInst) != NULL) {
            hob_inst_destroy(F5_PTR_GET(generic->inst, ModelInst));
        }
        break;
    case MSG_UPDATE:
        if (level_obj_in_despawn_range(&generic->frame.pos) != 0) {
            generic->farTicks = 0;
        } else {
            generic->farTicks++;
            if (generic->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        if (generic->hasGlows != 0 && generic->glows[0] != 0xFF) {
            Sfx_AnimateGlows(generic->glows, F5_PTR_GET(generic->inst, ModelInst), *(f32 *)data);
        }
        break;
    case MSG_DRAW:
        generic->hasGlows = Model_Draw(F5_PTR_LOAD(data, void), F5_PTR_GET(generic->inst, ModelInst), &generic->frame.pos, generic->radius);
        if (generic->hasGlows != 0 && generic->glows[0] != 0xFF) {
            model_flares_submit(generic->glows, F5_PTR_GET(generic->inst, ModelInst), data);
        }
        break;
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        DestroyableActor *a = F5_PTR_GET(generic->actor, DestroyableActor);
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
            if (F5_PTR_GET(hit->pos, Vec3) != NULL) {
                u8 debris = 0;
                if (g_InFrontend == 0) {
                    if (g_LoopMode == 0) {
                        fx_predict_position(F5_PTR_GET(hit->pos, Vec3), NULL, &p, 0.2f);
                    } else {
                        p = *F5_PTR_GET(hit->pos, Vec3);
                    }
                } else {
                    p = *F5_PTR_GET(hit->pos, Vec3);
                }
                switch (hit->type) {
                case SHOT_BOMB:
                case SHOT_AI_BOMB:
                    break;
                case SHOT_ION:
                    spark_arc_actor_spawn(&p, 0xFFFF, 0.4f, 0);
                    break;
                case SHOT_MISSILE:
                case SHOT_AI_MISSILE:
                case SHOT_TORPEDO:
                case SHOT_CLUSTER:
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
            sndAddEmitter(0, &generic->frame.pos, &generic->frame.vel, 24.0f, 0.8f, 0, 11, 0x7F, 0x50);
            if (health[g_Difficulty] <= 0) {
                f32 v;
                f32 big;
                f32 half;
                f32 atLeast1;
                s32 count;
                s32 i;
                f32 size;
                f32 life;

                v = sqrtf(F5_PTR_GET(F5_PTR_GET(generic->inst, ModelInst)->def, ModelDef)->radiusSq);
                coll_model_world_center_get(F5_PTR_GET(generic->inst, ModelInst), &center);
                ion_spark_spawn(&center, v);
                v = (F5_PTR_GET(hit->pos, Vec3) != NULL) ? ((WorldHit *)F5_PTR_GET(hit->pos, Vec3))->impact : 1.0f;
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
                    p2.x += generic->frame.pos.x;
                    p2.y += generic->frame.pos.y;
                    p2.z += generic->frame.pos.z;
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
                coll_model_world_center_get(F5_PTR_GET(generic->inst, ModelInst), &center);
                center.y = World_GetHeight(center.x, center.z, &g_HeightCache, NULL);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f)) + 1.5);
                size = (g_GameInfoFlags & 1) ? (v / 1.5f) : v;
                dust_cloud_emitter_spawn(&center, 0xFFFF, size, 0.8f * big, 0.8f * big, life);
                sndAddEmitter(0, &generic->frame.pos, &generic->frame.vel, 24.0f, 0.8f, 0, 0x21, 0x7F, 0x50);
                actor_list_remove(generic->objNode, obj);
                actor_list_remove(generic->sideNode, obj);
                if (generic->radarNode != 0xFFFF) {
                    actor_list_remove(generic->radarNode, obj);
                }
                if (generic->targetNode != 0xFFFF) {
                    actor_list_remove(generic->targetNode, obj);
                }
                if (g_InFrontend == 0) {
                    Actor_ApplyFlags(F5_PTR_GET(generic->actor, DestroyableActor)->ev0, F5_PTR_GET(generic->actor, DestroyableActor)->ev1, F5_PTR_GET(generic->actor, DestroyableActor)->ev2, F5_PTR_GET(generic->actor, DestroyableActor)->ev3, F5_PTR_GET(generic->actor, DestroyableActor)->ev4, F5_PTR_GET(generic->actor, DestroyableActor)->ev5);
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
                Sfx_FreeGlows(generic->glows, F5_PTR_GET(generic->inst, ModelInst));
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        ActorNote *note = (ActorNote *)data;
        if ((u8)note->kind == 8 && (&F5_PTR_GET(generic->actor, DestroyableActor)->health)[g_Difficulty] > 0) {
            if (generic->targetNode != 0xFFFF) {
                actor_list_remove(generic->targetNode, obj);
            }
            if (F5_PTR_GET(generic->actor, DestroyableActor)->noTarget == 0) {
                generic->targetNode = actor_list_add(g_ObjListIds[note->side == 1 ? 23 : 22], obj);
            }
            actor_list_remove(generic->sideNode, obj);
            generic->sideNode = actor_list_add(g_ObjListIds[note->side == 1 ? 7 : 9], obj);
            if (generic->radarNode != 0xFFFF) {
                actor_list_remove(generic->radarNode, obj);
                if (F5_PTR_GET(generic->actor, DestroyableActor)->inRadarList != 0) {
                    generic->radarNode = actor_list_add(g_ObjListIds[note->side == 1 ? 13 : 12], obj);
                }
            }
            obj->flags |= (u16)((3 - (u16)note->side) << 6);
        }
    }
    case MSG_QUERY:
        ((ActorQuery *)data)->type = 0x14;
        ((ActorQuery *)data)->health = (&F5_PTR_GET(generic->actor, DestroyableActor)->health)[g_Difficulty];
        return 1;
    }
    return 1;
}
