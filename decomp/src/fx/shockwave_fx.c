/* Merged Pure-C TU: main/engine/game/shockwave_fx (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef enum GlowAnimPhase {
    GLOW_PHASE_ON       = 0,
    GLOW_PHASE_FADE_OUT = 1,
    GLOW_PHASE_OFF      = 2,
    GLOW_PHASE_FADE_IN  = 3
} GlowAnimPhase;

typedef struct {
    F5_PTR_CELL(ModelInst) inst;
    ObjFrame frame;
    Color4 tint;
    u32 type;
    f32 size;
    f32 growth;
    f32 left;
    f32 rate;
    f32 spinSpeed;
    f32 spin;
} SfxShockwave;
typedef struct {
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(Color4) colour;
    u32 type;
    f32 size;
    f32 endSize;
    f32 life;
} SfxShockwaveParams;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} TrailVtx;
typedef struct {
    u32 flags;
    u32 offsets;
    u32 mat;
    s16 idx[4];
    s16 uv[8];
    Color4 rgba[4];
} TrailPoly;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(TrailPoly) polys;
    s32 count;
} TrailPrims;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) source;
    u32 flags;
    u32 fogDist;
    s32 numVerts;
    s32 numNormals;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(void) prims;
    F5_PTR_CELL(void) verts;
    F5_PTR_CELL(void) normals;
    u8 pad2C[0x30];
} HalObject;
typedef struct {
    u16 ownerHandle;     /* 0x00 */
    u16 ownerId;         /* 0x02 */
    u16 count;           /* 0x04 */
    u16 maxSegs;         /* 0x06 */
    u8 dirty;            /* 0x08 */
    u8 detached;         /* 0x09 */
    u8 fadeRate;         /* 0x0A */
    u8 nodeIdx;          /* 0x0B */
    s32 partIdx;         /* 0x0C */
    f32 halfWidth;       /* 0x10 */
    f32 step;            /* 0x14 */
    f32 stepRate;        /* 0x18 */
    Vec3f origin;        /* 0x1C */
    Vec3f offset;        /* 0x28 */
    Color4 color;        /* 0x34 */
    F5_PTR_CELL(Color4) colorRamp;   /* 0x38 */
    /* 0x3C: 0x224 bytes copied from g_sfxTrailTemplate */
    ModelNode node;      /* 0x3C..0x87 */
    HalObject obj;       /* 0x88..0xE3 */
    TrailPrims prims;    /* 0xE4..0xF3 */
    TrailPoly polys[7];  /* 0xF4..0x25F */
    TrailVtx vertsBuf[16]; /* 0x260..0x2DF */
} TrailData;
typedef struct {
    u16 ownerId;         /* 0x00 */
    s16 life;            /* 0x02 */
    u8 nodeIdx;
    s32 partIdx;         /* 0x08 */
    f32 halfWidth;       /* 0x0C */
    F5_PTR_CELL(Vec3f) offset;       /* 0x10 */
    F5_PTR_CELL(Color4) color;       /* 0x14 */
    u8 directId;         /* 0x18 */
    u8 useRamp;          /* 0x19 */
} TrailParams;
typedef struct SprPrim SprPrim;
struct SprPrim {
    F5_PTR_CELL(SprPrim) next;
    F5_PTR_CELL(SprPrim) prev;
    s16 pos[3];
    u16 pad0E;
    s16 flags;
    u16 material;
    u8 pad14[8];
    f32 angle;
    f32 width;
    f32 height;
    s16 pivotX;
    s16 pivotY;
    Color4 rgba;
};
typedef struct SfxGlow SfxGlow;
struct SfxGlow {
    u8 type;
    u8 animPhase;
    s16 animCounter;
    u8 count;
    u8 sub;
    u8 frameSlot;
    union {
        F5_PTR_CELL(SfxGlow) more;
        SprPrim spr;
    } u;
};
typedef struct {
    u8 pad00[0x18];
    s32 glowFlags;
} GlowModelMeta;
typedef struct {
    CamMode cam;
    u8 pad08[0x44];
    Vec3f pos;
} ViewCamera;

