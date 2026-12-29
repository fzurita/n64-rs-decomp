/* Merged Pure-C TU: main/engine/fx/weapons (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f scale;
    F5_PTR_CELL(void) frame;
    f32 speed;
    s32 type;
    u16 owner;
    u16 target;
    u16 damage;
    u16 pad1E;
} WeaponParams;
typedef struct {
    u32 pad0;
    s32 shotsFired;
} PlayerStats;
typedef struct {
    u16 laserEnemy[4];
    u16 ion[4];
    u16 bomb[4];
    u16 missile[4];
    u16 seeker[4];
    u16 rocket[4];
    u16 pad30[4];
    u16 laserPlayer[4];
} DamageTable;
typedef struct { u8 pad[0xC]; u32 flags; } WeaponHalObject;
typedef struct { u8 pad[0x10]; F5_PTR_CELL(WeaponHalObject) obj; } WeaponModelRoot;
typedef struct { u8 pad[0x10]; F5_PTR_CELL(WeaponModelRoot) root; } WeaponModelDef;
typedef struct {
    u16 listId;
    u16 node;
    u16 next;
} Iter;
typedef struct {
    u8 pad0[0x24];
    Vec3f dir;
} RaySrc;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model;
} Entity;
typedef struct {
    u8 pad0[0xC];
    Vec3f hitPos;
    f32 dist;
} WorldHit;
typedef struct {
    f32 x, y, z;
    f32 radius;
    s16 flags;
    s16 pad12;
    F5_PTR_CELL(void) palette;
    s8 colour;
    s8 colour2;
    s16 pad1A;
    f32 rate;
} DLightParams;
typedef struct {
    s32 modelInst;
    Vec3f pos;
    Vec3f vel;
    u8 pad1C[0xB6 - 0x1C];
    u16 selfId;
} Mover;

extern u8 g_InFrontend;
extern PlayerStats g_MissionStats;
extern s32 g_Difficulty;
extern F5_PTR_CELL(void) k_weapon_model_names[15];
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern F5_PTR_CELL(WeaponModelDef) g_weapon_models[15];
extern u8 g_laser_snd_free_count;
extern s8 g_laser_snd_free_slots[4];
extern u16 g_weapon_bomb_texmat;
extern u8 g_weapon_phase_idx;
extern f32 g_ScriptValue;
extern Vec3f g_MissileRayDelta;
extern WorldHit g_MissileRayHit;
extern F5_PTR_CELL(u16) g_weapon_info_table;
extern F5_PTR_CELL(void) g_weapon_lights_pal;

extern s32 Laser_Create(void *, u32, void *);
extern s32 bomb_actor_handler(void *, u32, void *);
extern s32 missile_actor_handler(void *, u32, void *);
extern u16 Player_GetObjId(s32);
extern void Speech_Stub(s32);
extern void *heap_alloc(u32, s32);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern void hob_model_load(void *, void *, u16, u32);
extern WeaponModelDef *hob_model_find_simple(void *);
extern void missile_sound_pool_init(void);
extern void explosions_init(void);
extern void *asset_load_file(void *);
extern u16 List_Next(Iter *);
extern u16 actor_list_iter_begin(u16, Iter *);
extern Entity *Obj_Get(u16);
extern void heap_free(void *);
extern s32 DLight_Handler(void *, u32, void *);
extern u16 actor_create(void *, void *, s32, s8);
extern u16 tex_load_single(void *, void *, u16);
extern s32 coll_ray_vs_model(void *, void *, Vec3f *, void *);

u16 weapon_fire_projectile(s32 type, u16 owner, void *frame, Vec3f *scale, s32 target, f32 speed, f32 dmg_mult) {
    WeaponParams p;
    u16 ret;

    if (g_InFrontend == 0 && owner == Player_GetObjId(0)) {
        g_MissionStats.shotsFired++;
    }

    p.speed = speed;
    F5_PTR_SET(p.frame, void, frame);
    p.type = type;
    p.owner = owner;
    p.target = target;

    switch (type) {
        case SHOT_AI_BOMB:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
        case SHOT_BOMB: {
            u16 dmg = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 8];
            p.scale.z = 0.1f;
            p.scale.y = 0.1f;
            p.scale.x = 0.1f;
            p.damage = dmg;
            break;
        }

        case SHOT_LASER_TROOPER:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
            p.scale.x = scale->x * 0.25f;
            p.scale.y = scale->y * 0.25f;
            p.scale.z = scale->z * 0.25f;
            p.damage = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 4];
            break;

        case SHOT_AI_MISSILE:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
        case SHOT_MISSILE: {
            u16 dmg = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 12];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case SHOT_CLUSTER:
            p.damage = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 12];
            p.scale.x = scale->x * 0.25f;
            p.scale.y = scale->y * 0.25f;
            p.scale.z = scale->z * 0.25f;
            break;

        case SHOT_TORPEDO: {
            u16 dmg = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 20];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case SHOT_ION:
            p.damage = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 16];
            goto scale_vec;

        case SHOT_LASER_GREEN:
        case SHOT_LASER_ATST:
        case SHOT_LASER_TIE:
        case SHOT_LASER_ATAT:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
        default:
            if (owner == Player_GetObjId(0)) {
                p.damage = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty + 28];
            } else {
                p.damage = F5_PTR_GET(g_weapon_info_table, u16)[g_Difficulty];
            }
        scale_vec:
            if (scale != NULL) {
                p.scale.x = scale->x * 0.25f;
                p.scale.y = scale->y * 0.25f;
                p.scale.z = scale->z * 0.25f;
            } else {
                p.scale.z = 0.25f;
                p.scale.y = 0.25f;
                p.scale.x = 0.25f;
            }
            break;
    }

    p.damage = (u16)((f32)p.damage * dmg_mult);

    switch (type) {
        case SHOT_AI_MISSILE:
            ret = actor_create(missile_actor_handler, &p, 2, 0xC);
            break;
        case SHOT_MISSILE:
        case SHOT_TORPEDO:
        case SHOT_CLUSTER:
            ret = actor_create(missile_actor_handler, &p, 2, 0x23);
            break;
        case SHOT_AI_BOMB:
            ret = actor_create(bomb_actor_handler, &p, 4, 0xC);
            break;
        case SHOT_BOMB:
            ret = actor_create(bomb_actor_handler, &p, 4, 0x23);
            break;
        case SHOT_ION:
            ret = actor_create(Laser_Create, &p, 2, 0x23);
            break;
        case SHOT_LASER_TIE:
        case SHOT_LASER_ATAT:
            ret = actor_create(Laser_Create, &p, 4, 0xC);
            break;
        case SHOT_LASER_HOMING:
            ret = actor_create(Laser_Create, &p, 4, 0x23);
            break;
        default:
            ret = actor_create(Laser_Create, &p, 2, (type == 0) ? 0x23 : 0xC);
            break;
    }
    return ret;
}

static const char sTieBomb[] = "weapon_spr/tie_bomb";

void weapons_init(void) {
    s32 i;
    s32 slot;
    s8 *p;
    hob_model_load("weapons", 0, 0, 0);
    for (i = 0; i < 15; i++) {
        if (F5_PTR_GET(k_weapon_model_names[i], void) != NULL) {
            F5_PTR_SET(g_weapon_models[i], WeaponModelDef, hob_model_find_simple(F5_PTR_GET(k_weapon_model_names[i], void)));
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_weapon_models[i], WeaponModelDef)->root, WeaponModelRoot)->obj, WeaponHalObject)->flags |= 0x10000;
        } else {
            F5_PTR_SET(g_weapon_models[i], WeaponModelDef, NULL);
        }
    }
    g_weapon_bomb_texmat = tex_load_single(sTieBomb, 0, 0);
    explosions_init();
    F5_PTR_SET(g_weapon_lights_pal, void, heap_alloc(0x400, 0));
    slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, "lights_PAL", 1);
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, 0x400, F5_PTR_GET(g_weapon_lights_pal, void));
    gsys_UnloadResource(g_GameThreadId, slot);
    i = 3;
    p = g_laser_snd_free_slots + i;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    i = 4;
    g_laser_snd_free_count = i;
    missile_sound_pool_init();
    F5_PTR_SET(g_weapon_info_table, u16, asset_load_file("weapon_info"));
    g_weapon_phase_idx = 0;
    g_ScriptValue = 0.5f;
}

u16 Weapon_FindTargetAhead(RaySrc *ray, f32 range, u16 ignore_id, u16 list_id, WorldHit *hit) {
    Iter iter;
    Vec3f scaled;
    u16 cur;
    u16 best;
    f32 bestDist;

    scaled.x = ray->dir.x * range;
    scaled.y = ray->dir.y * range;
    best = 0xFFFF;
    bestDist = 2.0f;
    scaled.z = ray->dir.z * range;
    for (cur = actor_list_iter_begin(list_id, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (ignore_id == 0xFFFF || ignore_id != cur) {
            void *col = F5_PTR_GET(Obj_Get(cur)->model, void);
            if (col != NULL && coll_ray_vs_model(col, ray, &scaled, hit) != 0) {
                if (hit->dist < bestDist) {
                    bestDist = hit->dist;
                    best = cur;
                }
            }
        }
    }
    return best;
}

u16 Weapon_FindTargetNear(RaySrc *ray, u16 owner_id, f32 range, u16 ignore_id, u16 list_id, void *hit) {
    Iter iter;
    Vec3f scaled;
    u16 cur;

    scaled.x = ray->dir.x * range;
    scaled.y = ray->dir.y * range;
    scaled.z = ray->dir.z * range;
    for (cur = actor_list_iter_begin(list_id, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (cur != owner_id && (ignore_id == 0xFFFF || ignore_id != cur)) {
            void *col = F5_PTR_GET(Obj_Get(cur)->model, void);
            if (col != NULL && coll_ray_vs_model(col, ray, &scaled, hit) != 0) {
                return cur;
            }
        }
    }
    return 0xFFFF;
}

void weapons_shutdown(void) {
    heap_free(F5_PTR_GET(g_weapon_info_table, u16));
    heap_free(F5_PTR_GET(g_weapon_lights_pal, void));
}

void Shockwave_Spawn(Vec3f *pos) {
    DLightParams sp;
    sp.x = pos->x;
    sp.y = pos->y - 1.0f;
    sp.z = pos->z;
    F5_PTR_SET(sp.palette, void, F5_PTR_GET(g_weapon_lights_pal, void));
    sp.colour2 = 0x10;
    sp.radius = 6.0f;
    sp.colour = 0;
    sp.flags = 0x300;
    sp.rate = 20.0f;
    actor_create(&DLight_Handler, &sp, 2, 0xF);
}

void Shockwave_SpawnType(Vec3f *pos, s8 colour) {
    DLightParams sp;
    sp.x = pos->x;
    sp.y = pos->y - 1.0f;
    sp.z = pos->z;
    sp.colour = colour;
    F5_PTR_SET(sp.palette, void, F5_PTR_GET(g_weapon_lights_pal, void));
    sp.colour2 = colour + 0x10;
    sp.radius = 6.0f;
    sp.flags = 0x300;
    sp.rate = 20.0f;
    actor_create(&DLight_Handler, &sp, 2, 0xF);
}

void weapon_reload_bomb_sprite(void) {
    g_weapon_bomb_texmat = tex_load_single(sTieBomb, 0, 0);
}

s32 Missile_FindTarget(Mover *mover, s32 unused, Vec3f *out_pos, u16 list_id) {
    Iter iter;
    u16 cur;

    g_MissileRayDelta.x = mover->vel.x * 0.5f;
    g_MissileRayDelta.y = mover->vel.y * 0.5f;
    g_MissileRayDelta.z = mover->vel.z * 0.5f;
    if (g_MissileRayDelta.x == 0.0f && g_MissileRayDelta.y == 0.0f && g_MissileRayDelta.z == 0.0f) {
        return 0;
    }
    for (cur = actor_list_iter_begin(list_id, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (mover->selfId != cur) {
            void *col = F5_PTR_GET(Obj_Get(cur)->model, void);
            if (col != NULL && coll_ray_vs_model(col, &mover->pos, &g_MissileRayDelta, &g_MissileRayHit) != 0) {
                out_pos->x = g_MissileRayHit.hitPos.x;
                out_pos->y = g_MissileRayHit.hitPos.y;
                out_pos->z = g_MissileRayHit.hitPos.z;
                return 1;
            }
        }
    }
    return 0;
}
