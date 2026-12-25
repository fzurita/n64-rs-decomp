/* Merged Pure-C TU: main/engine/fx/weapons (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f scale;
    void *frame;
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
typedef struct { u8 pad[0xC]; u32 flags; } HalObj_8005604c;
typedef struct { u8 pad[0x10]; HalObj_8005604c *obj; } Root_8005604c;
typedef struct { u8 pad[0x10]; Root_8005604c *root; } Model_8005604c;
typedef struct {
    f32 x, y, z;
} Vec3f_u2;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Iter;
typedef struct {
    u8 pad0[0x24];
    Vec3f_u2 dir;
} RaySrc;
typedef struct {
    u8 pad0[0xC];
    void *unkC;
} Entity;
typedef struct {
    u8 pad0[0x18];
    f32 dist;
} HitInfo;
typedef struct {
    f32 x, y, z;
} Vec3f_u3;
typedef struct {
    u8 pad0[0x24];
    Vec3f_u3 dir;
} RaySrc_u3;
typedef struct {
    f32 x, y, z;
} Vec3f_u5;
typedef struct {
    f32 x, y, z;
    f32 unkC;
    s16 unk10;
    s16 pad12;
    s32 unk14;
    s8 unk18;
    s8 unk19;
    s16 pad1A;
    f32 unk1C;
} SpawnParams;
typedef struct {
    f32 x, y, z;
} Vec3f_u6;
typedef struct {
    f32 x, y, z;
} Vec3f_u8;
typedef struct {
    s32 unk0;
    Vec3f_u8 pos;
    Vec3f_u8 vel;
    u8 pad1C[0xB6 - 0x1C];
    u16 selfId;
} Mover;
typedef struct {
    u8 pad0[0xC];
    Vec3f_u8 hitPos;
} HitInfo_u8;

extern u8 g_InFrontend;
extern PlayerStats g_MissionStats;
extern s32 g_Difficulty;
extern void *k_weapon_model_names[15];
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern Model_8005604c *g_weapon_models[15];
extern u8 g_laser_snd_free_count;
extern s8 g_laser_snd_free_slots[4];
extern u16 g_weapon_bomb_texmat;
extern u8 g_weapon_phase_idx;
extern f32 g_ScriptValue;
extern Vec3f_u8 g_MissileRayDelta;
extern HitInfo_u8 g_MissileRayHit;

extern s32 Laser_Create(void *, u32, void *);
extern s32 bomb_actor_handler(void *, u32, void *);
extern s32 missile_actor_handler(void *, u32, void *);
extern u16 Player_GetObjId(s32);
extern void Speech_Stub(s32);
extern void *heap_alloc(u32, s32);
extern s32 drive_ring_post_open(s32, s32, s32, void *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u8 drive_ring_post_read(s32, s32, s32, s32, s32, void *);
extern void hob_model_load(void *, s32, s32, s32);
extern Model_8005604c *hob_model_find_simple(void *);
extern void missile_sound_pool_init(void);
extern void explosions_init(void);
extern void *asset_load_file(void *);
extern u16 List_Next(Iter *);
extern u16 actor_list_iter_begin(u16, Iter *);
extern Entity *Obj_Get(u16);
extern s32 heap_free();
extern void DLight_Handler(void);

u16 weapon_fire_projectile(s32 arg0, u16 arg1, void *arg2, Vec3f *arg3, s32 arg4, f32 arg5, f32 arg6) {
    extern s32 actor_create(void *, WeaponParams *, s32, s32);
    extern u16 *g_weapon_info_table;

    WeaponParams p;
    u16 ret;

    if (g_InFrontend == 0 && arg1 == Player_GetObjId(0)) {
        g_MissionStats.shotsFired++;
    }

    p.speed = arg5;
    p.frame = arg2;
    p.type = arg0;
    p.owner = arg1;
    p.target = arg4;

    switch (arg0) {
        case 9:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
        case 8: {
            u16 dmg = g_weapon_info_table[g_Difficulty + 8];
            p.scale.z = 0.1f;
            p.scale.y = 0.1f;
            p.scale.x = 0.1f;
            p.damage = dmg;
            break;
        }

        case 6:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
            p.scale.x = arg3->x * 0.25f;
            p.scale.y = arg3->y * 0.25f;
            p.scale.z = arg3->z * 0.25f;
            p.damage = g_weapon_info_table[g_Difficulty + 4];
            break;

        case 11:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
        case 10: {
            u16 dmg = g_weapon_info_table[g_Difficulty + 12];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case 14:
            p.damage = g_weapon_info_table[g_Difficulty + 12];
            p.scale.x = arg3->x * 0.25f;
            p.scale.y = arg3->y * 0.25f;
            p.scale.z = arg3->z * 0.25f;
            break;

        case 13: {
            u16 dmg = g_weapon_info_table[g_Difficulty + 20];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case 12:
            p.damage = g_weapon_info_table[g_Difficulty + 16];
            goto scale_vec;

        case 2:
        case 3:
        case 4:
        case 5:
            if (g_InFrontend == 0) {
                Speech_Stub(0xFA);
            }
        default:
            if (arg1 == Player_GetObjId(0)) {
                p.damage = g_weapon_info_table[g_Difficulty + 28];
            } else {
                p.damage = g_weapon_info_table[g_Difficulty];
            }
        scale_vec:
            if (arg3 != NULL) {
                p.scale.x = arg3->x * 0.25f;
                p.scale.y = arg3->y * 0.25f;
                p.scale.z = arg3->z * 0.25f;
            } else {
                p.scale.z = 0.25f;
                p.scale.y = 0.25f;
                p.scale.x = 0.25f;
            }
            break;
    }

    p.damage = (u16)((f32)p.damage * arg6);

    switch (arg0) {
        case 11:
            ret = actor_create(missile_actor_handler, &p, 2, 0xC);
            break;
        case 10:
        case 13:
        case 14:
            ret = actor_create(missile_actor_handler, &p, 2, 0x23);
            break;
        case 9:
            ret = actor_create(bomb_actor_handler, &p, 4, 0xC);
            break;
        case 8:
            ret = actor_create(bomb_actor_handler, &p, 4, 0x23);
            break;
        case 12:
            ret = actor_create(Laser_Create, &p, 2, 0x23);
            break;
        case 4:
        case 5:
            ret = actor_create(Laser_Create, &p, 4, 0xC);
            break;
        case 1:
            ret = actor_create(Laser_Create, &p, 4, 0x23);
            break;
        default:
            ret = actor_create(Laser_Create, &p, 2, (arg0 == 0) ? 0x23 : 0xC);
            break;
    }
    return ret;
}

static const char sTieBomb[] = "weapon_spr/tie_bomb";

void weapons_init(void) {
    extern u16 tex_load_single(void *, s32, s32);
    extern void *g_weapon_info_table;
    extern void *g_weapon_lights_pal;

    s32 i;
    s32 slot;
    s8 *p;
    hob_model_load("weapons", 0, 0, 0);
    for (i = 0; i < 15; i++) {
        if (k_weapon_model_names[i] != NULL) {
            g_weapon_models[i] = hob_model_find_simple(k_weapon_model_names[i]);
            g_weapon_models[i]->root->obj->flags |= 0x10000;
        } else {
            g_weapon_models[i] = NULL;
        }
    }
    g_weapon_bomb_texmat = tex_load_single(sTieBomb, 0, 0);
    explosions_init();
    g_weapon_lights_pal = heap_alloc(0x400, 0);
    slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, "lights_PAL", 1);
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, 0x400, g_weapon_lights_pal);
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
    g_weapon_info_table = asset_load_file("weapon_info");
    g_weapon_phase_idx = 0;
    g_ScriptValue = 0.5f;
}

u16 Weapon_FindTargetAhead(RaySrc *arg0, f32 arg1, u16 arg2, u16 arg3, HitInfo *arg4) {
    extern s32 coll_ray_vs_model(void *, RaySrc *, Vec3f_u2 *, HitInfo *);

    Iter iter;
    Vec3f_u2 scaled;
    u16 cur;
    u16 best;
    f32 bestDist;

    scaled.x = arg0->dir.x * arg1;
    scaled.y = arg0->dir.y * arg1;
    best = 0xFFFF;
    bestDist = 2.0f;
    scaled.z = arg0->dir.z * arg1;
    for (cur = actor_list_iter_begin(arg3, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (arg2 == 0xFFFF || arg2 != cur) {
            void *col = Obj_Get(cur)->unkC;
            if (col != NULL && coll_ray_vs_model(col, arg0, &scaled, arg4) != 0) {
                if (arg4->dist < bestDist) {
                    bestDist = arg4->dist;
                    best = cur;
                }
            }
        }
    }
    return best;
}

u16 Weapon_FindTargetNear(RaySrc_u3 *arg0, u16 arg1, f32 arg2, u16 arg3, u16 arg4, void *arg5) {
    extern s32 coll_ray_vs_model(void *, RaySrc_u3 *, Vec3f_u3 *, void *);

    Iter iter;
    Vec3f_u3 scaled;
    u16 cur;

    scaled.x = arg0->dir.x * arg2;
    scaled.y = arg0->dir.y * arg2;
    scaled.z = arg0->dir.z * arg2;
    for (cur = actor_list_iter_begin(arg4, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (cur != arg1 && (arg3 == 0xFFFF || arg3 != cur)) {
            void *col = Obj_Get(cur)->unkC;
            if (col != NULL && coll_ray_vs_model(col, arg0, &scaled, arg5) != 0) {
                return cur;
            }
        }
    }
    return 0xFFFF;
}

void weapons_shutdown(void) {
    extern s32 g_weapon_info_table;
    extern s32 g_weapon_lights_pal;

    heap_free(g_weapon_info_table);
    heap_free(g_weapon_lights_pal);
}

void Shockwave_Spawn(Vec3f_u5 *arg0) {
    extern void actor_create(void *, void *, s32, s32);
    extern s32 g_weapon_lights_pal;

    SpawnParams sp;
    sp.x = arg0->x;
    sp.y = arg0->y - 1.0f;
    sp.z = arg0->z;
    sp.unk14 = g_weapon_lights_pal;
    sp.unk19 = 0x10;
    sp.unkC = 6.0f;
    sp.unk18 = 0;
    sp.unk10 = 0x300;
    sp.unk1C = 20.0f;
    actor_create(&DLight_Handler, &sp, 2, 0xF);
}

void Shockwave_SpawnType(Vec3f_u6 *arg0, s8 arg1) {
    extern void actor_create(void *, void *, s32, s32);
    extern s32 g_weapon_lights_pal;

    SpawnParams sp;
    sp.x = arg0->x;
    sp.y = arg0->y - 1.0f;
    sp.z = arg0->z;
    sp.unk18 = arg1;
    sp.unk14 = g_weapon_lights_pal;
    sp.unk19 = arg1 + 0x10;
    sp.unkC = 6.0f;
    sp.unk10 = 0x300;
    sp.unk1C = 20.0f;
    actor_create(&DLight_Handler, &sp, 2, 0xF);
}

void weapon_reload_bomb_sprite(void) {
    extern u16 tex_load_single();

    g_weapon_bomb_texmat = tex_load_single(sTieBomb, 0, 0);
}

s32 Missile_FindTarget(Mover *arg0, s32 arg1, Vec3f_u8 *arg2, u16 arg3) {
    extern s32 coll_ray_vs_model(void *, Vec3f_u8 *, Vec3f_u8 *, HitInfo_u8 *);

    Iter iter;
    u16 cur;

    g_MissileRayDelta.x = arg0->vel.x * 0.5f;
    g_MissileRayDelta.y = arg0->vel.y * 0.5f;
    g_MissileRayDelta.z = arg0->vel.z * 0.5f;
    if (g_MissileRayDelta.x == 0.0f && g_MissileRayDelta.y == 0.0f && g_MissileRayDelta.z == 0.0f) {
        return 0;
    }
    for (cur = actor_list_iter_begin(arg3, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (arg0->selfId != cur) {
            void *col = Obj_Get(cur)->unkC;
            if (col != NULL && coll_ray_vs_model(col, &arg0->pos, &g_MissileRayDelta, &g_MissileRayHit) != 0) {
                arg2->x = g_MissileRayHit.hitPos.x;
                arg2->y = g_MissileRayHit.hitPos.y;
                arg2->z = g_MissileRayHit.hitPos.z;
                return 1;
            }
        }
    }
    return 0;
}
