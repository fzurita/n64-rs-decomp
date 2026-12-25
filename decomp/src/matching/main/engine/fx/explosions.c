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
    struct EffectVars *next;
    struct EffectVars *prev;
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
    EffectVars *data;
    u8 pad8[0xE];
    u16 selfId;
} ObjArg;
typedef struct {
    Vec3f *pos;
    s32 colour;
    f32 scale;
} InitParams;
typedef struct {
    u8 pad0[0x20];
    EffectVars *head;
} RenderList;
typedef struct {
    void *cam;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    RenderList *list;
} RenderCtx;
typedef struct {
    Vec3f *pos;
    u8 *color;
    f32 startSize;
    f32 endSize;
    u8 type;
} CreateParams;
typedef struct {
    Vec3f *pos;
    f32 size;
    u8 *rgba;
} SpawnArg;
typedef struct {
    u16 f;
} U16Wrap;
typedef struct { u8 r, g, b, a; } DustRgba;
typedef struct { s32 pos; s32 colour; f32 size; s32 growth; s32 kind; } ExplosionSpawnParams;
typedef struct { s32 pos; s32 colour; f32 size; f32 growth; s32 kind; } IonSparkSpawnParams;
typedef struct {
    void *pos;
    s32 colour;
    f32 startSize;
    f32 endSize;
    u8 type;
} FireballSpawnParams;
typedef struct { s32 pos; s32 colour; s32 startSize; s32 endSize; s8 type; s32 pad; } IonFlashSpawnParams;

extern u16 g_smoke_exp_texmat_id;
extern s32 g_CurrentLevelId;
extern DustRgba g_dust_ramp_secondary[16];
extern DustRgba g_dust_ramp_primary[16];

extern s32 Rand_Next(void);
extern void actor_destroy(u16);
extern f64 fabs(f64);
extern void heap_free(void *);
extern void tex_load_pack(void *, void *, void *, s32, s32);
extern u8 *asset_load_file(void *);
extern s32 level_config_get_flag(s32);

s32 explosion_sprite_actor_handler(ObjArg *arg0, u16 arg1, void *arg2) {
    extern u8 frustum_sphere_test(void *, s32, Vec3f *, f32, s32);
    extern void actor_list_add(u16, ObjArg *);
    extern u8 g_ExpansionPakPresent[1];
    extern u16 g_ObjListMisc[1];
    extern u16 g_explo_texmat_ids[];
    extern u16 g_explo_hi_texmat_ids[];

    EffectVars *p = arg0->data;

    switch (arg1) {
        case MSG_CREATE: {
            InitParams *init = (InitParams *)arg2;
            f32 sc;
            p->flags = 0x100;
            p->flags |= Rand_Next() & 0x1C00;
            sc = (((f32)(Rand_Next() & 0xFF) / 255.0f) + 2.5f) * (init->scale * 0.25f);
            p->scaleY = sc;
            p->scaleX = sc;
            p->pos = *init->pos;
            p->frame = 0.0f;
            actor_list_add(g_ObjListMisc[0], arg0);
            return 1;
        }
        case MSG_DESTROY:
            return 1;
        case MSG_UPDATE:
            p->frame += *(f32 *)arg2 * 20.0f;
            if ((s32)p->frame >= 20) {
                actor_destroy(arg0->selfId);
                return 1;
            }
            return 1;
        case MSG_DRAW: {
            RenderCtx *ctx = (RenderCtx *)arg2;
            if (frustum_sphere_test(ctx->cam, 0, &p->pos, 1.0f, 0)) {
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
                p->next = ctx->list->head;
                if (p->next != NULL) {
                    p->next->prev = p;
                }
                p->prev = NULL;
                ctx->list->head = p;
            }
            return 1;
        }
    }
    return 1;
}

s32 ion_spark_actor_handler(ObjArg *obj, u16 msg, void *data) {
    extern u8 frustum_sphere_test(void *, s32, Vec3f *, f32, s32);
    extern void actor_list_add(u16, ObjArg *);
    extern u16 g_ObjListMisc[];
    extern u16 g_ion_exp_texmat_ids[];
    extern u16 g_ion_exp2_texmat_ids[];

    EffectVars *p = obj->data;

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
        if (cp->color != NULL) {
            p->r = cp->color[0];
            p->g = cp->color[1];
            p->b = cp->color[2];
        }
        p->pos = *cp->pos;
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
        if (frustum_sphere_test(rc->cam, 0, &p->pos, 1.0f, 0)) {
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
            head = rc->list->head;
            p->next = head;
            if (head != NULL) {
                head->prev = p;
            }
            p->prev = NULL;
            rc->list->head = p;
        }
        return 1;
    }
    }
    return 1;
}

