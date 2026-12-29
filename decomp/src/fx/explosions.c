/* Merged Pure-C TU: main/engine/fx/explosions (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum IonSparkType {
    ION_SPARK_FIREBALL = 0,
    ION_SPARK_FLASH    = 1
};

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct EffectVars {
    F5_PTR_CELL(struct EffectVars) next;
    F5_PTR_CELL(struct EffectVars) prev;
    s16 sx, sy, sz;
    u16 pad0E;
    u16 flags;
    u16 texId;
    u8 pad14[8];
    u32 angle;
    f32 scaleX;
    f32 scaleY;
    u32 pad28;
    u8 r, g, b, a;
    Vec3f pos;
    f32 frame;
    f32 age;
    f32 alpha;
    f32 size;
    f32 growRate;
    u8 type;
} EffectVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(EffectVars) data;
    u8 pad8[0xE];
    u16 selfId;
} ObjArg;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    s32 colour;
    f32 scale;
} InitParams;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(EffectVars) head;
} RenderList;
typedef struct {
    F5_PTR_CELL(void) cam;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    F5_PTR_CELL(RenderList) list;
} RenderCtx;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(u8) color;
    f32 startSize;
    f32 endSize;
    u8 type;
} CreateParams;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    f32 size;
    F5_PTR_CELL(u8) rgba;
} SpawnArg;
typedef struct { u8 r, g, b, a; } DustRgba;
typedef struct { F5_PTR_CELL(Vec3f) pos; s32 colour; f32 size; s32 growth; s32 kind; } ExplosionSpawnParams;
typedef struct { F5_PTR_CELL(Vec3f) pos; s32 colour; f32 size; f32 growth; s32 kind; } IonSparkSpawnParams;
typedef struct {
    F5_PTR_CELL(void) pos;
    s32 colour;
    f32 startSize;
    f32 endSize;
    u8 type;
} FireballSpawnParams;
typedef struct { F5_PTR_CELL(Vec3f) pos; F5_PTR_CELL(u8) colour; f32 startSize; f32 endSize; s8 type; s32 pad; } IonFlashSpawnParams;

extern u16 g_smoke_exp_texmat_id;
extern s32 g_CurrentLevelId;
extern DustRgba g_dust_ramp_secondary[16];
extern DustRgba g_dust_ramp_primary[16];
extern u8 g_ExpansionPakPresent[1];
extern u16 g_ObjListMisc[];
extern u16 g_explo_texmat_ids[];
extern u16 g_explo_hi_texmat_ids[];
extern u16 g_ion_exp_texmat_ids[];
extern u16 g_ion_exp2_texmat_ids[];

extern s32 Rand_Next(void);
extern void actor_destroy(u16);
extern f64 fabs(f64);
extern void heap_free(void *);
extern void * tex_load_pack(void *, void *, void *, s32, s32);
extern u8 *asset_load_file(void *);
extern s32 level_config_get_flag(s32);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern u16 actor_list_add(u16, ObjArg *);
extern u16 actor_create(void *, void *, s32, s8);

s32 explosion_sprite_actor_handler(ObjArg *obj, u16 msg, void *data) {
    EffectVars *p = F5_PTR_GET(obj->data, EffectVars);

    switch (msg) {
        case MSG_CREATE: {
            InitParams *init = (InitParams *)data;
            f32 sc;
            p->flags = 0x100;
            p->flags |= Rand_Next() & 0x1C00;
            sc = (((f32)(Rand_Next() & 0xFF) / 255.0f) + 2.5f) * (init->scale * 0.25f);
            p->scaleY = sc;
            p->scaleX = sc;
            p->pos = *F5_PTR_GET(init->pos, Vec3f);
            p->frame = 0.0f;
            actor_list_add(g_ObjListMisc[0], obj);
            return 1;
        }
        case MSG_DESTROY:
            return 1;
        case MSG_UPDATE:
            p->frame += *(f32 *)data * 20.0f;
            if ((s32)p->frame >= 20) {
                actor_destroy(obj->selfId);
                return 1;
            }
            return 1;
        case MSG_DRAW: {
            RenderCtx *ctx = (RenderCtx *)data;
            if (frustum_sphere_test(F5_PTR_GET(ctx->cam, void), 0, &p->pos, 1.0f, 0)) {
                p->texId = g_explo_texmat_ids[(s32)p->frame];
                if (g_ExpansionPakPresent[0] != 0) {
                    s32 idx = (s32)p->frame;
                    if (idx < 19 && (p->frame - (f32)idx) > 0.5f) {
                        p->texId = g_explo_hi_texmat_ids[idx];
                    }
                }
                p->sx = (s16)((p->pos.x - ctx->camPos.x) * 256.0f);
                p->sy = (s16)((p->pos.y - ctx->camPos.y) * 256.0f);
                p->sz = (s16)((p->pos.z - ctx->camPos.z) * 256.0f);
                F5_PTR_SET(p->next, EffectVars, F5_PTR_GET(F5_PTR_GET(ctx->list, RenderList)->head, EffectVars));
                if (F5_PTR_GET(p->next, EffectVars) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(p->next, EffectVars)->prev, EffectVars, p);
                }
                F5_PTR_SET(p->prev, EffectVars, NULL);
                F5_PTR_SET(F5_PTR_GET(ctx->list, RenderList)->head, EffectVars, p);
            }
            return 1;
        }
    }
    return 1;
}

s32 ion_spark_actor_handler(ObjArg *obj, u16 msg, void *data) {
    EffectVars *p = F5_PTR_GET(obj->data, EffectVars);

    switch (msg) {
    case MSG_CREATE: {
        CreateParams *cp = (CreateParams *)data;

        p->flags = 0x300;
        p->flags |= Rand_Next() & 0x1C00;
        p->a = p->r = p->g = p->b = 0xFF;
        p->alpha = 255.0f;
        p->type = cp->type;
        switch (p->type) {
        case ION_SPARK_FIREBALL:
        default:
            p->texId = g_ion_exp_texmat_ids[0];
            break;
        case ION_SPARK_FLASH:
            p->texId = g_ion_exp2_texmat_ids[0];
            break;
        }
        p->size = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.00390625f)) + 0.625) * (f64)cp->startSize);
        p->growRate = cp->endSize * 0.875f - p->size;
        p->scaleX = p->scaleY = p->size;
        if (F5_PTR_GET(cp->color, u8) != NULL) {
            p->r = F5_PTR_GET(cp->color, u8)[0];
            p->g = F5_PTR_GET(cp->color, u8)[1];
            p->b = F5_PTR_GET(cp->color, u8)[2];
        }
        p->pos = *F5_PTR_GET(cp->pos, Vec3f);
        p->frame = 0.0f;
        p->age = 0.0f;
        actor_list_add(g_ObjListMisc[0], obj);
        return 1;
    }
    case MSG_DESTROY:
        break;
    case MSG_UPDATE:
        p->age += *(f32 *)data;
        switch (p->type) {
        case ION_SPARK_FIREBALL:
        default:
            p->frame += *(f32 *)data * 20.0f;
            p->size += p->growRate * *(f32 *)data;
            p->scaleX = p->scaleY = p->size;
            if (p->age >= 0.5f) {
                p->alpha -= *(f32 *)data * 512.0f;
                if (p->alpha > 0.0f) {
                    p->a = (u8)p->alpha;
                } else {
                    actor_destroy(obj->selfId);
                    return 1;
                }
            }
            break;
        case ION_SPARK_FLASH:
            p->frame = 2.0f * (p->age * 8.0f);
            p->alpha = 255.0f - 2.0f * (p->age * 255.0f);
            p->size += 2.0f * (p->growRate * *(f32 *)data);
            p->scaleX = p->scaleY = p->size;
            if (p->age <= 0.5f) {
                p->a = (u8)p->alpha;
            } else {
                actor_destroy(obj->selfId);
                return 1;
            }
            break;
        }
        break;
    case MSG_DRAW: {
        RenderCtx *rc = (RenderCtx *)data;
        if (frustum_sphere_test(F5_PTR_GET(rc->cam, void), 0, &p->pos, 1.0f, 0)) {
            EffectVars *head;
            switch (p->type) {
            case ION_SPARK_FIREBALL:
            default:
                p->texId = g_ion_exp_texmat_ids[(s32)p->frame % 6];
                break;
            case ION_SPARK_FLASH:
                p->texId = g_ion_exp2_texmat_ids[(s32)p->frame % 8];
                break;
            }
            p->sx = (s16)(s32)((p->pos.x - rc->camPos.x) * 256.0f);
            p->sy = (s16)(s32)((p->pos.y - rc->camPos.y) * 256.0f);
            p->sz = (s16)(s32)((p->pos.z - rc->camPos.z) * 256.0f);
            head = F5_PTR_GET(F5_PTR_GET(rc->list, RenderList)->head, EffectVars);
            F5_PTR_SET(p->next, EffectVars, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, EffectVars, p);
            }
            F5_PTR_SET(p->prev, EffectVars, NULL);
            F5_PTR_SET(F5_PTR_GET(rc->list, RenderList)->head, EffectVars, p);
        }
        return 1;
    }
    }
    return 1;
}

s32 smoke_puff_actor_handler(ObjArg *actor, u16 msg, void *data) {
    EffectVars *obj = F5_PTR_GET(actor->data, EffectVars);

    switch (msg) {
        case MSG_CREATE: {
            SpawnArg *sp = (SpawnArg *)data;
            f32 s;
            obj->flags = 0x300;
            obj->flags |= Rand_Next() & 0x1C00;
            obj->angle = 0;
            obj->r = F5_PTR_GET(sp->rgba, u8)[0];
            obj->g = F5_PTR_GET(sp->rgba, u8)[1];
            obj->b = F5_PTR_GET(sp->rgba, u8)[2];
            obj->alpha = (f32)F5_PTR_GET(sp->rgba, u8)[3];
            obj->a = (u8)obj->alpha;
            obj->texId = g_smoke_exp_texmat_id;
            s = ((f32)(Rand_Next() & 0xFF) / 255.0f + 2.5f) * (sp->size * 0.25f);
            obj->scaleX = obj->scaleY = s;
            obj->pos = *F5_PTR_GET(sp->pos, Vec3f);
            obj->frame = 0.0f;
            obj->age = 0.0f;
            actor_list_add(g_ObjListMisc[0], actor);
            return 1;
        }
        case MSG_DESTROY:
            break;
        case MSG_UPDATE: {
            f32 *dt = (f32 *)data;
            f32 da;
            obj->age += *dt;
            da = *dt * 512.0f;
            obj->scaleX *= 1.1f;
            obj->scaleY *= 1.1f;
            obj->alpha -= da;
            obj->pos.y -= *dt;
            if (obj->alpha > 0.0f) {
                obj->a = (u8)obj->alpha;
                break;
            }
            actor_destroy(actor->selfId);
            return 1;
        }
        case MSG_DRAW: {
            RenderCtx *d = (RenderCtx *)data;
            if (!frustum_sphere_test(F5_PTR_GET(d->cam, void), 0, &obj->pos, 1.0f, 0)) {
                return 1;
            }
            obj->sx = (s16)((obj->pos.x - d->camPos.x) * 256.0f);
            obj->sy = (s16)((obj->pos.y - d->camPos.y) * 256.0f);
            obj->sz = (s16)((obj->pos.z - d->camPos.z) * 256.0f);
            F5_PTR_SET(obj->next, EffectVars, F5_PTR_GET(F5_PTR_GET(d->list, RenderList)->head, EffectVars));
            if (F5_PTR_GET(obj->next, EffectVars) != NULL) {
                F5_PTR_SET(F5_PTR_GET(obj->next, EffectVars)->prev, EffectVars, obj);
            }
            F5_PTR_SET(obj->prev, EffectVars, NULL);
            F5_PTR_SET(F5_PTR_GET(d->list, RenderList)->head, EffectVars, obj);
            break;
        }
    }
    return 1;
}

void explosions_init(void) {
    u8 *pal;
    s32 i;
    if (g_ExpansionPakPresent[0] == 0) {
        tex_load_pack("explo2_IMGS", "explo_tex", g_explo_texmat_ids, 0, level_config_get_flag(5) ? 0 : 3);
    } else {
        tex_load_pack("explo2_IMGS", "explo_tex", g_explo_texmat_ids, 0, 0);
        tex_load_pack("explo2hi_IMGS", "explh_tex", g_explo_hi_texmat_ids, 0, 0);
    }
    tex_load_pack("ionexp_IMGS", "iexplo_tx", g_ion_exp_texmat_ids, 0, 0);
    tex_load_pack("ionex2_IMGS", "iexpl2_tx", g_ion_exp2_texmat_ids, 0, 0);
    tex_load_pack("smkexp_IMGS", "sexplo_tx", &g_smoke_exp_texmat_id, 0, 0);
    pal = asset_load_file("smkexp_PAL");
    for (i = 0; i < 16; i++) {
        g_dust_ramp_primary[i].r = pal[g_CurrentLevelId * 4 + 0];
        g_dust_ramp_primary[i].g = pal[g_CurrentLevelId * 4 + 1];
        g_dust_ramp_primary[i].b = pal[g_CurrentLevelId * 4 + 2];
        g_dust_ramp_primary[i].a = (u8)(0xFF - (i << 4));
        g_dust_ramp_secondary[i].r = pal[g_CurrentLevelId * 4 + 0x80];
        g_dust_ramp_secondary[i].g = pal[g_CurrentLevelId * 4 + 0x81];
        g_dust_ramp_secondary[i].b = pal[g_CurrentLevelId * 4 + 0x82];
        g_dust_ramp_secondary[i].a = (u8)(0xFF - (i << 4));
    }
    heap_free(pal);
}

void explosion_spawn(Vec3f *pos) {
    ExplosionSpawnParams params;
    F5_PTR_SET(params.pos, Vec3f, pos);
    params.size = 1.0f;
    actor_create(&explosion_sprite_actor_handler, &params, 1, 0xA);
}

void ion_spark_spawn(Vec3f *pos, f32 size) {
    IonSparkSpawnParams params;
    F5_PTR_SET(params.pos, Vec3f, pos);
    params.size = size;
    params.growth = size;
    actor_create(&explosion_sprite_actor_handler, &params, 1, 0xA);
}

void explosion_spawn_tiny(void *pos, f32 size) {
    FireballSpawnParams p;
    F5_PTR_SET(p.pos, void, pos);
    p.type = 0;
    p.colour = 0;
    p.startSize = size * 0.4f;
    p.endSize = size * 0.85f;
    actor_create(&ion_spark_actor_handler, &p, 1, 10);
}

void ion_flash_spawn(Vec3f *pos, f32 startSize, f32 endSize, u8 *colour) {
    IonFlashSpawnParams params;
    F5_PTR_SET(params.pos, Vec3f, pos);
    params.startSize = startSize;
    params.endSize = endSize;
    F5_PTR_SET(params.colour, u8, colour);
    params.type = 1;
    actor_create(&ion_spark_actor_handler, &params, 1, 0xA);
}

void smoke_puff_spawn(Vec3f *pos, f32 size, u8 *rgba) {
    SpawnArg params;
    F5_PTR_SET(params.pos, Vec3f, pos);
    params.size = size;
    F5_PTR_SET(params.rgba, u8, rgba);
    actor_create(&smoke_puff_actor_handler, &params, 1, 0xA);
}
