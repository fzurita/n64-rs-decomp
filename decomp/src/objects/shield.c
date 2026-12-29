/* Merged Pure-C TU: main/text2/objects/shield (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

typedef struct {
    s16 x, y, z, pad;
} ShieldVec3s;

typedef struct {
    u8 color[4];
    f32 delta[4];
    f32 threshold;
    s16 dir[3];
    u16 pad_1E;
    u16 flags;
    Vec3f spin;
    f32 age;
    f32 rate;
    f32 fade;
} ShieldRipple;
typedef struct {
    u32 flags;
    u32 layout;
} ShieldPoly;
typedef struct {
    u8 pad_0x00[8];
    F5_PTR_CELL(ShieldPoly) polys;
    s32 numPolys;
} ShieldSubMesh;
typedef struct {
    u8 pad_0x00[0x0c];
    u32 flags;
    u8 pad_0x10[4];
    s32 numVerts;
    u8 pad_0x18[0x08];
    F5_PTR_CELL(ShieldSubMesh) subMesh;
    F5_PTR_CELL(ShieldVec3s) normals;
} MeshObj;
typedef struct {
    u8 pad_0x00[8];
    F5_PTR_CELL(MeshObj) mesh;
} ShieldDrawNode;
typedef struct {
    F5_PTR_CELL(F5Ptr32) colorLists;
    F5_PTR_CELL(MeshObj) mesh;
    ShieldRipple ripples[4];
} ShieldFx;
typedef struct {
    u8 pad_0[0x6];
    u16 objId;
    u8 pad_8[0x8];
    Vec3f pos;
    u8 pad_1C[0xC];
    Vec3f scale;
    u8 pad_34[0x38];
    s32 removeWhenFar;
    u8 pad_70[0x4];
    s32 counter;
    s32 counterValue;
    s32 flag;
    s32 flagValue;
} ShieldActor;
typedef struct {
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(ShieldActor) actor;
    ObjFrame body;
    ShieldFx fx;
    f32 timer;
    u8 pad_134[0x4];
    f32 radius;
    Vec3f scale;
    Mat3x4 attach;
    u16 parent;
    u16 farTicks;
    u8 state;
} ShieldVars;
typedef struct {
    ObjFrame body;
    Vec3f scale;
    u16 parent;
    F5_PTR_CELL(char) model;
} ShieldFxParams;

extern f32 k_shield_ripple_threshold;
extern s32 k_shield_hit_color_red;
extern s32 k_shield_hit_color_green;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];
extern F5_PTR_CELL(u8) shield_col;

extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void rot_matrix_angle_fill_b(void *, f32);
extern f32 __sinf(f32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern s16 Rand_Next(void);
extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern void Map_AllocNode(void *, Vec3f *);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern f64 fabs(f64);
extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_MtxInverse(void *, void *);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_MtxRotateVector(void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern ObjFrame *Obj_GetFrame(u16);
extern void *hob_inst_create(const char *);
extern void hob_inst_destroy(void *);
extern F5_RET_ABI(u8, s32) Model_IsVisible(void *, void *, void *, f32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void pose_to_mtx34_vec_scale(void *, ObjFrame *, Vec3f *);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat3x4 *);
extern void ion_flash_spawn(void *, f32, f32, void *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void * asset_load_file(void *);

void Shield_FxInit(ShieldFx *ctx, ModelInst *inst) {
    F5_PTR_CELL(void) *outColor;
    u32 vertIdx;
    s32 polyRem;
    s32 corner;
    u16 *vertIds;
    MeshObj *mesh;
    ShieldSubMesh *subMesh;
    ShieldPoly *poly;
    ShieldDrawNode *drawNode;

    drawNode = F5_PTR_GET(inst->rootObjects, ShieldDrawNode);
    mesh = F5_PTR_GET(drawNode->mesh, MeshObj);
    F5_PTR_SET(ctx->mesh, MeshObj, mesh);
    subMesh = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(inst->rootObjects, ShieldDrawNode)->mesh, MeshObj)->subMesh, ShieldSubMesh);
    outColor = heap_alloc((mesh->numVerts + subMesh->numPolys * 4) * 4, 0);
    F5_PTR_SET(ctx->colorLists, F5Ptr32, (F5Ptr32 *)outColor);
    vertIdx = 0;
    if ((u32)mesh->numVerts != 0) {
        do {
            polyRem = subMesh->numPolys;
            poly = F5_PTR_GET(subMesh->polys, ShieldPoly);
            if (polyRem > 0) {
                do {
                    if ((poly->flags & 0x18) == 0x18) {
                        corner = 0;
                        vertIds = (u16 *)((u8 *)poly + ((poly->layout & 0xFC0000) >> 16));
                        do {
                            if (*vertIds == vertIdx) {
                                F5_PTR_SET(*outColor, void, (u8 *)poly + ((poly->layout & 0x3F000) >> 10) + corner * 4);
                                outColor++;
                            }
                            corner++;
                            vertIds++;
                        } while (corner < 4);
                    }
                    polyRem--;
                    poly = (ShieldPoly *)((u8 *)poly + ((poly->layout & 0x3F000000) >> 22));
                } while (polyRem > 0);
            }
            F5_PTR_SET(*outColor++, void, NULL);
            vertIdx++;
        } while (vertIdx < (u32)mesh->numVerts);
    }
    for (polyRem = 3; polyRem >= 0; polyRem--) {
        ctx->ripples[polyRem].flags = 0;
    }
    mesh->flags |= 0x09010008;
}

void Shield_FxDraw(ShieldFx *ctx) {
    MeshObj *mesh = F5_PTR_GET(ctx->mesh, MeshObj);
    F5_PTR_CELL(u32) *lists = F5_PTR_GET(ctx->colorLists, F5_PTR_CELL(u32));
    s32 count = mesh->numVerts;
    ShieldVec3s *norm = F5_PTR_GET(mesh->normals, ShieldVec3s);

    while (count > 0) {
        f32 r, g, b, a;
        s32 i;
        u32 rgba;

        r = g = b = a = 0.0f;

        {
            ShieldRipple *l;
            for (i = 0, l = ctx->ripples; i < 4; l++, i++) {
            f32 dot;

            if (l->flags == 0) {
                continue;
            }
            if (l->flags & 2) {
                s32 nx = norm->x;
                s32 nz = norm->z;
                dot = sqrtf((f32)(nx * nx + nz * nz));
                if (dot > 0.0f) {
                    dot = (f32)(l->dir[0] * nx + l->dir[2] * nz) * 256.0f / dot;
                }
            } else if (l->flags & 4) {
                s32 dy = (norm->y < l->dir[1]) ? (l->dir[1] - norm->y) : (norm->y - l->dir[1]);
                dot = (256.0f - (f32)dy) * 256.0f;
            } else {
                dot = (f32)(l->dir[0] * norm->x + l->dir[1] * norm->y + l->dir[2] * norm->z);
            }

            dot -= l->threshold;
            if (dot <= 0.0f) {
                continue;
            }
            {
                dot /= (65536.0f - l->threshold);
                { s32 da = (s32)l ^ 1; s32 db = (s32)ctx ^ 2; da ^= db; db ^= da; }
                r += (f32)l->color[0] + l->delta[0] * dot;
                g += (f32)l->color[1] + l->delta[1] * dot;
                b += (f32)l->color[2] + l->delta[2] * dot;
                a += (f32)l->color[3] + l->delta[3] * dot;
            }
            }
        }

        r = (r < 0.0f) ? 0.0f : ((r > 255.0f) ? 255.0f : r);
        g = (g < 0.0f) ? 0.0f : ((g > 255.0f) ? 255.0f : g);
        b = (b < 0.0f) ? 0.0f : ((b > 255.0f) ? 255.0f : b);
        a = (a < 0.0f) ? 0.0f : ((a > 255.0f) ? 255.0f : a);

        rgba = ((s32)r << 24) | ((s32)g << 16) | ((s32)b << 8) | (s32)a;
        while (F5_PTR_GET(*lists, u32) != NULL) {
            *F5_PTR_GET(*lists, u32) = rgba;
            lists++;
        }
        count--;
        norm++;
        lists++;
    }

    F5_PTR_GET(ctx->mesh, MeshObj)->flags |= 0x20;
    F5_PTR_GET(ctx->mesh, MeshObj)->flags &= ~0x180;
}

void Shield_FxUpdate(ShieldFx *lightSet, f32 dt) {
    Mat3x4 m;
    struct { f32 x, y, z, pad; } in_v, out_v;
    s32 i;
    ShieldRipple *l = lightSet->ripples;

    for (i = 0; i < 4; l++, i++) {
        if (l->flags != 0) {
            l->age += l->rate * dt;
            if (l->age < 1.0f) {
                f32 norm;

                sincos_rotate_buffer_apply(&m, l->spin.x * dt);
                if (l->spin.y != 0.0f) {
                    rot_matrix_angle_neg_call(&m, l->spin.y * dt);
                }
                if (l->spin.z != 0.0f) {
                    rot_matrix_angle_fill(&m, l->spin.z * dt);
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
                l->delta[3] = l->fade * __sinf(l->age * 3.1415927f);
            } else {
                l->flags = 0;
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
    Mat3x4 m;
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
    ShieldVars *shield = (ShieldVars *)F5_PTR_GET(obj->data, void);
    ShieldActor *a;
    ShieldRipple *rip;
    s32 i;

    switch (msg) {
    case MSG_CREATE: {
        a = (ShieldActor *)data;
        shield = (ShieldVars *)heap_alloc(sizeof(ShieldVars), 0);
        F5_PTR_SET(obj->data, void, shield);
        F5_PTR_SET(obj->frame, ObjFrame, &shield->body);
        F5_PTR_SET(shield->actor, ShieldActor, a);
        shield->body.pos.x = a->pos.x;
        shield->body.pos.y = a->pos.y;
        shield->body.pos.z = a->pos.z;
        shield->body.up.x = 0.0f;
        shield->body.up.y = 1.0f;
        shield->body.up.z = 0.0f;
        shield->body.fwd.x = 0.0f;
        shield->body.fwd.y = 0.0f;
        shield->body.fwd.z = 1.0f;
        shield->body.vel.x = shield->body.vel.y = shield->body.vel.z = 0.0f;
        shield->farTicks = 0;
        shield->state = 0;
        F5_PTR_SET(shield->inst, ModelInst, hob_inst_create("shield"));
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(shield->inst, ModelInst));
        Shield_FxInit(&shield->fx, F5_PTR_GET(shield->inst, ModelInst));
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->shapes, void, NULL);
        F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->radiusSq = 1.0f;
        F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->center.x = F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->center.y = F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->center.z = 0.0f;
        rip = Shield_FxFindFree(&shield->fx);
        Shield_FxStartRipple(rip, F5_PTR_GET(shield_col, u8) + 0x18, 1);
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
        shield->scale.x = (1.0f / F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->boundingRadius) * a->scale.x;
        shield->radius = F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->boundRadius * F5_PTR_GET(shield->actor, ShieldActor)->scale.x;
        pose_to_mtx34_scaled(F5_PTR_GET(shield->inst, ModelInst)->local, &shield->body, shield->scale.x);
        actor_list_add(g_ObjListIds[6], obj);
        actor_list_add(g_ObjListIds[14], obj);
        break;
    }
    case MSG_DESTROY:
        heap_free(F5_PTR_GET(shield->fx.colorLists, void));
        F5_PTR_GET(shield->actor, ShieldActor)->objId = 0xFFFF;
        if (shield->state == 0) {
            Map_AllocNode(F5_PTR_GET(shield->actor, ShieldActor), &F5_PTR_GET(shield->actor, ShieldActor)->pos);
        }
        hob_inst_destroy(F5_PTR_GET(shield->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        u8 state = shield->state;
        if (state == 0) {
            if (F5_PTR_GET(shield->actor, ShieldActor)->removeWhenFar != 0) {
                if (level_obj_in_despawn_range(&shield->body.pos) != 0) {
                    shield->farTicks = 0;
                } else {
                    shield->farTicks++;
                    if ((s16)shield->farTicks > 0x14) {
                        actor_destroy(obj->id);
                        return 1;
                    }
                }
            }
            a = F5_PTR_GET(shield->actor, ShieldActor);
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
                    Shield_FxStartRipple(rip, F5_PTR_GET(shield_col, u8), 3);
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
                Shield_FxStartRipple(rip, F5_PTR_GET(shield_col, u8) + 0x18, 1);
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
        DrawMsgArgs *draw = (DrawMsgArgs *)data;
        if (Model_IsVisible(F5_PTR_GET(draw->view, void), F5_PTR_GET(shield->inst, ModelInst), &shield->body, shield->radius) != 0) {
            void *root;
            Shield_FxDraw(&shield->fx);
            do {
                F5_PTR_SET(F5_PTR_GET(shield->inst, ModelInst)->drawNext, void, (root = F5_PTR_LOAD(F5_PTR_GET(draw->view, void), void)));
            } while (0);
            if (root != NULL) {
                F5_PTR_STORE((u8 *)F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->drawNext, void) + 4, void, &F5_PTR_GET(shield->inst, ModelInst)->drawNext);
            }
            F5_PTR_SET(F5_PTR_GET(shield->inst, ModelInst)->drawPrev, void, NULL);
            F5_PTR_STORE(F5_PTR_GET(draw->view, void), void, &F5_PTR_GET(shield->inst, ModelInst)->drawNext);
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->type != 7 && F5_PTR_GET(hit->pos, void) != NULL) {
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
            ion_flash_spawn(F5_PTR_GET(hit->pos, void), 0.2f, 1.4f, color);
            sndAddEmitter(0, &shield->body.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
            if (shield->state == 0) {
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Mat3x4 inv;
                    Vec3f dir;
                    hal_MtxInverse(&inv, F5_PTR_GET(shield->inst, ModelInst)->local);
                    hal_MtxRotateVector(&inv, (u8 *)F5_PTR_GET(hit->pos, void) + 0xC, &dir);
                    hal_VecNormalize(&dir);
                    Shield_FxStartRipple(rip, F5_PTR_GET(shield_col, u8) + i * 4, 1);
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

s32 Shield_FxHandler(GameObj *obj, u16 msg, void *data) {
    ShieldVars *shield = F5_PTR_GET(obj->data, ShieldVars);

    switch (msg) {
    case MSG_CREATE: {
        ShieldFxParams *d = (ShieldFxParams *)data;
        ObjFrame *parent;
        Mat3x4 pm, pinv;
        Vec3f rel;
        ObjFrame local;
        f32 inv;
        f32 big;

        shield = (ShieldVars *)heap_alloc(0x180, 0);
        F5_PTR_SET(obj->data, ShieldVars, shield);
        F5_PTR_SET(obj->frame, ObjFrame, &shield->body);
        shield->body = d->body;
        shield->state = 0;
        F5_PTR_SET(shield->inst, ModelInst, hob_inst_create(F5_PTR_GET(d->model, char)));
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(shield->inst, ModelInst));
        Shield_FxInit(&shield->fx, F5_PTR_GET(shield->inst, ModelInst));
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->shapes, void, NULL);
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->boundingRadius;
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
            shield->radius = F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->boundRadius * big;
        }
        actor_list_add(g_ObjListIds[6], obj);
        actor_list_add(g_ObjListIds[14], obj);
        shield->parent = d->parent;
        parent = Obj_GetFrame(d->parent);
        pose_to_mtx34_scaled(&pm, parent, 1.0f);
        pm.m[9] = pm.m[10] = pm.m[11] = 0.0f;
        hal_MtxInverse(&pinv, &pm);
        rel.x = shield->body.pos.x - parent->pos.x;
        rel.y = shield->body.pos.y - parent->pos.y;
        rel.z = shield->body.pos.z - parent->pos.z;
        hal_MtxTransformPoint(&pinv, &rel, &local.pos);
        hal_MtxTransformPoint(&pinv, &shield->body.fwd, &local.fwd);
        hal_MtxTransformPoint(&pinv, &shield->body.up, &local.up);
        pose_to_mtx34_scaled(&shield->attach, &local, 1.0f);
        break;
    }
    case MSG_DESTROY:
        heap_free(F5_PTR_GET(shield->fx.colorLists, void));
        hob_inst_destroy(F5_PTR_GET(shield->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        ObjFrame *parent = Obj_GetFrame(shield->parent);
        Mat3x4 pm, world;

        pose_to_mtx34_scaled(&pm, parent, 1.0f);
        hal_MtxMul(&pm, &shield->attach, &world);
        matrix_scatter_copy_orthonormalize(&shield->body, &world);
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
            if (Model_IsVisible(F5_PTR_GET(args->view, HalView), F5_PTR_GET(shield->inst, ModelInst), &shield->body, shield->radius) != 0) {
                pose_to_mtx34_vec_scale(F5_PTR_GET(shield->inst, ModelInst)->local, &shield->body, &shield->scale);
                Shield_FxDraw(&shield->fx);
                {
                    ModelInst *inst = F5_PTR_GET(shield->inst, ModelInst);
                    if ((((u32)shield) << 1) & 1U) { shield->state = 1; }
                    if (F5_PTR_SET(inst->drawNext, void, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->root, void)) != NULL) {
                        F5_PTR_STORE((u8 *)F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->drawNext, void) + 4, void, &F5_PTR_GET(shield->inst, ModelInst)->drawNext);
                    }
                }
                F5_PTR_SET(F5_PTR_GET(shield->inst, ModelInst)->drawPrev, void, NULL);
                F5_PTR_SET(F5_PTR_GET(args->view, HalView)->root, void, &F5_PTR_GET(shield->inst, ModelInst)->drawNext);
            }
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->type != 7) {
            s32 palIdx = 0xC;
            if (F5_PTR_GET(hit->pos, WorldHit) != NULL) {
                void *color;
                ShieldRipple *rip;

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
                ion_flash_spawn(F5_PTR_GET(hit->pos, WorldHit), 0.2f, 1.4f, color);
                sndAddEmitter(NULL, &shield->body.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Mat3x4 inv;
                    Vec3f dir;
                    hal_MtxInverse(&inv, F5_PTR_GET(shield->inst, ModelInst)->local);
                    hal_MtxRotateVector(&inv, &F5_PTR_GET(hit->pos, WorldHit)->normal, &dir);
                    hal_VecNormalize(&dir);
                    Shield_FxStartRipple(rip, F5_PTR_GET(shield_col, u8) + palIdx * 4, 1);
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
    F5_PTR_SET(shield_col, u8, asset_load_file("shield_PAL"));
}