extern F5_PTR_CELL(void) k_sfx_model_names[];
extern u16 g_explo_texmat_ids[];
extern u16 g_ion_exp_texmat_ids[];
extern u16 g_PlayerStatusFlags;
extern F5_PTR_CELL(ViewCamera) g_ViewCamera;
extern s32 g_sfxTrailTemplate;
extern s32 g_sfxTrailCount;
extern f32 k_sfx_glow_sizes[];
extern u32 g_GameInfoFlags;
extern F5_PTR_CELL(u16) g_ParticleSprites;
extern f32 k_sfx_glow_normal_offsets[];
extern u8 g_glowFreeCount;
extern F5_PTR_CELL(u8) g_glowFreeList;
extern F5_PTR_CELL(ObjFrame) g_glowFrames;
extern u16 g_ObjListMisc[];
extern Color4 k_sfx_glow_colors[];

extern void hal_MtxMul(void *, void *, void *);
extern void rot_matrix_angle_fill_b(void *, f32);
extern f32 __sinf(f32);
extern void actor_destroy(u16);
extern ModelInst *hob_inst_create_cloned_mesh(void *);
extern void hob_inst_tint_vertex_colors(ModelInst *, Color4 *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void hob_mesh_replace_material(void *, u16, u16);
extern void pose_to_mtx34_vec_scale(void *, ObjFrame *, Vec3f *);
extern void *gsys_malloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern void hal_MtxTransformPoint(f32 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, f32 *);
extern void cast_walk_rec_init_triple(f32 *, f32, f32, f32);
extern f32 hal_VecNormalize(void *);
extern void List_Free(u16);
extern GameObj *Obj_Get(s32);
extern ObjFrame *Obj_GetFrame(s32);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern void pose_to_mtx34_scaled(f32 *, ObjFrame *, f32);
extern u16 Player_GetObjId(s32);
extern F5_RET_ABI(u8, s32) hob_inst_get_hardpoint_count(void *, void *, s32 *);
extern void *heap_alloc(s32, s32);
extern s32 Rand_Next(void);
extern f32 hal_VecNormalizeTo(void *, void *);
extern u16 actor_list_add(u16, void *);
extern s32 hob_inst_get_hardpoint_indexed(void *, void *, s32, s32 *, void *, void *, s32);

s32 actor_shockwave_handler(GameObj *obj, u16 msg, void *data) {
    SfxShockwave *m = F5_PTR_GET(obj->data, SfxShockwave);

    switch (msg) {
    case MSG_CREATE: {
        m->frame = *F5_PTR_GET(((SfxShockwaveParams *)data)->frame, ObjFrame);
        F5_PTR_SET(obj->frame, ObjFrame, &m->frame);
        m->type = ((SfxShockwaveParams *)data)->type;
        F5_PTR_SET(m->inst, ModelInst, hob_inst_create_cloned_mesh(F5_PTR_GET(k_sfx_model_names[m->type & 0xFF], void)));
        F5_PTR_GET(m->inst, ModelInst)->nodeFlags = (F5_PTR_GET(m->inst, ModelInst)->nodeFlags & 0xF03FFFFFU) | 0x09000000U;
        m->size = ((SfxShockwaveParams *)data)->size;
        m->growth = ((SfxShockwaveParams *)data)->endSize - ((SfxShockwaveParams *)data)->size;
        m->left = 1.0f;
        m->spinSpeed = 640.0f;
        m->spin = 0.0f;
        m->rate = 1.0f / ((SfxShockwaveParams *)data)->life;
        if (F5_PTR_GET(((SfxShockwaveParams *)data)->colour, Color4) == NULL) {
            m->tint.r = 0xFF;
            m->tint.g = 0xFF;
            m->tint.b = 0xFF;
        } else {
            m->tint = *F5_PTR_GET(((SfxShockwaveParams *)data)->colour, Color4);
        }
        actor_list_add(g_ObjListMisc[0], obj);
        return 1;
    }
    case MSG_DESTROY:
        hob_inst_destroy(F5_PTR_GET(m->inst, ModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        m->left -= dt * m->rate;
        if (m->left <= 0.0f) {
            actor_destroy(obj->id);
            return 1;
        }
        m->spin += m->spinSpeed * dt;
        break;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        f32 s;
        Vec3f scale;
        Mat3x4 rot;

        m->tint.a = (u8)(u32)(m->left * 255.0f);
        hob_inst_tint_vertex_colors(F5_PTR_GET(m->inst, ModelInst), &m->tint);
        if ((m->type & 0xFF) == 2) {
            hob_mesh_replace_material(F5_PTR_GET(m->inst, ModelInst)->node1, 0xFFFF, g_explo_texmat_ids[(s32)((1.0f - m->left) * 20.0f)]);
        } else if ((m->type & 0xFF) == 3) {
            hob_mesh_replace_material(F5_PTR_GET(m->inst, ModelInst)->node1, 0xFFFF, g_ion_exp_texmat_ids[(s32)((1.0f - m->left) * 6.0f)]);
        }
        if (!(m->type & 0x8000)) {
            s = m->size + __sinf((1.0f - m->left) * 3.1415927f * 0.5f) * m->growth;
        } else if (m->left > 0.5f) {
            s = m->size + __sinf((1.0f - m->left) * 3.1415927f) * m->growth;
        } else {
            s = __sinf((1.0f - m->left) * 3.1415927f) * (m->size + m->growth);
        }
        scale.x = m->frame.vel.x * s;
        scale.y = m->frame.vel.y * s;
        scale.z = m->frame.vel.z * s;
        pose_to_mtx34_vec_scale(F5_PTR_GET(m->inst, ModelInst)->local, &m->frame, &scale);
        rot_matrix_angle_fill_b(&rot, m->spin);
        hal_MtxMul(F5_PTR_GET(m->inst, ModelInst)->local, &rot, F5_PTR_GET(m->inst, ModelInst)->local);
        Model_Draw(F5_PTR_GET(args->view, HalView), F5_PTR_GET(m->inst, ModelInst), &m->frame, s * 2.0f);
        break;
    }
    default:
        return 1;
    }
    return 1;
}

s32 actor_ribbon_trail_handler(GameObj *obj, u16 msg, void *data) {
    TrailData *t = F5_PTR_GET(obj->data, TrailData);
    s32 i;
    f32 fade;

    switch (msg) {
    case MSG_CREATE: {
        TrailPoly *p;

        t = (TrailData *)gsys_malloc(0x2E0, 0);
        F5_PTR_SET(obj->data, TrailData, t);
        t->ownerHandle = (((TrailParams *)data)->directId == 0) ? Obj_MakeRef(0xFFFF, ((TrailParams *)data)->ownerId) : 0xFFFF;
        t->ownerId = ((TrailParams *)data)->ownerId;
        c_memcpy(&t->node, &g_sfxTrailTemplate, 0x224);
        F5_PTR_SET(t->node.objects, void, &t->obj);
        F5_PTR_SET(t->obj.prims, void, &t->prims);
        F5_PTR_SET(t->obj.verts, void, t->vertsBuf);
        F5_PTR_SET(t->prims.polys, TrailPoly, t->polys);
        if (F5_PTR_GET(((TrailParams *)data)->color, Color4) == NULL) {
            t->color.b = 0xFF;
            t->color.g = 0xFF;
            t->color.r = 0xFF;
            t->color.a = 0x80;
        } else {
            t->color = *F5_PTR_GET(((TrailParams *)data)->color, Color4);
        }
        p = t->polys;
        for (i = 0; i < 7; i++) {
            p->rgba[0] = t->color;
            p->rgba[1] = t->color;
            p->rgba[2] = t->color;
            p->rgba[3] = t->color;
            p++;
        }
        t->dirty = 0;
        t->detached = 0;
        t->fadeRate = 0;
        F5_PTR_SET(t->colorRamp, Color4, (((TrailParams *)data)->useRamp != 0) ? F5_PTR_GET(((TrailParams *)data)->color, Color4) : NULL);
        t->count = 0;
        t->maxSegs = 6;
        t->halfWidth = ((TrailParams *)data)->halfWidth;
        t->partIdx = ((TrailParams *)data)->partIdx;
        t->nodeIdx = ((TrailParams *)data)->nodeIdx;
        if (F5_PTR_GET(((TrailParams *)data)->offset, Vec3f) != NULL) {
            t->offset = *F5_PTR_GET(((TrailParams *)data)->offset, Vec3f);
        }
        t->step = 0.0f;
        t->stepRate = 210.0f / (f32)((TrailParams *)data)->life;
        actor_list_add(g_ObjListMisc[0], obj);
        g_sfxTrailCount++;
        break;
    }
    case MSG_DESTROY:
        List_Free(t->ownerHandle);
        g_sfxTrailCount--;
        break;
    case MSG_RESET:
        t->fadeRate = 0x80;
        break;
    case MSG_UPDATE:
        if (t->detached != 0 || (t->ownerHandle != 0xFFFF && Ref_GetId(t->ownerHandle) == 0xFFFF)) {
            t->maxSegs--;
            if (t->maxSegs == 0) {
                actor_destroy(obj->id);
                return 1;
            }
            return 1;
        }
        t->dirty = 1;
        t->step += t->stepRate * *(f32 *)data;
        if (t->fadeRate != 0) {
            fade = (f32)t->fadeRate * 2.0f * *(f32 *)data;
            if ((f32)t->polys[0].rgba[0].a <= fade) {
                actor_destroy(obj->id);
                return 1;
            }
            {
                TrailPoly *p = t->polys;
                i = 7;
                do {
                    p->rgba[0].a = (u8)((f32)p->rgba[0].a - fade);
                    p->rgba[1].a = (u8)((f32)p->rgba[1].a - fade);
                    p->rgba[2].a = (u8)((f32)p->rgba[2].a - fade);
                    p->rgba[3].a = (u8)((f32)p->rgba[3].a - fade);
                    i--;
                    p++;
                } while (i > 0);
            }
            return 1;
        }
        break;
    case MSG_DRAW: {
        Vec3f pt[4];
        TrailVtx prevL;
        TrailVtx prevR;
        f32 posBuf[4];
        f32 sideBuf[4];
        f32 mtx[12];
        TrailVtx *vp;
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        s32 idx;

        if (t->dirty != 0) {
            if (t->ownerHandle == 0xFFFF || Ref_GetId(t->ownerHandle) != 0xFFFF) {
                ObjFrame *frame;
                frame = Obj_GetFrame((t->ownerHandle != 0xFFFF) ? (s32)Ref_GetId(t->ownerHandle) : (s32)t->ownerId);
                if (frame != NULL) {
                    if (t->count == 0) {
                        t->origin = frame->pos;
                        cast_walk_rec_init_triple(t->node.local, t->origin.x, t->origin.y, t->origin.z);
                    }
                    if (t->partIdx >= 0) {
                        GameObj *owner;
                        void *inst;
                        do { owner = Obj_Get((t->ownerHandle != 0xFFFF) ? (s32)Ref_GetId(t->ownerHandle) : (s32)t->ownerId); } while (0);
                        inst = F5_PTR_GET(owner->inst, void);
                        hob_inst_get_hardpoint_indexed(inst, 0, t->nodeIdx, &t->partIdx, pt, 0, 0);
                        hal_VecCross((Vec3f *)sideBuf, &pt[1], &pt[2]);
                        *(Vec3f *)posBuf = pt[0];
                    } else {
                        pose_to_mtx34_scaled(mtx, frame, 1.0f);
                        hal_MtxTransformPoint(mtx, &t->offset, (Vec3f *)posBuf);
                        sideBuf[0] = posBuf[0] - F5_PTR_GET(g_ViewCamera, ViewCamera)->pos.x;
                        sideBuf[1] = posBuf[1] - F5_PTR_GET(g_ViewCamera, ViewCamera)->pos.y;
                        sideBuf[2] = posBuf[2] - F5_PTR_GET(g_ViewCamera, ViewCamera)->pos.z;
                        hal_VecCross((Vec3f *)sideBuf, &frame->fwd, (Vec3f *)sideBuf);
                        hal_VecNormalize((Vec3f *)sideBuf);
                        if (sideBuf[0] > 0.0f) {
                            sideBuf[0] = -sideBuf[0];
                            sideBuf[1] = -sideBuf[1];
                            sideBuf[2] = -sideBuf[2];
                        }
                    }
                    posBuf[0] -= t->origin.x;
                    posBuf[1] -= t->origin.y;
                    posBuf[2] -= t->origin.z;
                    if (posBuf[0] * posBuf[0] + posBuf[1] * posBuf[1] + posBuf[2] * posBuf[2] > 4096.0f) {
                        pt[0].x = (frame->pos.x - t->origin.x) * 256.0f;
                        pt[0].y = (frame->pos.y - t->origin.y) * 256.0f;
                        pt[0].z = (frame->pos.z - t->origin.z) * 256.0f;
                        posBuf[0] -= frame->pos.x - t->origin.x;
                        posBuf[1] -= frame->pos.y - t->origin.y;
                        posBuf[2] -= frame->pos.z - t->origin.z;
                        vp = &t->vertsBuf[0];
                        t->origin = frame->pos;
                        cast_walk_rec_init_triple(t->node.local, t->origin.x, t->origin.y, t->origin.z);
                        idx = 16;
                        do {
                            vp->x = (s16)(s32)((f32)vp->x - pt[0].x);
                            vp->y = (s16)(s32)((f32)vp->y - pt[0].y);
                            vp->z = (s16)(s32)((f32)vp->z - pt[0].z);
                            idx--;
                            vp++;
                        } while (idx > 0);
                    }
                    sideBuf[0] *= t->halfWidth;
                    sideBuf[1] *= t->halfWidth;
                    sideBuf[2] *= t->halfWidth;
                    if (t->count == 0) {
                        vp = &t->vertsBuf[0];
                        vp[0].x = (s16)(s32)((posBuf[0] - sideBuf[0]) * 256.0f);
                        vp[0].y = (s16)(s32)((posBuf[1] - sideBuf[1]) * 256.0f);
                        vp[0].z = (s16)(s32)((posBuf[2] - sideBuf[2]) * 256.0f);
                        vp[1].x = (s16)(s32)((posBuf[0] + sideBuf[0]) * 256.0f);
                        vp[1].y = (s16)(s32)((posBuf[1] + sideBuf[1]) * 256.0f);
                        vp[1].z = (s16)(s32)((posBuf[2] + sideBuf[2]) * 256.0f);
                        t->step = 0.0f;
                        t->count++;
                    } else if (t->step > 1.0f) {
                        prevL = t->vertsBuf[((t->count - 1) % 8) * 2];
                        prevR = t->vertsBuf[((t->count - 1) % 8) * 2 + 1];
                        pt[1].x = (posBuf[0] - sideBuf[0]) * 256.0f - (f32)prevL.x;
                        pt[1].y = (posBuf[1] - sideBuf[1]) * 256.0f - (f32)prevL.y;
                        pt[1].z = (posBuf[2] - sideBuf[2]) * 256.0f - (f32)prevL.z;
                        pt[2].x = (posBuf[0] + sideBuf[0]) * 256.0f - (f32)prevR.x;
                        pt[2].y = (posBuf[1] + sideBuf[1]) * 256.0f - (f32)prevR.y;
                        pt[2].z = (posBuf[2] + sideBuf[2]) * 256.0f - (f32)prevR.z;
                        fade = 1.0f;
                        while (t->step - fade > 0.0f) {
                            f32 frac = fade / t->step;
                            vp = &t->vertsBuf[(t->count & 7) * 2];
                            vp[0].x = (s16)(s32)((f32)prevL.x + pt[1].x * frac);
                            vp[0].y = (s16)(s32)((f32)prevL.y + pt[1].y * frac);
                            vp[0].z = (s16)(s32)((f32)prevL.z + pt[1].z * frac);
                            vp[1].x = (s16)(s32)((f32)prevR.x + pt[2].x * frac);
                            vp[1].y = (s16)(s32)((f32)prevR.y + pt[2].y * frac);
                            vp[1].z = (s16)(s32)((f32)prevR.z + pt[2].z * frac);
                            fade += 1.0f;
                            t->count++;
                        }
                        t->step -= fade - 1.0f;
                    }
                    if (t->step > 0.0f) {
                        vp = &t->vertsBuf[(t->count & 7) * 2];
                        vp[0].x = (s16)(s32)((posBuf[0] - sideBuf[0]) * 256.0f);
                        vp[0].y = (s16)(s32)((posBuf[1] - sideBuf[1]) * 256.0f);
                        vp[0].z = (s16)(s32)((posBuf[2] - sideBuf[2]) * 256.0f);
                        vp[1].x = (s16)(s32)((posBuf[0] + sideBuf[0]) * 256.0f);
                        vp[1].y = (s16)(s32)((posBuf[1] + sideBuf[1]) * 256.0f);
                        vp[1].z = (s16)(s32)((posBuf[2] + sideBuf[2]) * 256.0f);
                    }
                    t->dirty = 0;
                }
            }
        }
        if (t->count >= 2 || (t->count != 0 && t->step > 0.0f)) {
            u16 nPairs;

            if (t->step > 0.0f) {
                s32 cnt = t->count;
                i = cnt;
                if (i > t->maxSegs + 1) {
                    i = t->maxSegs + 1;
                }
                idx = cnt - i;
                vp = &t->vertsBuf[(cnt & 7) * 2];
                nPairs = cnt;
                if (nPairs > 8) {
                    nPairs = 8;
                }
            } else {
                s32 last = t->count - 1;
                i = last;
                if (i > t->maxSegs) {
                    i = t->maxSegs;
                }
                idx = last - i;
                vp = &t->vertsBuf[(last % 8) * 2];
                nPairs = t->count;
                if (nPairs > 7) {
                    nPairs = 7;
                }
            }
            idx %= 8;
            posBuf[0] = (f32)(t->vertsBuf[idx * 2].x - vp->x) * 0.001953125f;
            posBuf[1] = (f32)(t->vertsBuf[idx * 2].y - vp->y) * 0.001953125f;
            posBuf[2] = (f32)(t->vertsBuf[idx * 2].z - vp->z) * 0.001953125f;
            sideBuf[0] = (f32)vp->x * 0.00390625f + t->origin.x + posBuf[0];
            sideBuf[1] = (f32)vp->y * 0.00390625f + t->origin.y + posBuf[1];
            sideBuf[2] = (f32)vp->z * 0.00390625f + t->origin.z + posBuf[2];
            if (frustum_sphere_test(F5_PTR_GET(args->view, HalView), NULL, (Vec3f *)sideBuf, sqrtf(posBuf[0] * posBuf[0] + posBuf[1] * posBuf[1] + posBuf[2] * posBuf[2]), NULL)) {
                u16 du = 0x1000 / i;
                Color4 *ramp = F5_PTR_GET(t->colorRamp, Color4);
                TrailPoly *poly = t->polys;

                t->prims.count = i;
                t->obj.numVerts = (nPairs + 1) * 2;
                nPairs = 0x1000;
                if (i > 0) {
                    do {
                        poly->idx[0] = idx * 2;
                        poly->idx[1] = idx * 2 + 1;
                        idx = (idx + 1) % 8;
                        poly->idx[3] = idx * 2;
                        poly->idx[2] = idx * 2 + 1;
                        poly->uv[3] = nPairs;
                        poly->uv[1] = nPairs;
                        nPairs -= du;
                        poly->uv[7] = nPairs;
                        poly->uv[5] = nPairs;
                        if (ramp != NULL) {
                            poly->rgba[0].r = poly->rgba[1].r = ramp->r;
                            poly->rgba[0].g = poly->rgba[1].g = ramp->g;
                            poly->rgba[0].b = poly->rgba[1].b = ramp->b;
                            ramp++;
                            poly->rgba[2].r = poly->rgba[3].r = ramp->r;
                            poly->rgba[2].g = poly->rgba[3].g = ramp->g;
                            poly->rgba[2].b = poly->rgba[3].b = ramp->b;
                        }
                        i--;
                        poly++;
                    } while (i > 0);
                }
                {
                    s32 playerId = Player_GetObjId(0);
                    if ((t->ownerHandle != 0xFFFF ? (s32)Ref_GetId(t->ownerHandle) == playerId : (s32)t->ownerId == playerId)) {
                        if ((g_PlayerStatusFlags & 0x100) || F5_PTR_GET(g_ViewCamera, ViewCamera)->cam.mode == 3) {
                            return 1;
                        }
                    }
                    {
                        ModelNode *head = F5_PTR_GET(F5_PTR_GET(args->view, HalView)->root, ModelNode);
                        F5_PTR_SET(t->node.next, ModelNode, head);
                        if (head != NULL) {
                            F5_PTR_SET(head->prev, ModelNode, &t->node);
                        }
                        F5_PTR_SET(F5_PTR_GET(args->view, HalView)->root, ModelNode, &t->node);
                        F5_PTR_SET(t->node.prev, ModelNode, NULL);
                    }
                }
            }
        }
        return 1;
    }
    }
    return 1;
}

s32 Sfx_AttachGlow(SfxGlow *node, void *inst, void *locatorName, s32 glowType, s32 subIdx, s32 phaseSeed) {
    s32 hardpointIdx;
    s32 count;
    f32 val;

    count = hob_inst_get_hardpoint_count(inst, locatorName, &hardpointIdx);
    if (count > 0) {
        if ((count >= 2 || (glowType & 0x80)) && subIdx < 0) {
            if (node->type == 0xFF) {
                node->type = 0x80;
                node->count = 0;
                F5_PTR_SET(node->u.more, SfxGlow, (SfxGlow *)heap_alloc(0x2A0, 0));
            }
            hardpointIdx = 0;
            while (node->count < 12 && hardpointIdx < count) {
                F5_PTR_GET(node->u.more, SfxGlow)[node->count].type = 0xFF;
                Sfx_AttachGlow(&F5_PTR_GET(node->u.more, SfxGlow)[node->count], inst, locatorName, glowType & ~0x80, hardpointIdx, phaseSeed);
                hardpointIdx++;
                node->count++;
            }
            return 1;
        }

        if (node->type != 0xFF && (node->type & 0x80)) {
            if (node->count >= 12) {
                return 0;
            }
            node->count++;
            node = &F5_PTR_GET(node->u.more, SfxGlow)[node->count - 1];
        }

        node->type = glowType;
        node->animPhase = 0;
        node->animCounter = phaseSeed;
        node->count = (u8)hardpointIdx;
        if (subIdx >= 0) {
            node->sub = (u8)subIdx;
        } else {
            node->sub = 0;
        }

        node->u.spr.flags = 0x301;
        node->frameSlot = 0;
        node->u.spr.pivotX = node->u.spr.pivotY = 0;
        node->u.spr.angle = 45.0f;

        val = k_sfx_glow_sizes[glowType & 0x1F];
        if (val <= 0.5f) {
            node->u.spr.width = node->u.spr.height = val * ((g_GameInfoFlags & 1) ? 1.1f : 1.3f);
        } else {
            node->u.spr.width = node->u.spr.height = val;
        }
        node->u.spr.rgba = k_sfx_glow_colors[glowType & 0x1F];
        node->u.spr.material = F5_PTR_GET(g_ParticleSprites, u16)[0x24 / 2];
    } else {
        node->type = 0xFF;
    }

    return 0;
}

#define SFX_GLOW_FLAGS(inst) (F5_PTR_GET(F5_PTR_GET((inst)->def, ModelDef)->root, GlowModelMeta)->glowFlags)

s32 Sfx_AttachCraftGlows(u8 *glowRoot, ModelInst *inst) {
    s32 glowFlags;
    s32 phaseSeed;
    s32 randVal;
    s32 attached;

    attached = 0;
    randVal = Rand_Next();
    *glowRoot = 0xFF;
    glowFlags = SFX_GLOW_FLAGS(inst);
    phaseSeed = randVal & 0x7FF;
    if (glowFlags & 0xFFFFF) {
        if (glowFlags & 1) {
            attached = Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x200) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0xB, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x20) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 5, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x4000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0xF, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 2) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 3, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x400) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 0xC, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 4) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0x81, -1, phaseSeed) & 0xFF;
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 0x81, -1, phaseSeed) & 0xFF;
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwc", 0x81, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 8) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 4, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x10) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 6, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x40) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 7, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x80) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 0, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x100) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0x8A, -1, phaseSeed) & 0xFF;
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 0xC9, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x800) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0xC, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x1000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0xD, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x2000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0xE, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x8000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0x50, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x10000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 2, -1, phaseSeed) & 0xFF;
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0xC, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x20000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0x11, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x40000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwa", 0x12, -1, phaseSeed) & 0xFF;
        }
        if (SFX_GLOW_FLAGS(inst) & 0x80000) {
            attached |= Sfx_AttachGlow((SfxGlow *)glowRoot, inst, "glwb", 0x12, -1, phaseSeed) & 0xFF;
        }
        return attached > 0;
    }
    return 0;
}

