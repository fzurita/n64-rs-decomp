/* Merged Pure-C TU: main/engine/game/craft_shadow (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    u8 pad00[0x2E];
    u16 flags;
} ShadowTexInfo;
typedef struct {
    s32 size;
    ShadowTexInfo tex;
} ShadowTexEntry;
typedef struct {
    F5_PTR_CELL(void) view;
    F5_PTR_CELL(void) drawList0;
    F5_PTR_CELL(void) drawList1;
} ShadowDrawMsg;
typedef struct {
    s16 flags;
    u8 pad_2[0x12];
    u8 name[0x14];
} HalMaterialTmpl;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ShadowFrame;
typedef struct {
    u8 pad00[0x10];
    f32 x;
    f32 y;
    f32 z;
} SunLight;
typedef struct {
    u8 pad00[0x4C];
    Vec3f pos;
} CamView;
typedef struct {
    u32 flags;
    u32 offsets;
    u32 mat;
    u16 vtx[4];
    u16 uv[4][2];
    u8 rgba[4];
} ShadowPoly;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(ShadowPoly) polys;
    u32 count;
} ShadowPrims;
typedef struct HalNode HalNode;
struct HalNode {
    F5_PTR_CELL(HalNode) next;
    F5_PTR_CELL(HalNode) prev;
};
typedef struct {
    f32 offsSide;
    f32 offsFwd;
    f32 halfWidth;
    f32 halfLength;
    union {
        f32 f;
        s32 i;
    } heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
    s16 losTimer;
    s16 alpha;
    HalNode node;
    F5_PTR_CELL(void) nodeParent;
    F5_PTR_CELL(void) nodeChildren;
    F5_PTR_CELL(void) nodeObjects;
    u32 nodeFlags;
    u8 pad38[0x04];
    u8 localMtx[0x24];
    Vec3f localT;
    F5_PTR_CELL(void) objPrev;
    F5_PTR_CELL(void) objNext;
    F5_PTR_CELL(void) objSource;
    u32 objFlags;
    u32 objFogDist;
    u32 objNumVerts;
    u32 objNumNormals;
    F5_PTR_CELL(void) objLights;
    F5_PTR_CELL(void) objPrims;
    F5_PTR_CELL(void) objVerts;
    F5_PTR_CELL(void) objNormals;
    u8 pad98[0x30];
    ShadowPrims prims;
    ShadowPoly quads[4];
    Vec3f verts[9];
} Shadow;
typedef struct {
    Vec3f pos;
    F5_PTR_CELL(Shadow) shadow;
    f32 fade;
} ShadowObjVars;
typedef struct {
    u8 pad_0[4];
    F5_PTR_CELL(ShadowObjVars) vars;
    u8 pad_8[0xe];
    u16 id;
} ShadowGameObj;
typedef struct {
    F5_PTR_CELL(ShadowFrame) frame;
    f32 halfWidth;
    f32 halfLength;
    u16 type;
} ShadowObjParams;
typedef struct {
    f32 x;
    f32 z;
    f32 halfWidth;
    f32 halfLength;
    u16 type;
} ShadowDecalParams;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    f32 pad[3];
} ShadowDecalFrame;
typedef struct {
    u16 id;
} ObjListRef;
typedef struct {
    F5_PTR_CELL(ShadowFrame) frame;
    f32 halfWidth;
    f32 halfLength;
    s16 type;
} ShadowSpawnMsg;

extern s32 g_HeightCache;
extern u8 k_shadow_quad_template[];
extern F5_PTR_CELL(SunLight) g_WorldSun;
extern s32 g_RenderFrameCount;
extern F5_PTR_CELL(CamView) g_ViewCamera;
extern u16 g_shadow_raycast_frame_cnt;
extern s32 g_shadow_raycast_last_frame;
extern ObjListRef g_ObjListDrawOnly;
extern ObjListRef g_ObjListMisc;
extern u16 g_shadow_tex_ids[14];

extern u8 *asset_load_file(char *);
extern void tex_hdr_relocate(void *, void *);
extern u16 hal_MaterialCreateAuto(HalMaterialTmpl *, void *, s32);
extern void heap_free(void *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern void *heap_alloc(s32, s32);
extern s32 node_pending_pair_clear(void *);
extern void c_memcpy(void *, void *, s32);
extern s32 Rand_Next(void);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern s32 World_LineOfSight(Vec3f *, Vec3f *, void *, void *);
extern void actor_destroy(u16);
extern s32 level_obj_in_despawn_range(ShadowObjVars *);
extern u16 actor_create(void *, void *, s32, s32);

extern u16 actor_list_add(u16, void *);

void Shadow_LoadMaterial(s32 shadowType) {
    HalMaterialTmpl matTmpl;
    ShadowTexEntry *buf;
    ShadowTexEntry *p;
    s32 i;
    if (g_shadow_tex_ids[shadowType] == 0xFFFF) {
        buf = (ShadowTexEntry *)asset_load_file("pl_crafts/shadows_TM");
        while (1) {
            p = buf;
            for (i = 0; i < shadowType; i++) {
                p = F5_PTR(ShadowTexEntry, ((s32)F5_PTR_ADDR((u8 *)p + p->size) + 7) & ~3);
            }
            tex_hdr_relocate(&p->tex, &p->tex);
            p->tex.flags |= 0x2000;
            matTmpl.flags = 1;
            matTmpl.name[0] = 0;
            g_shadow_tex_ids[shadowType] = hal_MaterialCreateAuto(&matTmpl, &p->tex, 1);
            if (g_shadow_tex_ids[9] == 0xFFFF) {
                shadowType = 9;
                continue;
            }
            if (g_shadow_tex_ids[10] == 0xFFFF) {
                shadowType = 10;
                continue;
            }
            if (g_shadow_tex_ids[11] == 0xFFFF) {
                shadowType = 11;
                continue;
            }
            if (g_shadow_tex_ids[12] == 0xFFFF) {
                shadowType = 12;
                continue;
            }
            break;
        }
        heap_free(buf);
    }
}

void shadow_project_grid_verts(Vec3f *center, Shadow *sh, ShadowFrame *frame, f32 uScale, f32 vScale) {
    f32 side[3];
    f32 hw = sh->halfWidth;
    f32 hl = sh->halfLength;
    Vec3f *v = sh->verts;

    if (frame->up.y >= 0.0f) {
        side[0] = (frame->up.y * frame->fwd.z - frame->up.z * frame->fwd.y) * hw;
        side[1] = (frame->up.z * frame->fwd.x - frame->up.x * frame->fwd.z) * hw;
        side[2] = (frame->up.x * frame->fwd.y - frame->up.y * frame->fwd.x) * hw;
    } else {
        side[0] = -(frame->up.y * frame->fwd.z - frame->up.z * frame->fwd.y) * hw;
        side[1] = -(frame->up.z * frame->fwd.x - frame->up.x * frame->fwd.z) * hw;
        side[2] = -(frame->up.x * frame->fwd.y - frame->up.y * frame->fwd.x) * hw;
    }

    v[0].x = frame->fwd.x * hl - side[0];
    v[0].z = frame->fwd.z * hl - side[2];
    v[2].x = frame->fwd.x * hl + side[0];
    v[2].z = frame->fwd.z * hl + side[2];
    v[6].x = -frame->fwd.x * hl - side[0];
    v[6].z = -frame->fwd.z * hl - side[2];
    v[8].x = -frame->fwd.x * hl + side[0];
    v[8].z = -frame->fwd.z * hl + side[2];

    v[0].y = World_GetHeight(center->x + v[0].x, center->z + v[0].z, &g_HeightCache, NULL) - center->y;
    v[2].y = World_GetHeight(center->x + v[2].x, center->z + v[2].z, &g_HeightCache, NULL) - center->y;
    v[6].y = World_GetHeight(center->x + v[6].x, center->z + v[6].z, &g_HeightCache, NULL) - center->y;
    v[8].y = World_GetHeight(center->x + v[8].x, center->z + v[8].z, &g_HeightCache, NULL) - center->y;

    v[1].x = v[0].x + (v[2].x - v[0].x) * 0.5f;
    v[1].z = v[0].z + (v[2].z - v[0].z) * 0.5f;
    v[3].x = v[0].x + (v[6].x - v[0].x) * 0.5f;
    v[3].z = v[0].z + (v[6].z - v[0].z) * 0.5f;
    v[4].x = v[0].x + (v[8].x - v[0].x) * 0.5f;
    v[4].z = v[0].z + (v[8].z - v[0].z) * 0.5f;
    v[5].x = v[8].x + (v[2].x - v[8].x) * 0.5f;
    v[5].z = v[8].z + (v[2].z - v[8].z) * 0.5f;
    v[7].x = v[8].x + (v[6].x - v[8].x) * 0.5f;
    v[7].z = v[8].z + (v[6].z - v[8].z) * 0.5f;

    v[1].y = World_GetHeight(center->x + v[1].x, center->z + v[1].z, &g_HeightCache, NULL) - center->y;
    v[3].y = World_GetHeight(center->x + v[3].x, center->z + v[3].z, &g_HeightCache, NULL) - center->y;
    v[4].y = World_GetHeight(center->x + v[4].x, center->z + v[4].z, &g_HeightCache, NULL) - center->y;
    v[5].y = World_GetHeight(center->x + v[5].x, center->z + v[5].z, &g_HeightCache, NULL) - center->y;
    v[7].y = World_GetHeight(center->x + v[7].x, center->z + v[7].z, &g_HeightCache, NULL) - center->y;
}

Shadow *shadow_mesh_alloc(f32 halfWidth, f32 halfLength, s32 shadowType) {
    Shadow *obj = (Shadow *)heap_alloc(0x1e4, 0);
    u16 mat;

    shadowType &= 0xF;
    Shadow_LoadMaterial(shadowType);
    mat = g_shadow_tex_ids[shadowType];

    F5_PTR_SET(obj->node.next, HalNode, F5_PTR_SET(obj->node.prev, HalNode, F5_PTR_SET(obj->nodeParent, void, F5_PTR_SET(obj->nodeChildren, void, NULL))));
    F5_PTR_SET(obj->nodeObjects, void, &obj->objPrev);
    obj->nodeFlags = 0;

    F5_PTR_SET(obj->objPrev, void, F5_PTR_SET(obj->objNext, void, NULL));
    F5_PTR_SET(obj->objSource, void, NULL);
    obj->objFlags = 0x02960001;
    obj->objFogDist = F5_PTR_ADDR(F5_PTR_SET(obj->objLights, void, NULL));
    obj->objNumVerts = 9;
    obj->objNumNormals = 0;
    F5_PTR_SET(obj->objPrims, void, &obj->prims);
    F5_PTR_SET(obj->objVerts, void, &obj->verts[0]);
    F5_PTR_SET(obj->objNormals, void, NULL);
    node_pending_pair_clear(&obj->objPrev);

    F5_PTR_SET(obj->prims.prev, void, F5_PTR_SET(obj->prims.next, void, NULL));
    F5_PTR_SET(obj->prims.polys, ShadowPoly, &obj->quads[0]);
    obj->prims.count = 4;
    c_memcpy(&obj->quads[0], k_shadow_quad_template, 0xA0);

    obj->quads[0].mat = obj->quads[1].mat = obj->quads[2].mat = obj->quads[3].mat = (u32)mat << 16;

    if (mat == g_shadow_tex_ids[5] || mat == g_shadow_tex_ids[12]) {
        obj->quads[0].uv[2][0] = obj->quads[0].uv[3][0] =
        obj->quads[1].uv[0][0] = obj->quads[1].uv[1][0] =
        obj->quads[2].uv[2][0] = obj->quads[2].uv[3][0] =
        obj->quads[3].uv[0][0] = obj->quads[3].uv[1][0] = 0x800;
        obj->quads[1].uv[2][0] = obj->quads[1].uv[3][0] =
        obj->quads[3].uv[2][0] = obj->quads[3].uv[3][0] = 0x1000;
    }

    obj->halfWidth = halfWidth;
    obj->halfLength = halfLength;
    obj->losTimer = 0;
    obj->alpha = 0xFF;
    obj->offsSide = obj->offsFwd = 0.0f;
    obj->fadeHeight = 2.0f;
    obj->maxAlpha = 1.0f;
    obj->heightShift.f = 0.5f;
    return obj;
}

static inline void set_prims_alpha(ShadowPrims *prims, u8 a) {
    u32 i;
    ShadowPoly *p = F5_PTR_GET(prims->polys, ShadowPoly);
    for (i = 0; i < prims->count; ) {
        p->rgba[3] = a;
        p++;
        i++;
    }
}

void shadow_mesh_submit(HalNode **renderList, void *view, ShadowFrame *frame, Shadow *sh) {
    Vec3f pos;
    Vec3f delta;
    f32 t;
    f32 scale;
    f32 af;
    s32 a;

    if (frame != NULL) {
        pos.x = frame->pos.x + frame->fwd.x * sh->offsFwd + (frame->up.y * frame->fwd.z - frame->up.z * frame->fwd.y) * sh->offsSide;
        pos.z = frame->pos.z + frame->fwd.z * sh->offsFwd + (frame->up.x * frame->fwd.y - frame->up.y * frame->fwd.x) * sh->offsSide;
        pos.y = World_GetHeight(pos.x, pos.z, &g_HeightCache, NULL);
        t = (pos.y - frame->pos.y) * sh->heightShift.f;
        pos.x += F5_PTR_GET(g_WorldSun, SunLight)->x * t;
        pos.z += F5_PTR_GET(g_WorldSun, SunLight)->z * t;
        pos.y = World_GetHeight(pos.x, pos.z, &g_HeightCache, NULL);
    } else {
        pos.x = sh->localT.x;
        pos.y = sh->localT.y;
        pos.z = sh->localT.z;
    }
    if (renderList != NULL && !frustum_sphere_test(view, NULL, &pos, 1.0f, NULL)) {
        return;
    }
    if (--sh->losTimer <= 0) {
        if (g_shadow_raycast_last_frame != g_RenderFrameCount) {
            g_shadow_raycast_last_frame = g_RenderFrameCount;
            g_shadow_raycast_frame_cnt = 0;
        }
        if (g_shadow_raycast_frame_cnt < 3U) {
            g_shadow_raycast_frame_cnt++;
            delta.x = F5_PTR_GET(g_ViewCamera, CamView)->pos.x - pos.x;
            delta.y = F5_PTR_GET(g_ViewCamera, CamView)->pos.y - pos.y;
            delta.z = F5_PTR_GET(g_ViewCamera, CamView)->pos.z - pos.z;
            if (World_LineOfSight(&pos, &delta, &g_HeightCache, NULL) != 0) {
                s16 a = sh->alpha;
                sh->alpha = -(a < 0 ? -a : a);
            } else if (sh->alpha <= 0) {
                sh->alpha = (sh->alpha == 0) ? 1 : -sh->alpha;
            }
            sh->losTimer = (Rand_Next() & 7) + 4;
        } else {
            sh->losTimer = Rand_Next() & 7;
        }
    }
    if (sh->alpha == 0) {
        return;
    }
    if (sh->alpha < 0) {
        sh->alpha += 0x20;
        if (sh->alpha >= 0) {
            sh->alpha = 0;
        }
    } else {
        sh->alpha += 0x20;
        if (sh->alpha > 0xFF) {
            sh->alpha = 0xFF;
        }
    }
    if (frame == NULL) {
        scale = sh->maxAlpha;
        a = sh->alpha;
        if (a < 0) a = -a;
        af = (f32)a;
        set_prims_alpha(&sh->prims, (u8)(u32)(scale * af));
    } else {
        t = 1.0f - (pos.y - frame->pos.y) / sh->fadeHeight;
        if (t < 0.0f) {
            return;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        {
            f32 scale2, af2, prod;
            do { scale2 = t * sh->maxAlpha; } while (0);
            a = sh->alpha;
            if (a < 0) a = -a;
            af2 = (f32)a;
            prod = scale2 * af2;
            if ((F5_PTR_ADDR(sh) << 1) & 1U) { sh->offsSide = af2; }
            set_prims_alpha(&sh->prims, (u8)(u32)prod);
        }
        shadow_project_grid_verts(&pos, sh, frame, 0.5f, 0.5f);
        cast_walk_rec_init_triple(sh->localMtx, pos.x, pos.y, pos.z);
    }
    if (renderList != NULL) {
        F5_PTR_SET(sh->node.next, HalNode, *renderList);
        if (F5_PTR_GET(sh->node.next, HalNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(sh->node.next, HalNode)->prev, HalNode, &sh->node);
        }
        *renderList = &sh->node;
        F5_PTR_SET(sh->node.prev, HalNode, NULL);
    }
}

s32 actor_static_decal_handler(ShadowGameObj *obj, u16 msg, void *param) {

    ShadowObjVars *state = F5_PTR_GET(obj->vars, ShadowObjVars);
    Shadow *res;
    switch (msg) {
    case MSG_CREATE: {
        ShadowObjParams *in = (ShadowObjParams *)param;
        res = shadow_mesh_alloc(in->halfWidth, in->halfLength, in->type);
        F5_PTR_SET(state->shadow, Shadow, res);
        if (res == NULL) {
            actor_destroy(obj->id);
            return 1;
        }
        res->heightShift.i = 0;
        res->fadeHeight = 100.0f;
        shadow_mesh_submit(0, 0, F5_PTR_GET(in->frame, ShadowFrame), res);
        res->objFlags = (res->objFlags & 0xF1FFFFFF) | 0x08000000;
        state->pos.x = res->localT.x;
        state->pos.y = res->localT.y;
        state->pos.z = res->localT.z;
        actor_list_add(g_ObjListDrawOnly.id, obj);
        return 1;
    }
    case MSG_DESTROY:
        heap_free(F5_PTR_GET(state->shadow, Shadow));
        return 1;
    case MSG_DRAW: {
        ShadowDrawMsg *draw = (ShadowDrawMsg *)param;
        if (level_obj_in_despawn_range(state) == 0) {
            actor_destroy(obj->id);
            return 1;
        }
        shadow_mesh_submit(F5_PTR_GET(draw->drawList1, void), F5_PTR_GET(draw->view, void), 0, F5_PTR_GET(state->shadow, Shadow));
        break;
    }
    }
    return 1;
}

s32 actor_scorch_decal_handler(ShadowGameObj *obj, u16 msg, void *param) {

    ShadowDecalFrame decalFrame;
    ShadowObjVars *state = F5_PTR_GET(obj->vars, ShadowObjVars);
    Shadow *res;
    switch (msg) {
    case MSG_CREATE: {
        ShadowDecalParams *in = (ShadowDecalParams *)param;
        state->fade = 1.0f;
        res = shadow_mesh_alloc(in->halfWidth, in->halfLength, in->type);
        F5_PTR_SET(state->shadow, Shadow, res);
        if (res == NULL) {
            actor_destroy(obj->id);
            return 1;
        }
        res->maxAlpha = state->fade;
        res->fadeHeight = 100.0f;
        res->heightShift.i = 0;
        decalFrame.pos.x = in->x;
        decalFrame.pos.y = 0.0f;
        decalFrame.pos.z = in->z;
        decalFrame.fwd.x = 0.0f;
        decalFrame.fwd.y = 0.0f;
        decalFrame.fwd.z = 1.0f;
        decalFrame.up.x = 0.0f;
        decalFrame.up.y = 1.0f;
        decalFrame.up.z = 0.0f;
        shadow_mesh_submit(0, 0, (ShadowFrame *)&decalFrame, res);
        res->objFlags = (res->objFlags & 0xF1FFFFFF) | 0x08000000;
        state->pos.x = res->localT.x;
        state->pos.y = res->localT.y;
        state->pos.z = res->localT.z;
        actor_list_add(g_ObjListMisc.id, obj);
        return 1;
    }
    case MSG_DESTROY:
        heap_free(F5_PTR_GET(state->shadow, Shadow));
        return 1;
    case MSG_UPDATE:
        state->fade -= *(f32 *)param * 0.5f;
        if (state->fade <= 0.0f) {
            actor_destroy(obj->id);
            return 1;
        }
        F5_PTR_GET(state->shadow, Shadow)->maxAlpha = state->fade;
        break;
    case MSG_DRAW: {
        ShadowDrawMsg *draw = (ShadowDrawMsg *)param;
        shadow_mesh_submit(F5_PTR_GET(draw->drawList1, void), F5_PTR_GET(draw->view, void), 0, F5_PTR_GET(state->shadow, Shadow));
        break;
    }
    }
    return 1;
}

void shadow_tex_table_init(void) {
    s32 i;
    u16 v = 0xFFFF;
    for (i = 13; i >= 0; i--) {
        g_shadow_tex_ids[i] = v;
    }
}

void shadow_spawn_static_decal(ShadowFrame *frame, f32 halfWidth, f32 halfLength, s16 type) {
    ShadowSpawnMsg spawnMsg;
    F5_PTR_SET(spawnMsg.frame, ShadowFrame, frame);
    spawnMsg.halfWidth = halfWidth;
    spawnMsg.halfLength = halfLength;
    spawnMsg.type = type;
    actor_create(&actor_static_decal_handler, &spawnMsg, 1, 0xA);
}
