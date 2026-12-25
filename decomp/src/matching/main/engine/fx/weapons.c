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

extern u8 D_80121709;
extern PlayerStats D_80121748;
extern s32 D_801288b4;
extern void *D_80092dd0[15];
extern s32 D_801288cc;
extern s32 D_801294f0;
extern Model_8005604c *D_8012a1b0[15];
extern u8 D_8012a300;
extern s8 D_8012a304[4];
extern u16 D_8012a308;
extern u8 D_8012a30a;
extern f32 D_8012a30c;
extern Vec3f_u8 D_8012a170;
extern HitInfo_u8 D_8012a180;

extern s32 Laser_Create(void *, u32, void *);
extern s32 bomb_actor_handler(void *, u32, void *);
extern s32 missile_actor_handler(void *, u32, void *);
extern u16 Player_GetObjId(s32);
extern void func_800e182c(s32);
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
    extern u16 *D_8012a1ec;

    WeaponParams p;
    u16 ret;

    if (D_80121709 == 0 && arg1 == Player_GetObjId(0)) {
        D_80121748.shotsFired++;
    }

    p.speed = arg5;
    p.frame = arg2;
    p.type = arg0;
    p.owner = arg1;
    p.target = arg4;

    switch (arg0) {
        case 9:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
        case 8: {
            u16 dmg = D_8012a1ec[D_801288b4 + 8];
            p.scale.z = 0.1f;
            p.scale.y = 0.1f;
            p.scale.x = 0.1f;
            p.damage = dmg;
            break;
        }

        case 6:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
            p.scale.x = arg3->x * 0.25f;
            p.scale.y = arg3->y * 0.25f;
            p.scale.z = arg3->z * 0.25f;
            p.damage = D_8012a1ec[D_801288b4 + 4];
            break;

        case 11:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
        case 10: {
            u16 dmg = D_8012a1ec[D_801288b4 + 12];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case 14:
            p.damage = D_8012a1ec[D_801288b4 + 12];
            p.scale.x = arg3->x * 0.25f;
            p.scale.y = arg3->y * 0.25f;
            p.scale.z = arg3->z * 0.25f;
            break;

        case 13: {
            u16 dmg = D_8012a1ec[D_801288b4 + 20];
            p.scale.z = 0.25f;
            p.scale.y = 0.25f;
            p.scale.x = 0.25f;
            p.damage = dmg;
            break;
        }

        case 12:
            p.damage = D_8012a1ec[D_801288b4 + 16];
            goto scale_vec;

        case 2:
        case 3:
        case 4:
        case 5:
            if (D_80121709 == 0) {
                func_800e182c(0xFA);
            }
        default:
            if (arg1 == Player_GetObjId(0)) {
                p.damage = D_8012a1ec[D_801288b4 + 28];
            } else {
                p.damage = D_8012a1ec[D_801288b4];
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
    extern void *D_8012a1ec;
    extern void *D_8012a310;

    s32 i;
    s32 slot;
    s8 *p;
    hob_model_load("weapons", 0, 0, 0);
    for (i = 0; i < 15; i++) {
        if (D_80092dd0[i] != NULL) {
            D_8012a1b0[i] = hob_model_find_simple(D_80092dd0[i]);
            D_8012a1b0[i]->root->obj->flags |= 0x10000;
        } else {
            D_8012a1b0[i] = NULL;
        }
    }
    D_8012a308 = tex_load_single(sTieBomb, 0, 0);
    explosions_init();
    D_8012a310 = heap_alloc(0x400, 0);
    slot = drive_ring_post_open(D_801294f0, 0, D_801288cc, "lights_PAL", 1);
    drive_ring_post_read(D_801294f0, 0, slot, 0, 0x400, D_8012a310);
    gsys_UnloadResource(D_801294f0, slot);
    i = 3;
    p = D_8012a304 + i;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    i = 4;
    D_8012a300 = i;
    missile_sound_pool_init();
    D_8012a1ec = asset_load_file("weapon_info");
    D_8012a30a = 0;
    D_8012a30c = 0.5f;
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
    extern s32 D_8012a1ec;
    extern s32 D_8012a310;

    heap_free(D_8012a1ec);
    heap_free(D_8012a310);
}

void Shockwave_Spawn(Vec3f_u5 *arg0) {
    extern void actor_create(void *, void *, s32, s32);
    extern s32 D_8012a310;

    SpawnParams sp;
    sp.x = arg0->x;
    sp.y = arg0->y - 1.0f;
    sp.z = arg0->z;
    sp.unk14 = D_8012a310;
    sp.unk19 = 0x10;
    sp.unkC = 6.0f;
    sp.unk18 = 0;
    sp.unk10 = 0x300;
    sp.unk1C = 20.0f;
    actor_create(&DLight_Handler, &sp, 2, 0xF);
}

void Shockwave_SpawnType(Vec3f_u6 *arg0, s8 arg1) {
    extern void actor_create(void *, void *, s32, s32);
    extern s32 D_8012a310;

    SpawnParams sp;
    sp.x = arg0->x;
    sp.y = arg0->y - 1.0f;
    sp.z = arg0->z;
    sp.unk18 = arg1;
    sp.unk14 = D_8012a310;
    sp.unk19 = arg1 + 0x10;
    sp.unkC = 6.0f;
    sp.unk10 = 0x300;
    sp.unk1C = 20.0f;
    actor_create(&DLight_Handler, &sp, 2, 0xF);
}

void weapon_reload_bomb_sprite(void) {
    extern u16 tex_load_single();

    D_8012a308 = tex_load_single(sTieBomb, 0, 0);
}

s32 Missile_FindTarget(Mover *arg0, s32 arg1, Vec3f_u8 *arg2, u16 arg3) {
    extern s32 coll_ray_vs_model(void *, Vec3f_u8 *, Vec3f_u8 *, HitInfo_u8 *);

    Iter iter;
    u16 cur;

    D_8012a170.x = arg0->vel.x * 0.5f;
    D_8012a170.y = arg0->vel.y * 0.5f;
    D_8012a170.z = arg0->vel.z * 0.5f;
    if (D_8012a170.x == 0.0f && D_8012a170.y == 0.0f && D_8012a170.z == 0.0f) {
        return 0;
    }
    for (cur = actor_list_iter_begin(arg3, &iter); cur != 0xFFFF; cur = List_Next(&iter)) {
        if (arg0->selfId != cur) {
            void *col = Obj_Get(cur)->unkC;
            if (col != NULL && coll_ray_vs_model(col, &arg0->pos, &D_8012a170, &D_8012a180) != 0) {
                arg2->x = D_8012a180.hitPos.x;
                arg2->y = D_8012a180.hitPos.y;
                arg2->z = D_8012a180.hitPos.z;
                return 1;
            }
        }
    }
    return 0;
}
