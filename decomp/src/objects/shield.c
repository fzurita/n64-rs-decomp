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
    F5_PTR_CELL(Vec3s) normals;
} MeshObj;
typedef struct {
    u8 pad_0x00[8];
    F5_PTR_CELL(MeshObj) mesh;
} ShieldDrawNode;
typedef struct {
    u8 pad_0x00[0x1C];
    F5_PTR_CELL(ShieldDrawNode) drawNode;
} ShieldInstHeader;
typedef struct {
    F5_PTR_CELL(F5Ptr32) colorLists;
    F5_PTR_CELL(MeshObj) mesh;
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
    F5_PTR_CELL(void) colors;
    F5_PTR_CELL(void) mesh;
    ShieldRipple ripples[4];
} ShieldFx;
typedef struct {
    u8 pad_0[0x34];
    f32 radius;
    u8 pad_38[0xC];
    f32 sphereScale;
    f32 radiusSq;
    Vec3 center;
    F5_PTR_CELL(void) shapes;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad_4[0x8];
    F5_PTR_CELL(void) drawNext;
    F5_PTR_CELL(void) drawPrev;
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
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(ShieldActor) actor;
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
    F5_PTR_CELL(void) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad_10[0x6];
    u16 id;
} GameObj;
typedef struct {
    u16 sourceId;
    u16 pad_2;
    u16 type;
    u16 pad_6;
    F5_PTR_CELL(void) pos;
} HitMsg;
typedef struct {
    F5_PTR_CELL(F5Ptr32) view;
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
    F5_PTR_CELL(void) shapes;
} ShieldModelDef;
typedef struct ModelNode ModelNode;
struct ModelNode {
    F5_PTR_CELL(ModelNode) drawNext;
    F5_PTR_CELL(ModelNode) drawPrev;
};
typedef struct {
    F5_PTR_CELL(ShieldModelDef) def;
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
    F5_PTR_CELL(void) fxData;
    u32 pad04;
    ShieldFxRipple ripples[4];
    u32 padF8[2];
} ShieldFxState;
typedef struct {
    F5_PTR_CELL(ShieldModelInst) inst;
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
    F5_PTR_CELL(char) model;
} ShieldFxParams;
typedef struct {
    u32 handler;
    F5_PTR_CELL(ShieldFxVars) data;
    F5_PTR_CELL(Frame) frame;
    F5_PTR_CELL(ShieldModelInst) inst;
} ShieldFxObj;
typedef struct {
    F5_PTR_CELL(ModelNode) root;
} HalView;
typedef struct {
    F5_PTR_CELL(HalView) view;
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
    F5_PTR_CELL(WorldHit) hit;
} ObjHitMsg;

extern f32 k_shield_ripple_threshold;
extern s32 k_shield_hit_color_red;
extern s32 k_shield_hit_color_green;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];
extern F5_PTR_CELL(u8) shield_col;

