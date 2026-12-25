/* Merged Pure-C TU: main/text2/objects/shield (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

typedef struct {
    s16 x, y, z, pad;
} Vec3s;
typedef struct {
    u8 r, g, b, a;
    f32 dr, dg, db, da;
    f32 threshold;
    s16 nx, ny, nz;
    u16 pad_0x1e;
    u16 flags;
    u8 pad_0x22[0x1a];
} LightInfo;
typedef struct {
    u8 pad_0x00[0x0c];
    u32 flags;
    u8 pad_0x10[4];
    s32 numVerts;
    u8 pad_0x18[0x0c];
    Vec3s *normals;
} MeshObj;
typedef struct {
    u32 **colorLists;
    MeshObj *mesh;
    LightInfo lights[4];
} LightCtx;
typedef struct { f32 m[4][3]; } Mat43;
typedef struct { f32 x, y, z, pad; } Vec4;
typedef struct {
    u8 pad_0[16];
    f32 deltaA;
    u8 pad_14[4];
    s16 dir[3];
    u8 pad_1e[2];
    u16 active;
    u8 pad_22[2];
    f32 rx;
    f32 ry;
    f32 rz;
    f32 t;
    f32 dt;
    f32 amp;
} Light;
typedef struct {
    u8 pad_0[8];
    Light lights[4];
} LightSet;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 color[4];
    f32 delta[4];
    f32 threshold;
    s16 dir[3];
    u16 pad_1E;
    u16 flags;
    u16 pad_22;
    Vec3 spin;
    f32 age;
    f32 rate;
    f32 fade;
} ShieldRipple;
typedef struct {
    void *colors;
    void *mesh;
    ShieldRipple ripples[4];
} ShieldFx;
typedef struct {
    u8 pad_0[0x34];
    f32 radius;
    u8 pad_38[0xC];
    f32 sphereScale;
    f32 radiusSq;
    Vec3 center;
    void *shapes;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad_4[0x8];
    void *drawNext;
    void *drawPrev;
    u8 pad_14[0x14];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad_0[0x6];
    u16 objId;
    u8 pad_8[0x8];
    Vec3 pos;
    u8 pad_1C[0xC];
    Vec3 scale;
    u8 pad_34[0x38];
    s32 removeWhenFar;
    u8 pad_70[0x4];
    s32 counter;
    s32 counterValue;
    s32 flag;
    s32 flagValue;
} ShieldActor;
typedef struct {
    ModelInst *inst;
    ShieldActor *actor;
    ObjBody body;
    ShieldFx fx;
    f32 timer;
    u8 pad_134[0x4];
    f32 radius;
    Vec3 scale;
    u8 pad_148[0x32];
    u16 farTicks;
    u8 state;
    u8 pad_17D[3];
} ShieldVars;
typedef struct {
    u8 pad_0[0x4];
    void *data;
    ObjFrame *frame;
    ModelInst *inst;
    u8 pad_10[0x6];
    u16 id;
} GameObj;
typedef struct {
    u16 sourceId;
    u16 pad_2;
    u16 type;
    u16 pad_6;
    void *pos;
} HitMsg;
typedef struct {
    void **view;
} DrawMsg;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    f32 m[3][3];
    Vec3f t;
} Mtx;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Frame;
typedef struct {
    Frame frame;
    Vec3f vel;
} ShieldFxBody;
typedef struct {
    u8 pad00[0x34];
    f32 radius;
    u8 pad38[0x0C];
    f32 sphereScale;
    u8 pad48[0x10];
    void *shapes;
} ShieldModelDef;
typedef struct ModelNode ModelNode;
struct ModelNode {
    ModelNode *drawNext;
    ModelNode *drawPrev;
};
typedef struct {
    ShieldModelDef *def;
    u8 pad04[0x08];
    ModelNode node;
    u8 pad14[0x14];
    Mtx local;
} ShieldModelInst;
typedef struct {
    u8 color[4];
    f32 delta[4];
    f32 threshold;
    s16 dir[3];
    u16 pad1E;
    u16 flags;
    u16 pad22;
    Vec3f spin;
    f32 age;
    f32 rate;
    f32 fade;
} ShieldFxRipple;
typedef struct {
    void *fxData;
    u32 pad04;
    ShieldFxRipple ripples[4];
    u32 padF8[2];
} ShieldFxState;
typedef struct {
    ShieldModelInst *inst;
    u32 pad04;
    ShieldFxBody body;
    ShieldFxState fx;
    f32 radius;
    Vec3f scale;
    Mtx attach;
    u16 parent;
    u16 pad17A;
    s8 state;
} ShieldFxVars;
typedef struct {
    ShieldFxBody body;
    Vec3f scale;
    u16 parent;
    u16 pad3E;
    char *model;
} ShieldFxParams;
typedef struct {
    u32 f00;
    ShieldFxVars *data;
    Frame *frame;
    ShieldModelInst *inst;
} ShieldFxObj;
typedef struct {
    ModelNode *root;
} HalView;
typedef struct {
    HalView *view;
} DrawMsgArgs;
typedef struct {
    Vec3f pos;
    Vec3f normal;
} WorldHit;
typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 pad06;
    WorldHit *hit;
} ObjHitMsg;

extern f32 k_shield_ripple_threshold;
extern s32 k_shield_hit_color_red;
extern s32 k_shield_hit_color_green;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];

extern void sincos_rotate_buffer_apply(Mat43 *, f32);
extern void rot_matrix_angle_neg_call(Mat43 *, f32);
extern void rot_matrix_angle_fill(Mat43 *, f32);
extern f32 __sinf(f32);
extern void heap_free(void *);
extern s16 Rand_Next(void);
extern void actor_destroy(u16);
extern void Map_AllocNode(void *, Vec3 *);
extern s32 level_obj_in_despawn_range(Vec3 *);
extern f64 fabs(f64);
extern void hal_MtxMul(Mtx *, Mtx *, Mtx *);
extern void hal_MtxTransformPoint(Mtx *, Vec3f *, Vec3f *);
extern ShieldFxBody *Obj_GetFrame(u16);
extern void pose_to_mtx34_vec_scale(Mtx *, Frame *, Vec3f *);
extern void matrix_scatter_copy_orthonormalize(Frame *, Mtx *);
extern void * asset_load_file();

void Shield_FxInit(void *arg0, void *arg1) {
    extern void * heap_alloc();

    void **var_t0;
    u32 var_t1;
    s32 var_a3;
    s32 var_a0;
    u16 *var_a2;
    void *temp_s0;
    void *temp_s1;
    void *var_a0_2;
    void *var_a1;

    temp_s0 = (*(s32 **)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x1C)))) + (8)));
    (*(s32 **)((s8 *)(arg0) + (4))) = temp_s0;
    temp_s1 = (*(s32 **)((s8 *)((*(s32 **)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x1C)))) + (8)))) + (0x20)));
    var_t0 = heap_alloc(((*(u32 *)((s8 *)(temp_s0) + (0x14))) + ((*(s32 *)((s8 *)(temp_s1) + (0xC))) * 4)) * 4, 0);
    (*(s32 ***)(arg0)) = var_t0;
    var_t1 = 0;
    if ((*(u32 *)((s8 *)(temp_s0) + (0x14))) != 0) {
        do {
            var_a3 = (*(s32 *)((s8 *)(temp_s1) + (0xC)));
            var_a1 = (*(s32 **)((s8 *)(temp_s1) + (8)));
            if (var_a3 > 0) {
                do {
                    if (((*(s32 *)(var_a1)) & 0x18) == 0x18) {
                        var_a0 = 0;
                        var_a2 = (unsigned char *)(var_a1) + ((u32) ((*(s32 *)((s8 *)(var_a1) + (4))) & 0xFC0000) >> 0x10);
                        do {
                            if (*var_a2 == var_t1) {
                                *var_t0 = (unsigned char *)(((unsigned char *)(var_a1) + ((u32) ((*(s32 *)((s8 *)(var_a1) + (4))) & 0x3F000) >> 0xA))) + (var_a0 * 4);
                                var_t0 += 1;
                            }
                            var_a0 += 1;
                            var_a2 += 1;
                        } while (var_a0 < 4);
                    }
                    var_a3 -= 1;
                    var_a1 += (u32) ((*(s32 *)((s8 *)(var_a1) + (4))) & 0x3F000000) >> 0x16;
                } while (var_a3 > 0);
            }
            *var_t0++ = NULL;
            var_t1 += 1;
        } while (var_t1 < (u32) (*(u32 *)((s8 *)(temp_s0) + (0x14))));
    }
    var_a3 = 3;
    var_a0_2 = (unsigned char *)(arg0) + 0xB4;
    do {
        (*(s16 *)((s8 *)(var_a0_2) + (0x28))) = 0;
        var_a3 -= 1;
        var_a0_2 -= 0x3C;
    } while (var_a3 >= 0);
    (*(s32 *)((s8 *)(temp_s0) + (0xC))) = (s32) ((*(s32 *)((s8 *)(temp_s0) + (0xC))) | 0x09010008);
}

void Shield_FxDraw(LightCtx *ctx) {
    MeshObj *mesh = ctx->mesh;
    u32 **lists = ctx->colorLists;
    s32 count = mesh->numVerts;
    Vec3s *norm = mesh->normals;

    while (count > 0) {
        f32 r, g, b, a;
        s32 i;
        u32 rgba;

        r = g = b = a = 0.0f;

        {
            LightInfo *l;
            for (i = 0, l = ctx->lights; i < 4; l++, i++) {
            f32 dot;

            if (l->flags == 0) {
                continue;
            }
            if (l->flags & 2) {
                s32 nx = norm->x;
                s32 nz = norm->z;
                dot = sqrtf((f32)(nx * nx + nz * nz));
                if (dot > 0.0f) {
                    dot = (f32)(l->nx * nx + l->nz * nz) * 256.0f / dot;
                }
            } else if (l->flags & 4) {
                s32 dy = (norm->y < l->ny) ? (l->ny - norm->y) : (norm->y - l->ny);
                dot = (256.0f - (f32)dy) * 256.0f;
            } else {
                dot = (f32)(l->nx * norm->x + l->ny * norm->y + l->nz * norm->z);
            }

            dot -= l->threshold;
            if (dot <= 0.0f) {
                continue;
            }
            {
                dot /= (65536.0f - l->threshold);
                { s32 da = (s32)l ^ 1; s32 db = (s32)ctx ^ 2; da ^= db; db ^= da; }
                r += (f32)l->r + l->dr * dot;
                g += (f32)l->g + l->dg * dot;
                b += (f32)l->b + l->db * dot;
                a += (f32)l->a + l->da * dot;
            }
            }
        }

        r = (r < 0.0f) ? 0.0f : ((r > 255.0f) ? 255.0f : r);
        g = (g < 0.0f) ? 0.0f : ((g > 255.0f) ? 255.0f : g);
        b = (b < 0.0f) ? 0.0f : ((b > 255.0f) ? 255.0f : b);
        a = (a < 0.0f) ? 0.0f : ((a > 255.0f) ? 255.0f : a);

        rgba = ((s32)r << 24) | ((s32)g << 16) | ((s32)b << 8) | (s32)a;
        while (*lists != NULL) {
            **lists = rgba;
            lists++;
        }
        count--;
        norm++;
        lists++;
    }

    ctx->mesh->flags |= 0x20;
    ctx->mesh->flags &= ~0x180;
}

void Shield_FxUpdate(LightSet *arg0, f32 arg1) {
    extern void hal_MtxRotateVector(Mat43 *, Vec4 *, Vec4 *);

    Mat43 m;
    Vec4 in_v;
    Vec4 out_v;
    s32 i;
    Light *l = arg0->lights;

    for (i = 0; i < 4; l++, i++) {
        if (l->active != 0) {
            l->t += l->dt * arg1;
            if (l->t < 1.0f) {
                f32 norm;

                sincos_rotate_buffer_apply(&m, l->rx * arg1);
                if (l->ry != 0.0f) {
                    rot_matrix_angle_neg_call(&m, l->ry * arg1);
                }
                if (l->rz != 0.0f) {
                    rot_matrix_angle_fill(&m, l->rz * arg1);
                }
                in_v.x = (f32)l->dir[0];
                in_v.y = (f32)l->dir[1];
                in_v.z = (f32)l->dir[2];
                hal_MtxRotateVector(&m, &in_v, &out_v);
                norm = sqrtf(out_v.x * out_v.x + out_v.y * out_v.y + out_v.z * out_v.z) * (1.0f / 256.0f);
                if (norm > 0.0f) {
                    l->dir[0] = (s16)(out_v.x / norm);
                    l->dir[1] = (s16)(out_v.y / norm);
                    l->dir[2] = (s16)(out_v.z / norm);
                }
                l->deltaA = l->amp * __sinf(l->t * 3.1415927f);
            } else {
                l->active = 0;
            }
        }
    }
}

static __inline__ ShieldRipple *Shield_FxFindFree(ShieldFx *fx) {
    s32 k;
    for (k = 0; k < 4; k++) {
        if (fx->ripples[k].flags == 0) {
            return &fx->ripples[k];
        }
    }
    return NULL;
}

static __inline__ void Shield_FxStartRipple(ShieldRipple *rip, u8 *colors, s32 count) {
    extern void rot_matrix_angle_fill_b(Mat34 *, f32);

    Mat34 m;
    rot_matrix_angle_fill_b(&m, (f32)Rand_Next());
    colors += (Rand_Next() % count) * 8;
    rip->dir[0] = (s16)(s32)(m.m[0] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[3] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[6] * 256.0f);
    rip->color[0] = colors[0];
    rip->color[1] = colors[1];
    rip->color[2] = colors[2];
    rip->color[3] = 0;
    rip->delta[0] = (f32)(colors[4] - colors[0]);
    rip->delta[1] = (f32)(colors[5] - colors[1]);
    rip->delta[2] = (f32)(colors[6] - colors[2]);
    rip->delta[3] = 255.0f;
    rip->threshold = 0.0f;
    rip->flags = 1;
    rip->spin.x = 0.0f;
    rip->spin.y = 0.0f;
    rip->spin.z = 0.0f;
    rip->age = 0.0f;
    rip->rate = 1.0f;
    rip->fade = 128.0f;
}

s32 Shield_Handler(GameObj *obj, u16 msg, void *data) {
    extern void *heap_alloc(s32, s32);
    extern void hal_MtxRotateVector(Mat34 *, void *, Vec3 *);
    extern void hal_MtxInverse(Mat34 *, Mat34 *);
    extern f32 hal_VecNormalize(Vec3 *);
    extern void actor_list_add(u16, GameObj *);
    extern ModelInst *hob_inst_create(char *);
    extern void hob_inst_destroy(ModelInst *);
    extern s32 Model_IsVisible(void *, ModelInst *, ObjFrame *, f32);
    extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);
    extern void ion_flash_spawn(void *, f32, f32, void *);
    extern void sndAddEmitter(s32, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern u8 *shield_col;

    ShieldVars *shield = (ShieldVars *)obj->data;
    ShieldActor *a;
    ShieldRipple *rip;
    s32 i;

    switch (msg) {
    case MSG_CREATE: {
        a = (ShieldActor *)data;
        shield = (ShieldVars *)heap_alloc(sizeof(ShieldVars), 0);
        obj->data = shield;
        obj->frame = &shield->body.frame;
        shield->actor = a;
        shield->body.frame.pos.x = a->pos.x;
        shield->body.frame.pos.y = a->pos.y;
        shield->body.frame.pos.z = a->pos.z;
        shield->body.frame.up.x = 0.0f;
        shield->body.frame.up.y = 1.0f;
        shield->body.frame.up.z = 0.0f;
        shield->body.frame.fwd.x = 0.0f;
        shield->body.frame.fwd.y = 0.0f;
        shield->body.frame.fwd.z = 1.0f;
        shield->body.vel.x = shield->body.vel.y = shield->body.vel.z = 0.0f;
        shield->farTicks = 0;
        shield->state = 0;
        shield->inst = hob_inst_create("shield");
        obj->inst = shield->inst;
        Shield_FxInit(&shield->fx, shield->inst);
        shield->inst->def->shapes = NULL;
        shield->inst->def->radiusSq = 1.0f;
        shield->inst->def->center.x = shield->inst->def->center.y = shield->inst->def->center.z = 0.0f;
        rip = Shield_FxFindFree(&shield->fx);
        Shield_FxStartRipple(rip, shield_col + 0x18, 1);
        rip->threshold = 40000.0f;
        rip->dir[0] = 0x100;
        rip->dir[2] = 0;
        rip->dir[1] = 0;
        rip->spin.z = 180.0f;
        rip->spin.x = rip->spin.y = 0.0f;
        rip->flags |= 4;
        rip->rate = 0.0f;
        rip->age = 0.5f;
        shield->timer = 0.0f;
        shield->scale.x = (1.0f / shield->inst->def->radius) * a->scale.x;
        shield->radius = shield->inst->def->sphereScale * shield->actor->scale.x;
        pose_to_mtx34_scaled(&shield->inst->local, &shield->body.frame, shield->scale.x);
        actor_list_add(g_ObjListIds[6], obj);
        actor_list_add(g_ObjListIds[14], obj);
        break;
    }
    case MSG_DESTROY:
        heap_free(shield->fx.colors);
        shield->actor->objId = 0xFFFF;
        if (shield->state == 0) {
            Map_AllocNode(shield->actor, &shield->actor->pos);
        }
        hob_inst_destroy(shield->inst);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        u8 state = shield->state;
        if (state == 0) {
            if (shield->actor->removeWhenFar != 0) {
                if (level_obj_in_despawn_range(&shield->body.frame.pos) != 0) {
                    shield->farTicks = 0;
                } else {
                    shield->farTicks++;
                    if ((s16)shield->farTicks > 0x14) {
                        actor_destroy(obj->id);
                        return 1;
                    }
                }
            }
            a = shield->actor;
            if (a->flag != 0 && g_ScriptFlags[a->flag - 1] == a->flagValue) {
                shield->state = 1;
            }
            if (a->counter != 0 && g_GameCounters[a->counter - 1] >= a->counterValue) {
                shield->state = 1;
            }
            shield->timer -= dt;
            if (shield->timer < 0.0f) {
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Shield_FxStartRipple(rip, shield_col, 3);
                    rip->threshold = 40000.0f;
                    rip->spin.y = (f32)(0xB4 - (Rand_Next() % 0x168));
                    if (fabs((f64)rip->spin.y) < 90.0) {
                        rip->spin.y += (rip->spin.y < 0.0f) ? -90.0f : 90.0f;
                    }
                    rip->flags |= 2;
                    shield->timer = (f32)(Rand_Next() & 0xFF) / 255.0f + 1.0f;
                }
            }
        } else if (state == 1) {
            for (i = 0; i < 4; i++) {
                if (shield->fx.ripples[i].flags != 0 && shield->fx.ripples[i].rate == 0.0f) {
                    shield->fx.ripples[i].rate = 1.0f;
                }
            }
            rip = Shield_FxFindFree(&shield->fx);
            if (rip != NULL) {
                Shield_FxStartRipple(rip, shield_col + 0x18, 1);
                rip->dir[2] = 0;
                rip->dir[0] = 0;
                rip->dir[1] = -256;
                rip->fade = 255.0f;
                rip->flags |= 4;
                rip->threshold = 50000.0f;
                rip->age = 0.5f;
                rip->rate = 0.0f;
                shield->timer = 1.0f;
                shield->state = 2;
            }
        } else if (state == 2) {
            for (i = 0; i < 4; i++) {
                if (shield->fx.ripples[i].flags != 0 && shield->fx.ripples[i].dir[1] == -256) {
                    shield->fx.ripples[i].threshold = shield->timer * 50000.0f;
                    break;
                }
            }
            shield->timer -= dt;
            if (shield->timer < -1.0f) {
                shield->fx.ripples[i].rate = 0.5f;
                shield->state = 3;
            }
        } else {
            for (i = 0; i < 4 && shield->fx.ripples[i].flags == 0; i++) {
            }
            if (i >= 4) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        Shield_FxUpdate(&shield->fx, dt);
        break;
    }
    case MSG_DRAW: {
        DrawMsg *draw = (DrawMsg *)data;
        if (Model_IsVisible(draw->view, shield->inst, &shield->body.frame, shield->radius) != 0) {
            void *root;
            Shield_FxDraw(&shield->fx);
            do {
                shield->inst->drawNext = (root = *draw->view);
            } while (0);
            if (root != NULL) {
                *(void **)((u8 *)shield->inst->drawNext + 4) = &shield->inst->drawNext;
            }
            shield->inst->drawPrev = NULL;
            *draw->view = &shield->inst->drawNext;
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->type != 7 && hit->pos != NULL) {
            void *color;
            i = 0xC;
            switch (hit->type) {
            case SHOT_LASER:
            case SHOT_LASER_HOMING:
            case SHOT_LASER_ATST:
            case SHOT_LASER_ATAT:
            case SHOT_LASER_TROOPER:
                color = &k_shield_hit_color_red;
                break;
            case SHOT_LASER_GREEN:
            case SHOT_LASER_TIE:
                color = &k_shield_hit_color_green;
                i = 0xE;
                break;
            default:
                color = NULL;
                break;
            }
            ion_flash_spawn(hit->pos, 0.2f, 1.4f, color);
            sndAddEmitter(0, &shield->body.frame.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
            if (shield->state == 0) {
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Mat34 inv;
                    Vec3 dir;
                    hal_MtxInverse(&inv, &shield->inst->local);
                    hal_MtxRotateVector(&inv, (u8 *)hit->pos + 0xC, &dir);
                    hal_VecNormalize(&dir);
                    Shield_FxStartRipple(rip, shield_col + i * 4, 1);
                    rip->threshold = k_shield_ripple_threshold;
                    rip->dir[0] = (s16)(s32)(dir.x * -256.0f);
                    rip->dir[1] = (s16)(s32)(dir.y * -256.0f);
                    rip->dir[2] = (s16)(s32)(dir.z * -256.0f);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    }
    return 1;
}

static inline ShieldFxRipple *find_free_ripple(ShieldFxState *fx) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (fx->ripples[i].flags == 0) {
            return &fx->ripples[i];
        }
    }
    return NULL;
}

static inline void start_ripple(ShieldFxRipple *rip, u8 *colors, s32 count) {
    extern void rot_matrix_angle_fill_b(Mtx *, f32);

    Mtx m;
    rot_matrix_angle_fill_b(&m, (f32)Rand_Next());
    colors += (Rand_Next() % count) * 8;
    rip->dir[0] = (s16)(s32)(m.m[0][0] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[1][0] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[2][0] * 256.0f);
    rip->color[0] = colors[0];
    rip->color[1] = colors[1];
    rip->color[2] = colors[2];
    rip->color[3] = 0;
    rip->delta[0] = (f32)(colors[4] - colors[0]);
    rip->delta[1] = (f32)(colors[5] - colors[1]);
    rip->delta[2] = (f32)(colors[6] - colors[2]);
    rip->delta[3] = 255.0f;
    rip->threshold = 0.0f;
    rip->flags = 1;
    rip->spin.x = 0.0f;
    rip->spin.y = 0.0f;
    rip->spin.z = 0.0f;
    rip->age = 0.0f;
    rip->rate = 1.0f;
    rip->fade = 128.0f;
}

s32 Shield_FxHandler(ShieldFxObj *obj, u16 msg, void *data) {
    extern void *heap_alloc(s32, s32);
    extern void hal_MtxRotateVector(Mtx *, Vec3f *, Vec3f *);
    extern void hal_MtxInverse(Mtx *, Mtx *);
    extern f32 hal_VecNormalize(Vec3f *);
    extern void actor_list_add(u16, ShieldFxObj *);
    extern ShieldModelInst *hob_inst_create(char *);
    extern void hob_inst_destroy(ShieldModelInst *);
    extern s32 Model_IsVisible(HalView *, ShieldModelInst *, Frame *, f32);
    extern void pose_to_mtx34_scaled(Mtx *, Frame *, f32);
    extern void ion_flash_spawn(WorldHit *, f32, f32, void *);
    extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern u8 *shield_col;

    ShieldFxVars *shield = obj->data;

    switch (msg) {
    case MSG_CREATE: {
        ShieldFxParams *d = (ShieldFxParams *)data;
        ShieldFxBody *parent;
        Mtx pm, pinv;
        Vec3f rel;
        ShieldFxBody local;
        f32 inv;
        f32 big;

        shield = (ShieldFxVars *)heap_alloc(0x180, 0);
        obj->data = shield;
        obj->frame = &shield->body.frame;
        shield->body = d->body;
        shield->state = 0;
        shield->inst = hob_inst_create(d->model);
        obj->inst = shield->inst;
        Shield_FxInit(&shield->fx, shield->inst);
        shield->inst->def->shapes = NULL;
        inv = 1.0f / shield->inst->def->radius;
        shield->scale.x = inv * d->scale.x;
        shield->scale.y = inv * d->scale.y;
        {
            f32 sz = inv * d->scale.z;
            shield->scale.z = sz;
            big = shield->scale.x;
            if (big < shield->scale.y) {
                big = shield->scale.y;
            }
            if (big < sz) {
                big = sz;
            }
            if ((((u32)shield) << 1) & 1U) { f32 a = shield->scale.x; f32 b = shield->scale.y; sz = a + a; shield->scale.x = sz + b; }
            shield->radius = shield->inst->def->sphereScale * big;
        }
        actor_list_add(g_ObjListIds[6], obj);
        actor_list_add(g_ObjListIds[14], obj);
        shield->parent = d->parent;
        parent = Obj_GetFrame(d->parent);
        pose_to_mtx34_scaled(&pm, &parent->frame, 1.0f);
        pm.t.x = pm.t.y = pm.t.z = 0.0f;
        hal_MtxInverse(&pinv, &pm);
        rel.x = shield->body.frame.pos.x - parent->frame.pos.x;
        rel.y = shield->body.frame.pos.y - parent->frame.pos.y;
        rel.z = shield->body.frame.pos.z - parent->frame.pos.z;
        hal_MtxTransformPoint(&pinv, &rel, &local.frame.pos);
        hal_MtxTransformPoint(&pinv, &shield->body.frame.fwd, &local.frame.fwd);
        hal_MtxTransformPoint(&pinv, &shield->body.frame.up, &local.frame.up);
        pose_to_mtx34_scaled(&shield->attach, &local.frame, 1.0f);
        break;
    }
    case MSG_DESTROY:
        heap_free(shield->fx.fxData);
        hob_inst_destroy(shield->inst);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        ShieldFxBody *parent = Obj_GetFrame(shield->parent);
        Mtx pm, world;

        pose_to_mtx34_scaled(&pm, &parent->frame, 1.0f);
        hal_MtxMul(&pm, &shield->attach, &world);
        matrix_scatter_copy_orthonormalize(&shield->body.frame, &world);
        shield->body.vel = parent->vel;
        Shield_FxUpdate(&shield->fx, dt);
        break;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        s32 i;

        for (i = 0; i < 4; i++) {
            if (shield->fx.ripples[i].flags != 0) {
                break;
            }
        }
        if (i < 4) {
            if (Model_IsVisible(args->view, shield->inst, &shield->body.frame, shield->radius) != 0) {
                pose_to_mtx34_vec_scale(&shield->inst->local, &shield->body.frame, &shield->scale);
                Shield_FxDraw(&shield->fx);
                {
                    ShieldModelInst *inst = shield->inst;
                    if ((((u32)shield) << 1) & 1U) { shield->state = 1; }
                    if ((inst->node.drawNext = args->view->root) != NULL) {
                        shield->inst->node.drawNext->drawPrev = &shield->inst->node;
                    }
                }
                shield->inst->node.drawPrev = NULL;
                args->view->root = &shield->inst->node;
            }
        }
        break;
    }
    case MSG_HIT: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->type != 7) {
            s32 palIdx = 0xC;
            if (hit->hit != NULL) {
                void *color;
                ShieldFxRipple *rip;

                switch (hit->type) {
                case SHOT_LASER:
                case SHOT_LASER_HOMING:
                case SHOT_LASER_ATST:
                case SHOT_LASER_ATAT:
                case SHOT_LASER_TROOPER:
                    color = &k_shield_hit_color_red;
                    break;
                case SHOT_LASER_GREEN:
                case SHOT_LASER_TIE:
                    color = &k_shield_hit_color_green;
                    palIdx = 0xE;
                    break;
                default:
                    color = NULL;
                    break;
                }
                ion_flash_spawn(hit->hit, 0.2f, 1.4f, color);
                sndAddEmitter(NULL, &shield->body.frame.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                rip = find_free_ripple(&shield->fx);
                if (rip != NULL) {
                    Mtx inv;
                    Vec3f dir;
                    hal_MtxInverse(&inv, &shield->inst->local);
                    hal_MtxRotateVector(&inv, &hit->hit->normal, &dir);
                    hal_VecNormalize(&dir);
                    start_ripple(rip, shield_col + palIdx * 4, 1);
                    rip->threshold = k_shield_ripple_threshold;
                    rip->dir[0] = (s16)(s32)(dir.x * -256.0f);
                    rip->dir[1] = (s16)(s32)(dir.y * -256.0f);
                    rip->dir[2] = (s16)(s32)(dir.z * -256.0f);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    default:
        break;
    }
    return 1;
}

void Shield_LoadPalette(void) {
    extern s32 shield_col;

    shield_col = asset_load_file("shield_PAL");
}