s32 smoke_puff_actor_handler(ObjArg *arg0, u16 msg, void *arg2) {
    extern U16Wrap g_ObjListMisc;
    extern void actor_list_add(u16, ObjArg *);
    extern u8 frustum_sphere_test(void *, s32, Vec3f *, f32, s32);

    EffectVars *obj = arg0->data;

    switch (msg) {
        case MSG_CREATE: {
            SpawnArg *sp = (SpawnArg *)arg2;
            f32 s;
            obj->flags = 0x300;
            obj->flags |= Rand_Next() & 0x1C00;
            obj->angle = 0;
            obj->r = sp->rgba[0];
            obj->g = sp->rgba[1];
            obj->b = sp->rgba[2];
            obj->alpha = (f32)sp->rgba[3];
            obj->a = (u8)obj->alpha;
            obj->texId = g_smoke_exp_texmat_id;
            s = ((f32)(Rand_Next() & 0xFF) / 255.0f + 2.5f) * (sp->size * 0.25f);
            obj->scaleX = obj->scaleY = s;
            obj->pos = *sp->pos;
            obj->frame = 0.0f;
            obj->age = 0.0f;
            actor_list_add(g_ObjListMisc.f, arg0);
            return 1;
        }
        case MSG_DESTROY:
            break;
        case MSG_UPDATE: {
            f32 *dt = (f32 *)arg2;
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
            actor_destroy(arg0->selfId);
            return 1;
        }
        case MSG_DRAW: {
            RenderCtx *d = (RenderCtx *)arg2;
            if (!frustum_sphere_test(d->cam, 0, &obj->pos, 1.0f, 0)) {
                return 1;
            }
            obj->sx = (s16)((obj->pos.x - d->camPos.x) * 256.0f);
            obj->sy = (s16)((obj->pos.y - d->camPos.y) * 256.0f);
            obj->sz = (s16)((obj->pos.z - d->camPos.z) * 256.0f);
            obj->next = d->list->head;
            if (obj->next != NULL) {
                obj->next->prev = obj;
            }
            obj->prev = NULL;
            d->list->head = obj;
            break;
        }
    }
    return 1;
}

void explosions_init(void) {
    extern u8 g_ExpansionPakPresent;
    extern s32 g_explo_texmat_ids;
    extern s32 g_explo_hi_texmat_ids;
    extern u16 g_ion_exp_texmat_ids;
    extern u16 g_ion_exp2_texmat_ids;

    u8 *pal;
    s32 i;
    if (g_ExpansionPakPresent == 0) {
        tex_load_pack("explo2_IMGS", "explo_tex", &g_explo_texmat_ids, 0, level_config_get_flag(5) ? 0 : 3);
    } else {
        tex_load_pack("explo2_IMGS", "explo_tex", &g_explo_texmat_ids, 0, 0);
        tex_load_pack("explo2hi_IMGS", "explh_tex", &g_explo_hi_texmat_ids, 0, 0);
    }
    tex_load_pack("ionexp_IMGS", "iexplo_tx", &g_ion_exp_texmat_ids, 0, 0);
    tex_load_pack("ionex2_IMGS", "iexpl2_tx", &g_ion_exp2_texmat_ids, 0, 0);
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

void explosion_spawn(s32 arg0) {
    extern u16 actor_create(void *, void *, s32, s32);

    ExplosionSpawnParams sp10;
    sp10.pos = arg0;
    sp10.size = 1.0f;
    actor_create(&explosion_sprite_actor_handler, &sp10, 1, 0xA);
}

void ion_spark_spawn(s32 arg0, f32 arg1) {
    extern u16 actor_create(void *, void *, s32, s32);

    IonSparkSpawnParams sp10;
    sp10.pos = arg0;
    sp10.size = arg1;
    sp10.growth = arg1;
    actor_create(&explosion_sprite_actor_handler, &sp10, 1, 0xA);
}

void explosion_spawn_tiny(void *arg0, f32 arg1) {
    extern u16 actor_create(void *, void *, s32, s8);

    FireballSpawnParams p;
    p.pos = arg0;
    p.type = 0;
    p.colour = 0;
    p.startSize = arg1 * 0.4f;
    p.endSize = arg1 * 0.85f;
    actor_create(&ion_spark_actor_handler, &p, 1, 10);
}

void ion_flash_spawn(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u16 actor_create(void *, void *, s32, s32);

    IonFlashSpawnParams sp10;
    sp10.pos = arg0;
    sp10.startSize = arg1;
    sp10.endSize = arg2;
    sp10.colour = arg3;
    sp10.type = 1;
    actor_create(&ion_spark_actor_handler, &sp10, 1, 0xA);
}

void smoke_puff_spawn(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_create();

    s32 sp10[3];
    sp10[0] = arg0;
    sp10[1] = arg1;
    sp10[2] = arg2;
    actor_create(&smoke_puff_actor_handler, sp10, 1, 0xA);
}
