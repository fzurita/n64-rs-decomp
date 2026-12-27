/* Merged Pure-C TU: main/engine/game/quad_particles (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum SfxSprayType {
    SFX_SPRAY_ATTACHED = 0,
    SFX_SPRAY_RING     = 1,
    SFX_SPRAY_SPLASH   = 2,
    SFX_SPRAY_COLUMN   = 3
} SfxSprayType;

typedef struct { u8 pad0[0xC]; s32 accelX; f32 accelY; s32 accelZ; u8 pad18[8]; u8 isPoint; u8 pad21[0xF]; } ParticleForce;
typedef struct {
    s16 flags;
    u16 pad2;
    f32 scaleU;
    f32 scaleV;
    s32 extraFlags;
    u8 active;
    u8 pad11[3];
    u32 name[4];
} HalMaterialDesc;
typedef struct { u8 pad[8]; F5_PTR_CELL(void) obj; } ModelNode;
typedef struct { u8 pad[0x1C]; F5_PTR_CELL(ModelNode) node; } ModelInstRoot;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 c[4];
} Color4;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} SfxFrame;
typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad04[0x24];
    u32 local;
} ModelInst;
typedef struct {
    SfxFrame frame;
    F5_PTR_CELL(ModelInst) inst;
    Vec3f size;
    Color4 tint;
    f32 radius;
    f32 age;
    f32 arcHeight;
    f32 arc;
    f32 arcSpeed;
    f32 strength;
    f32 growth;
    f32 rate;
    u16 objId;
    u16 ref;
    u8 type;
    u8 flag;
} SfxSpray;
typedef struct {
    F5_PTR_CELL(Vec3f) dims;
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(Color4) dir;
    f32 grow;
    f32 invLife;
    f32 reserved14;
    f32 extra;
    u16 parentObj;
    u16 type;
} SfxSprayParams;
typedef struct {
    u32 handler;
    F5_PTR_CELL(SfxSpray) data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
} DrawMsgArgs;

extern char k_str_gnrc_wtrspray[];
extern char k_str_wtrspray[];
extern u32 k_str_waterwhite_1[];
extern char k_str_gnrc_wtrspray_anm[];
extern f32 g_lastDecalTime;
extern f32 g_sfxNextStrikeTime;
extern f32 g_sfxNextImpactTime;
extern ParticleForce g_sfxForceDust;
extern ParticleForce g_sfxForceUpward;
extern ParticleForce g_sfxForceSmoke;
extern u8 g_sfxWaterSpray;
extern u8 g_ExpansionPakPresent;
extern f32 g_WaterAmpY;
extern s32 g_HeightCache;
extern u16 g_ObjListMisc[1];

extern void heap_free(void *);
extern u8 hal_MaterialFree(u16);
extern u16 hal_MaterialFind(void *);
extern u16 hal_MaterialCreateAuto(HalMaterialDesc *, void *, s32);
extern u16 TexAnim_Load(void *, void *);
extern void TexAnim_Play(u16, f32, u16);
extern void tex_hdr_relocate(void *, void *);
extern void hob_model_load(void *, void *, u16, u32);
extern void hob_mesh_replace_material(void *, u16, u16);
extern u8 *asset_load_file(void *);
extern f64 fabs(f64);
extern u32 heap_largest_free_cell_size(void);
extern s32 Rand_Next(void);
extern s32 coldtbl_record_bytes_total(void);
extern f32 math_scalar_util(f32);
extern f32 __sinf(f32);
extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern void List_Free(u16);
extern SfxFrame *Obj_GetFrame(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern ModelInst *hob_inst_create_cloned_mesh(char *);
extern void hob_inst_tint_vertex_colors(ModelInst *, Color4 *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void Model_SetDrawFlags(ModelInst *, void *, u32, s32);
extern void pose_to_mtx34_vec_scale(void *, SfxFrame *, Vec3f *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern void shockwave_spawn_oriented(Vec3f *, void *, void *, f32, f32, f32);
extern void *hob_inst_create(void *);
extern void hob_inst_destroy(void *);

void quad_particle_palettes_init(void) {
    HalMaterialDesc desc;
    ModelInstRoot *inst;
    u16 mat, newMat;
    u8 *data;
    g_lastDecalTime = 0.0f;
    g_sfxForceDust.isPoint = 0;
    g_sfxForceDust.accelX = 0;
    g_sfxForceDust.accelZ = 0;
    g_sfxForceUpward.isPoint = 0;
    g_sfxForceUpward.accelX = 0;
    g_sfxForceUpward.accelZ = 0;
    g_sfxForceSmoke.isPoint = 0;
    g_sfxForceSmoke.accelX = 0;
    g_sfxForceSmoke.accelZ = 0;
    g_sfxForceDust.accelY = 2.0f;
    g_sfxForceUpward.accelY = 1.5f;
    g_sfxForceSmoke.accelY = 0.5f;
    hob_model_load(k_str_gnrc_wtrspray, 0, 0, 0);
    inst = hob_inst_create(k_str_wtrspray);
    mat = hal_MaterialFind(&k_str_waterwhite_1);
    hal_MaterialFree(mat);
    data = asset_load_file(k_str_gnrc_wtrspray_anm);
    desc.flags = 1;
    desc.extraFlags = 0;
    desc.active = 1;
    desc.scaleU = 1.0f;
    desc.scaleV = 1.0f;
    __builtin_memcpy(desc.name, k_str_waterwhite_1, 13);
    tex_hdr_relocate(data + 4, data + 4);
    newMat = hal_MaterialCreateAuto(&desc, data + 4, 0);
    heap_free(data);
    hob_mesh_replace_material(F5_PTR_GET(F5_PTR_GET(inst->node, ModelNode)->obj, void), mat, newMat);
    hob_inst_destroy(inst);
    TexAnim_Play(TexAnim_Load(&k_str_waterwhite_1, k_str_gnrc_wtrspray_anm), 12.0f, 0);
    g_sfxWaterSpray = 1;
    g_sfxNextStrikeTime = 0.0f;
    g_sfxNextImpactTime = 0.0f;
}

s32 actor_water_spray_handler(GameObj *obj, u16 msg, void *data) {
    SfxSpray *water = F5_PTR_GET(obj->data, SfxSpray);

    switch (msg) {
    case MSG_CREATE: {
        SfxSprayParams *p = (SfxSprayParams *)data;
        f32 big;

        if (g_ExpansionPakPresent == 0 && p->parentObj == 0xFFFF && (heap_largest_free_cell_size() < 0x4E20U || coldtbl_record_bytes_total() < 0x7530)) {
            water->ref = 0xFFFF;
            F5_PTR_SET(water->inst, ModelInst, NULL);
            actor_destroy(obj->id);
            return 1;
        }
        water->objId = p->parentObj;
        water->size = *F5_PTR_GET(p->dims, Vec3f);
        big = water->size.x > water->size.y ? water->size.x : water->size.y;
        if (water->size.z > big) {
            big = water->size.z;
        }
        water->type = (u8)p->type;
        switch (water->type) {
        case SFX_SPRAY_ATTACHED:
            F5_PTR_SET(water->inst, ModelInst, hob_inst_create(k_str_wtrspray));
            Model_SetDrawFlags(F5_PTR_GET(water->inst, ModelInst), NULL, 0x09010000, 0);
            water->frame = *Obj_GetFrame(water->objId);
            water->frame.pos.y = World_GetHeight(water->frame.pos.x, water->frame.pos.z, &g_HeightCache, NULL);
            water->frame.vel.x = water->frame.vel.y = water->frame.vel.z = 0.0f;
            water->ref = Obj_MakeRef(0xFFFF, water->objId);
            if (water->ref == 0xFFFF) {
                actor_destroy(obj->id);
                return 1;
            }
            water->radius = F5_PTR_GET(F5_PTR_GET(water->inst, ModelInst)->def, ModelDef)->sphereScale * big;
            water->arc = (f32)fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f));
            water->arcSpeed = water->size.y;
            water->arcHeight = (f32)fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f));
            water->flag = 1;
            water->strength = 1.0f;
            break;
        case SFX_SPRAY_RING:
        case SFX_SPRAY_SPLASH:
        case SFX_SPRAY_COLUMN:
            F5_PTR_SET(water->inst, ModelInst, hob_inst_create_cloned_mesh(k_str_wtrspray));
            Model_SetDrawFlags(F5_PTR_GET(water->inst, ModelInst), NULL, 0x09010000, 0);
            water->frame.pos = *F5_PTR_GET(p->pos, Vec3f);
            water->frame.fwd.x = 0.0f;
            water->frame.fwd.y = 0.0f;
            water->frame.fwd.z = 1.0f;
            water->frame.up.x = 0.0f;
            water->frame.up.y = 1.0f;
            water->frame.up.z = 0.0f;
            water->frame.vel.x = water->frame.vel.y = water->frame.vel.z = 0.0f;
            water->growth = p->grow;
            water->rate = p->invLife;
            water->age = 0.0f;
            if (water->type == 3) {
                water->tint = *F5_PTR_GET(p->dir, Color4);
            } else {
                water->tint.c[0] = 0xFF;
                water->tint.c[1] = 0xFF;
                water->tint.c[2] = 0xFF;
                water->tint.c[3] = 0xFF;
            }
            hob_inst_tint_vertex_colors(F5_PTR_GET(water->inst, ModelInst), &water->tint);
            water->ref = 0xFFFF;
            water->radius = F5_PTR_GET(F5_PTR_GET(water->inst, ModelInst)->def, ModelDef)->sphereScale * big;
            if (water->type == 2 || water->type == 3) {
                water->arcHeight = p->extra;
                water->arc = math_scalar_util(water->size.y / water->arcHeight);
                water->arcSpeed = 3.1415927f - water->arc;
                water->flag = 0;
                water->strength = water->size.x + water->growth;
            }
            break;
        }
        actor_list_add(g_ObjListMisc[0], obj);
        return 1;
    }
    case MSG_DESTROY:
        if (water->ref != 0xFFFF) {
            List_Free(water->ref);
        }
        if (F5_PTR_GET(water->inst, ModelInst) != NULL) {
            switch (water->type) {
            case SFX_SPRAY_ATTACHED:
                hob_inst_destroy(F5_PTR_GET(water->inst, ModelInst));
                break;
            case SFX_SPRAY_RING:
            case SFX_SPRAY_SPLASH:
            case SFX_SPRAY_COLUMN:
                hob_inst_destroy(F5_PTR_GET(water->inst, ModelInst));
                break;
            }
        }
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;

        switch (water->type) {
        case SFX_SPRAY_ATTACHED:
            if (Ref_GetId(water->ref) == 0xFFFF) {
                actor_destroy(obj->id);
                return 1;
            }
            water->frame = *Obj_GetFrame(water->objId);
            water->frame.fwd.x = 0.0f;
            water->frame.fwd.y = 0.0f;
            water->frame.fwd.z = 1.0f;
            water->frame.up.x = 0.0f;
            water->frame.up.y = 1.0f;
            water->frame.up.z = 0.0f;
            water->frame.pos.y = World_GetHeight(water->frame.pos.x, water->frame.pos.z, &g_HeightCache, NULL);
            water->flag = World_GetSurfaceType(water->frame.pos.x, water->frame.pos.z, &g_HeightCache) != 0;
            if (!water->flag) {
                water->strength -= 2.0f * dt;
                if (water->strength <= 0.0f) {
                    water->strength = 0.0f;
                }
            } else {
                water->strength += dt;
                if (water->strength > 1.0f) {
                    water->strength = 1.0f;
                }
            }
            water->arc += dt;
            if (water->arc >= 1.0f) {
                water->arc -= 1.0f;
            }
            water->arcHeight += dt * 1.6f;
            if (water->arcHeight >= 1.0f) {
                water->arcHeight -= 1.0f;
            }
            water->size.y = water->arcSpeed + ((__sinf(2.0f * (water->arc * 3.1415927f)) + 1.0f) * 0.5f) * (2.0f * ((__sinf(2.0f * (water->arcHeight * 3.1415927f)) + 1.0f) * 0.5f));
            if (water->size.y <= 0.0f) {
                water->size.y = 0.0001f;
            }
            break;
        case SFX_SPRAY_RING:
        case SFX_SPRAY_SPLASH:
        case SFX_SPRAY_COLUMN:
            water->age += water->rate * dt;
            if (water->age < 1.0f) {
                water->size.x += water->growth * water->rate * dt;
                water->size.z += water->growth * water->rate * dt;
                water->tint.c[3] = (u8)(255.0f - water->age * 255.0f);
                hob_inst_tint_vertex_colors(F5_PTR_GET(water->inst, ModelInst), &water->tint);
                if (water->type == 2 || water->type == 3) {
                    water->arc += water->arcSpeed * water->rate * dt;
                    water->size.y = __sinf(water->arc) * water->arcHeight;
                    if (water->size.y <= 0.0f) {
                        water->size.y = 0.01f;
                    }
                }
                if (water->type == 2) {
                    if (water->flag == 0 && water->age > 0.4f) {
                        Vec3f pos;
                        water->flag = 1;
                        pos.x = water->frame.pos.x;
                        pos.y = water->frame.pos.y - g_WaterAmpY - 0.05f;
                        pos.z = water->frame.pos.z;
                        shockwave_spawn_oriented(&pos, NULL, NULL, 0.01f, water->strength * 0.6f, (1.0f / water->rate) * 2.2f);
                        return 1;
                    }
                }
                break;
            }
            actor_destroy(obj->id);
            return 1;
        }
        return 1;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        switch (water->type) {
        case SFX_SPRAY_ATTACHED: {
            Vec3f v;
            v.x = water->size.x;
            v.y = water->size.y * water->strength;
            v.z = water->size.z;
            if (water->strength > 0.0f) {
                pose_to_mtx34_vec_scale(&F5_PTR_GET(water->inst, ModelInst)->local, &water->frame, &v);
                Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(water->inst, ModelInst), &water->frame, water->radius);
            }
            break;
        }
        case SFX_SPRAY_RING:
        case SFX_SPRAY_SPLASH:
        case SFX_SPRAY_COLUMN:
            pose_to_mtx34_vec_scale(&F5_PTR_GET(water->inst, ModelInst)->local, &water->frame, &water->size);
            Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(water->inst, ModelInst), &water->frame, water->radius);
            break;
        }
        return 1;
    }
    default:
        return 1;
    }
}
