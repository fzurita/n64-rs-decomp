/* Merged Pure-C TU: main/engine/fx/explosions (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct Particle {
    struct Particle *next;
    struct Particle *prev;
    s16 sx, sy, sz;
    s16 padE;
    u16 flags;
    u16 texId;
    u8 pad14[0xC];
    f32 scaleX;
    f32 scaleY;
    u8 pad28[8];
    Vec3f pos;
    f32 frame;
} Particle;
typedef struct {
    u8 pad0[4];
    Particle *data;
    u8 pad8[0xE];
    u16 selfId;
} ObjArg;
typedef struct {
    Vec3f *pos;
    s32 unk4;
    f32 scale;
} InitParams;
typedef struct {
    u8 pad0[0x20];
    Particle *head;
} RenderList;
typedef struct {
    void *cam;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    RenderList *list;
} RenderCtx;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct Particle_u1 {
    struct Particle_u1 *next;
    struct Particle_u1 *prev;
    s16 sx, sy, sz;
    u16 pad0E;
    u16 flags;
    u16 mat;
    u32 pad14[3];
    f32 scaleX;
    f32 scaleY;
    u32 pad28;
    u8 r, g, b, a;
    Vec3 pos;
    f32 frame;
    f32 age;
    f32 alpha;
    f32 size;
    f32 growRate;
    u8 type;
} Particle_u1;
typedef struct {
    u32 pad00;
    Particle_u1 *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;
typedef struct {
    Vec3 *pos;
    u8 *color;
    f32 startSize;
    f32 endSize;
    u8 type;
} CreateParams;
typedef struct {
    void *cam;
    u8 pad04[0x14];
    Vec3 camPos;
    u8 pad24[0x24];
    struct {
        u8 pad00[0x20];
        Particle_u1 *head;
    } *list;
} RenderCtx_u1;
typedef struct SpriteNode {
    struct SpriteNode *next;
    struct SpriteNode *prev;
    s16 sx;
    s16 sy;
    s16 sz;
    u16 pad_0x0e;
    u16 flags;
    u16 mat;
    u8 pad_0x14[8];
    u32 f_0x1c;
    f32 scaleX;
    f32 scaleY;
    u8 pad_0x28[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Vec3 pos;
    f32 f_0x3c;
    f32 f_0x40;
    f32 alpha;
} SpriteNode;
typedef struct {
    u32 f_0x00;
    SpriteNode *obj;
    u8 pad_0x08[0x0e];
    u16 id;
} ActorArg;
typedef struct {
    Vec3 *pos;
    f32 size;
    u8 *rgba;
} SpawnArg;
typedef struct {
    u8 pad_0x00[0x20];
    SpriteNode *head;
} RenderList_u2;
typedef struct {
    void *cam;
    u8 pad_0x04[0x14];
    Vec3 camPos;
    u8 pad_0x24[0x24];
    RenderList_u2 *list;
} DrawArg;
typedef struct {
    u16 f;
} U16Wrap;
typedef struct { u8 r, g, b, a; } Rgba_80058988;
typedef struct { s32 a; s32 b; f32 c; s32 d; s32 e; } Msg_80058b64;
typedef struct { s32 a; s32 b; f32 c; f32 d; s32 e; } Msg_80058ba0;
typedef struct {
    void *f0;
    s32 f4;
    f32 f8;
    f32 fC;
    u8 f10;
} Param_80058bdc;
typedef struct { s32 a; s32 b; s32 c; s32 d; s8 e; s32 pad; } Msg_80058c38;

extern u16 g_smoke_exp_texmat_id;
extern s32 g_CurrentLevelId;
extern Rgba_80058988 g_dust_ramp_secondary[16];
extern Rgba_80058988 g_dust_ramp_primary[16];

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

    Particle *p = arg0->data;

    switch (arg1) {
        case 1: {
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
        case 2:
            return 1;
        case 3:
            p->frame += *(f32 *)arg2 * 20.0f;
            if ((s32)p->frame >= 20) {
                actor_destroy(arg0->selfId);
                return 1;
            }
            return 1;
        case 4: {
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

s32 ion_spark_actor_handler(GameObj *obj, u16 msg, void *data) {
    extern u8 frustum_sphere_test(void *, s32, Vec3 *, f32, s32);
    extern void actor_list_add(u16, GameObj *);
    extern u16 g_ObjListMisc[];
    extern u16 g_ion_exp_texmat_ids[];
    extern u16 g_ion_exp2_texmat_ids[];

    Particle_u1 *p = obj->data;

    switch (msg) {
    case 1: {
        CreateParams *cp = (CreateParams *)data;

        p->flags = 0x300;
        p->flags |= Rand_Next() & 0x1C00;
        p->a = p->r = p->g = p->b = 0xFF;
        p->alpha = 255.0f;
        p->type = cp->type;
        switch (p->type) {
        case 0:
        default:
            p->mat = g_ion_exp_texmat_ids[0];
            break;
        case 1:
            p->mat = g_ion_exp2_texmat_ids[0];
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
    case 2:
        break;
    case 3:
        p->age += *(f32 *)data;
        switch (p->type) {
        case 0:
        default:
            p->frame += *(f32 *)data * 20.0f;
            p->size += p->growRate * *(f32 *)data;
            p->scaleX = p->scaleY = p->size;
            if (p->age >= 0.5f) {
                p->alpha -= *(f32 *)data * 512.0f;
                if (p->alpha > 0.0f) {
                    p->a = (u8)p->alpha;
                } else {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            break;
        case 1:
            p->frame = 2.0f * (p->age * 8.0f);
            p->alpha = 255.0f - 2.0f * (p->age * 255.0f);
            p->size += 2.0f * (p->growRate * *(f32 *)data);
            p->scaleX = p->scaleY = p->size;
            if (p->age <= 0.5f) {
                p->a = (u8)p->alpha;
            } else {
                actor_destroy(obj->id);
                return 1;
            }
            break;
        }
        break;
    case 4: {
        RenderCtx_u1 *rc = (RenderCtx_u1 *)data;
        if (frustum_sphere_test(rc->cam, 0, &p->pos, 1.0f, 0)) {
            Particle_u1 *head;
            switch (p->type) {
            case 0:
            default:
                p->mat = g_ion_exp_texmat_ids[(s32)p->frame % 6];
                break;
            case 1:
                p->mat = g_ion_exp2_texmat_ids[(s32)p->frame % 8];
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

s32 smoke_puff_actor_handler(ActorArg *arg0, u16 msg, void *arg2) {
    extern U16Wrap g_ObjListMisc;
    extern void actor_list_add(u16, ActorArg *);
    extern u8 frustum_sphere_test(void *, s32, Vec3 *, f32, s32);

    SpriteNode *obj = arg0->obj;

    switch (msg) {
        case 1: {
            SpawnArg *sp = (SpawnArg *)arg2;
            f32 s;
            obj->flags = 0x300;
            obj->flags |= Rand_Next() & 0x1C00;
            obj->f_0x1c = 0;
            obj->r = sp->rgba[0];
            obj->g = sp->rgba[1];
            obj->b = sp->rgba[2];
            obj->alpha = (f32)sp->rgba[3];
            obj->a = (u8)obj->alpha;
            obj->mat = g_smoke_exp_texmat_id;
            s = ((f32)(Rand_Next() & 0xFF) / 255.0f + 2.5f) * (sp->size * 0.25f);
            obj->scaleX = obj->scaleY = s;
            obj->pos = *sp->pos;
            obj->f_0x3c = 0.0f;
            obj->f_0x40 = 0.0f;
            actor_list_add(g_ObjListMisc.f, arg0);
            return 1;
        }
        case 2:
            break;
        case 3: {
            f32 *dt = (f32 *)arg2;
            f32 da;
            obj->f_0x40 += *dt;
            da = *dt * 512.0f;
            obj->scaleX *= 1.1f;
            obj->scaleY *= 1.1f;
            obj->alpha -= da;
            obj->pos.y -= *dt;
            if (obj->alpha > 0.0f) {
                obj->a = (u8)obj->alpha;
                break;
            }
            actor_destroy(arg0->id);
            return 1;
        }
        case 4: {
            DrawArg *d = (DrawArg *)arg2;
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

    Msg_80058b64 sp10;
    sp10.a = arg0;
    sp10.c = 1.0f;
    actor_create(&explosion_sprite_actor_handler, &sp10, 1, 0xA);
}

void ion_spark_spawn(s32 arg0, f32 arg1) {
    extern u16 actor_create(void *, void *, s32, s32);

    Msg_80058ba0 sp10;
    sp10.a = arg0;
    sp10.c = arg1;
    sp10.d = arg1;
    actor_create(&explosion_sprite_actor_handler, &sp10, 1, 0xA);
}

void explosion_spawn_tiny(void *arg0, f32 arg1) {
    extern u16 actor_create(void *, void *, s32, s8);

    Param_80058bdc p;
    p.f0 = arg0;
    p.f10 = 0;
    p.f4 = 0;
    p.f8 = arg1 * 0.4f;
    p.fC = arg1 * 0.85f;
    actor_create(&ion_spark_actor_handler, &p, 1, 10);
}

void ion_flash_spawn(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u16 actor_create(void *, void *, s32, s32);

    Msg_80058c38 sp10;
    sp10.a = arg0;
    sp10.c = arg1;
    sp10.d = arg2;
    sp10.b = arg3;
    sp10.e = 1;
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