#undef SFX_GLOW_FLAGS

void model_flares_submit(SfxGlow *glow, ModelInst *inst, DrawMsgArgs *draw) {
    ObjFrame local;
    ObjFrame *fr;
    Vec3f nrm;
    Vec3f d;
    s32 idx = glow->count;
    f32 a;
    f32 s;

    if (glow->type & 0x80) {
        for (idx = 0; idx < glow->count; idx++) {
            model_flares_submit(&F5_PTR_GET(glow->u.more, SfxGlow)[idx], inst, draw);
        }
        return;
    }

    if (glow->frameSlot > 0) {
        fr = &F5_PTR_GET(g_glowFrames, ObjFrame)[glow->frameSlot];
    } else if ((inst->flags & 0x20) && g_glowFreeCount > 0) {
        glow->frameSlot = F5_PTR_GET(g_glowFreeList, u8)[--g_glowFreeCount];
        fr = &F5_PTR_GET(g_glowFrames, ObjFrame)[glow->frameSlot];
        hob_inst_get_hardpoint_indexed(inst, NULL, glow->sub, &idx, fr, NULL, 0);
    } else {
        fr = &local;
        hob_inst_get_hardpoint_indexed(inst, NULL, glow->sub, &idx, fr, NULL, 0);
    }

    d.x = fr->pos.x - draw->camPos.x;
    d.y = fr->pos.y - draw->camPos.y;
    d.z = fr->pos.z - draw->camPos.z;
    hal_VecNormalizeTo(&nrm, &d);

    a = -(fr->fwd.x * nrm.x + fr->fwd.y * nrm.y + fr->fwd.z * nrm.z);
    if (!(glow->type & 0x40)) {
        a = a + 0.6f;
    } else {
        a = a + 0.95f;
    }
    if (a < 0.0f) {
        a = 0.0f;
    } else if (a > 1.0f) {
        a = 1.0f;
    }

    switch (glow->animPhase) {
    case GLOW_PHASE_ON:
        break;
    case GLOW_PHASE_FADE_OUT:
        a = (f32)(0x100 - glow->animCounter) * 0.00390625f * a;
        break;
    case GLOW_PHASE_OFF:
        a = 0.0f;
        break;
    case GLOW_PHASE_FADE_IN:
        a = (f32)glow->animCounter * 0.00390625f * a;
        break;
    }

    glow->u.spr.rgba.a = (u8)(u32)((f32)k_sfx_glow_colors[glow->type & 0x1F].a * a);
    if (glow->u.spr.rgba.a < 4) {
        return;
    }

    a = nrm.x * draw->camFwd.x + nrm.y * draw->camFwd.y + nrm.z * draw->camFwd.z;
    glow->u.spr.angle = a * 180.0f;
    s = k_sfx_glow_normal_offsets[glow->type & 0x1F];
    glow->u.spr.pos[0] = (s16)(s32)((d.x - nrm.x * s) * 256.0f);
    glow->u.spr.pos[1] = (s16)(s32)((d.y - nrm.y * s) * 256.0f);
    glow->u.spr.pos[2] = (s16)(s32)((d.z - nrm.z * s) * 256.0f);

    F5_PTR_SET(glow->u.spr.next, SprPrim, F5_PTR_GET(F5_PTR_GET(draw->overlay, HalObject)->prims, SprPrim));
    if (F5_PTR_GET(glow->u.spr.next, SprPrim) != NULL) {
        F5_PTR_SET(F5_PTR_GET(glow->u.spr.next, SprPrim)->prev, SprPrim, &glow->u.spr);
    }
    F5_PTR_SET(glow->u.spr.prev, SprPrim, NULL);
    F5_PTR_SET(F5_PTR_GET(draw->overlay, HalObject)->prims, SprPrim, &glow->u.spr);
}