extern void sincos_rotate_buffer_apply(Mat43 *, f32);
extern void rot_matrix_angle_neg_call(Mat43 *, f32);
extern void rot_matrix_angle_fill(Mat43 *, f32);
extern void rot_matrix_angle_fill_b(void *, f32);
extern f32 __sinf(f32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern s16 Rand_Next(void);
extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern void Map_AllocNode(void *, Vec3 *);
extern s32 level_obj_in_despawn_range(Vec3 *);
extern f64 fabs(f64);
extern void hal_MtxMul(Mtx *, Mtx *, Mtx *);
extern void hal_MtxInverse(void *, void *);
extern void hal_MtxTransformPoint(Mtx *, Vec3f *, Vec3f *);
extern void hal_MtxRotateVector(void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern ShieldFxBody *Obj_GetFrame(u16);
extern void *hob_inst_create(const char *);
extern void hob_inst_destroy(void *);
extern F5_RET_ABI(u8, s32) Model_IsVisible(void *, void *, void *, f32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void pose_to_mtx34_vec_scale(Mtx *, Frame *, Vec3f *);
extern void matrix_scatter_copy_orthonormalize(Frame *, Mtx *);
extern void ion_flash_spawn(void *, f32, f32, void *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void * asset_load_file(void *);

void Shield_FxInit(LightCtx *ctx, ShieldInstHeader *inst) {
    F5_PTR_CELL(void) *outColor;
    u32 vertIdx;
    s32 polyRem;
    s32 corner;
    u16 *vertIds;
    MeshObj *mesh;
    ShieldSubMesh *subMesh;
    ShieldPoly *poly;

    mesh = F5_PTR_GET(F5_PTR_GET(inst->drawNode, ShieldDrawNode)->mesh, MeshObj);
    F5_PTR_SET(ctx->mesh, MeshObj, mesh);
    subMesh = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(inst->drawNode, ShieldDrawNode)->mesh, MeshObj)->subMesh, ShieldSubMesh);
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
        ctx->lights[polyRem].flags = 0;
    }
    mesh->flags |= 0x09010008;
}

void Shield_FxDraw(LightCtx *ctx) {
    MeshObj *mesh = F5_PTR_GET(ctx->mesh, MeshObj);
    F5_PTR_CELL(u32) *lists = F5_PTR_GET(ctx->colorLists, F5_PTR_CELL(u32));
    s32 count = mesh->numVerts;
    Vec3s *norm = F5_PTR_GET(mesh->normals, Vec3s);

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

void Shield_FxUpdate(LightSet *lightSet, f32 dt) {
    Mat43 m;
    Vec4 in_v;
    Vec4 out_v;
    s32 i;
    Light *l = lightSet->lights;

    for (i = 0; i < 4; l++, i++) {
        if (l->active != 0) {
            l->t += l->dt * dt;
            if (l->t < 1.0f) {
                f32 norm;

                sincos_rotate_buffer_apply(&m, l->rx * dt);
                if (l->ry != 0.0f) {
                    rot_matrix_angle_neg_call(&m, l->ry * dt);
                }
                if (l->rz != 0.0f) {
                    rot_matrix_angle_fill(&m, l->rz * dt);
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
    ShieldVars *shield = (ShieldVars *)F5_PTR_GET(obj->data, void);
    ShieldActor *a;
    ShieldRipple *rip;
    s32 i;

    switch (msg) {
    case MSG_CREATE: {
        a = (ShieldActor *)data;
        shield = (ShieldVars *)heap_alloc(sizeof(ShieldVars), 0);
        F5_PTR_SET(obj->data, void, shield);
        F5_PTR_SET(obj->frame, ObjFrame, &shield->body.frame);
        F5_PTR_SET(shield->actor, ShieldActor, a);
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
        shield->scale.x = (1.0f / F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->radius) * a->scale.x;
        shield->radius = F5_PTR_GET(F5_PTR_GET(shield->inst, ModelInst)->def, ModelDef)->sphereScale * F5_PTR_GET(shield->actor, ShieldActor)->scale.x;
        pose_to_mtx34_scaled(&F5_PTR_GET(shield->inst, ModelInst)->local, &shield->body.frame, shield->scale.x);
        actor_list_add(g_ObjListIds[6], obj);
        actor_list_add(g_ObjListIds[14], obj);
        break;
    }
    case MSG_DESTROY:
        heap_free(F5_PTR_GET(shield->fx.colors, void));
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
        DrawMsg *draw = (DrawMsg *)data;
        if (Model_IsVisible(F5_PTR_GET(draw->view, void), F5_PTR_GET(shield->inst, ModelInst), &shield->body.frame, shield->radius) != 0) {
            void *root;
            Shield_FxDraw((LightCtx *)&shield->fx);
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
            sndAddEmitter(0, &shield->body.frame.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
            if (shield->state == 0) {
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Mat34 inv;
                    Vec3 dir;
                    hal_MtxInverse(&inv, &F5_PTR_GET(shield->inst, ModelInst)->local);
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
    ShieldFxVars *shield = F5_PTR_GET(obj->data, ShieldFxVars);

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
        F5_PTR_SET(obj->data, ShieldFxVars, shield);
        F5_PTR_SET(obj->frame, Frame, &shield->body.frame);
        shield->body = d->body;
        shield->state = 0;
        F5_PTR_SET(shield->inst, ShieldModelInst, hob_inst_create(F5_PTR_GET(d->model, char)));
        F5_PTR_SET(obj->inst, ShieldModelInst, F5_PTR_GET(shield->inst, ShieldModelInst));
        Shield_FxInit(&shield->fx, F5_PTR_GET(shield->inst, ShieldModelInst));
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(shield->inst, ShieldModelInst)->def, ShieldModelDef)->shapes, void, NULL);
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(shield->inst, ShieldModelInst)->def, ShieldModelDef)->radius;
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
            shield->radius = F5_PTR_GET(F5_PTR_GET(shield->inst, ShieldModelInst)->def, ShieldModelDef)->sphereScale * big;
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
        heap_free(F5_PTR_GET(shield->fx.fxData, void));
        hob_inst_destroy(F5_PTR_GET(shield->inst, ShieldModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        ShieldFxBody *parent = Obj_GetFrame(shield->parent);
        Mtx pm, world;

        pose_to_mtx34_scaled(&pm, &parent->frame, 1.0f);
        hal_MtxMul(&pm, &shield->attach, &world);
        matrix_scatter_copy_orthonormalize(&shield->body.frame, &world);
        shield->body.vel = parent->vel;
        Shield_FxUpdate((LightSet *)&shield->fx, dt);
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
            if (Model_IsVisible(F5_PTR_GET(args->view, HalView), F5_PTR_GET(shield->inst, ShieldModelInst), &shield->body.frame, shield->radius) != 0) {
                pose_to_mtx34_vec_scale(&F5_PTR_GET(shield->inst, ShieldModelInst)->local, &shield->body.frame, &shield->scale);
                Shield_FxDraw((LightCtx *)&shield->fx);
                {
                    ShieldModelInst *inst = F5_PTR_GET(shield->inst, ShieldModelInst);
                    if ((((u32)shield) << 1) & 1U) { shield->state = 1; }
                    if (F5_PTR_SET(inst->node.drawNext, ModelNode, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->root, ModelNode)) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(shield->inst, ShieldModelInst)->node.drawNext, ModelNode)->drawPrev, ModelNode, &F5_PTR_GET(shield->inst, ShieldModelInst)->node);
                    }
                }
                F5_PTR_SET(F5_PTR_GET(shield->inst, ShieldModelInst)->node.drawPrev, ModelNode, NULL);
                F5_PTR_SET(F5_PTR_GET(args->view, HalView)->root, ModelNode, &F5_PTR_GET(shield->inst, ShieldModelInst)->node);
            }
        }
        break;
    }
    case MSG_HIT: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->type != 7) {
            s32 palIdx = 0xC;
            if (F5_PTR_GET(hit->hit, WorldHit) != NULL) {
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
                ion_flash_spawn(F5_PTR_GET(hit->hit, WorldHit), 0.2f, 1.4f, color);
                sndAddEmitter(NULL, &shield->body.frame.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                rip = find_free_ripple(&shield->fx);
                if (rip != NULL) {
                    Mtx inv;
                    Vec3f dir;
                    hal_MtxInverse(&inv, &F5_PTR_GET(shield->inst, ShieldModelInst)->local);
                    hal_MtxRotateVector(&inv, &F5_PTR_GET(hit->hit, WorldHit)->normal, &dir);
                    hal_VecNormalize(&dir);
                    start_ripple(rip, F5_PTR_GET(shield_col, u8) + palIdx * 4, 1);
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
