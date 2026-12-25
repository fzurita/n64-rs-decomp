/* Merged Pure-C TU: main/engine/game/craft_shadow (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x2E];
    u16 flags;
} ShadowTexInfo;
typedef struct {
    s32 size;
    ShadowTexInfo tex;
} ShadowTexEntry;
typedef struct {
    void *view;
    void *drawList0;
    void *drawList1;
} ShadowDrawMsg;
typedef struct {
    s16 f_0x0;
    u8 pad_2[0x12];
    u8 f_0x14;
    u8 pad_15[0x13];
} UnkSp10;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    u8 pad00[0x08];
    f32 halfWidth;
    f32 halfLength;
    u8 pad10[0x168];
    Vec3 verts[9];
} Shadow;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ShadowFrame;
typedef struct {
    u32 f_0x00;
    u32 f_0x04;
    u32 mat;
    u32 pad_0x0c[2];
    u16 f_0x14;
    u16 pad_0x16;
    u16 f_0x18;
    u16 pad_0x1a;
    u16 f_0x1c;
    u16 pad_0x1e;
    u16 f_0x20;
    u16 pad_0x22;
    u16 pad_0x24;
    u16 pad_0x26;
} Quad28;
typedef struct {
    f32 f_0x00;
    f32 f_0x04;
    f32 f_0x08;
    f32 f_0x0c;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    s16 f_0x1c;
    s16 f_0x1e;
    u32 f_0x20;
    u32 f_0x24;
    u32 f_0x28;
    u32 f_0x2c;
    void *f_0x30;
    u32 f_0x34;
    u8 pad_0x38[0x34];
    u32 f_0x6c;
    u32 f_0x70;
    u32 f_0x74;
    u32 f_0x78;
    u32 f_0x7c;
    u32 f_0x80;
    u32 f_0x84;
    u32 f_0x88;
    void *f_0x8c;
    void *f_0x90;
    u32 f_0x94;
    u8 pad_0x98[0x30];
    u32 f_0xc8;
    u32 f_0xcc;
    void *f_0xd0;
    u32 f_0xd4;
    Quad28 quads[4];
    u8 f_0x178[0x6c];
} Unk60798;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ShadowFrame_u3;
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
    u8 pad00[0x27];
    u8 alpha;
} ShadowPrim;
typedef struct {
    u8 pad00[0x08];
    ShadowPrim *arr;
    u32 count;
} ShadowPrims;
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
};
typedef struct {
    f32 offsSide;
    f32 offsFwd;
    u8 pad08[0x08];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
    s16 losTimer;
    s16 alpha;
    HalNode node;
    u8 pad28[0x14];
    u8 localMtx[0x24];
    Vec3f localT;
    u8 pad6C[0x5C];
    ShadowPrims prims;
} Shadow_u3;
typedef struct {
    u8 pad_0[0x10];
    s32 f_0x10;
    f32 f_0x14;
    u8 pad_18[0x48];
    f32 f_0x60;
    f32 f_0x64;
    f32 f_0x68;
    u8 pad_6c[0xc];
    s32 f_0x78;
} Unk60798_u4;
typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    Unk60798_u4 *f_0xc;
} UnkState;
typedef struct {
    u8 pad_0[4];
    UnkState *state;
    u8 pad_8[0xe];
    u16 f_0x16;
} UnkObj;
typedef struct {
    s32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    u16 f_0xc;
} UnkMsg;
typedef struct { u16 f_0x0; } UnkA164;
typedef struct {
    u8 pad_0[0x10];
    s32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    u8 pad_1c[0x44];
    f32 f_0x60;
    f32 f_0x64;
    f32 f_0x68;
    u8 pad_6c[0xc];
    s32 f_0x78;
} Unk60798_u5;
typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    Unk60798_u5 *f_0xc;
    f32 f_0x10;
} UnkState_u5;
typedef struct {
    u8 pad_0[4];
    UnkState_u5 *state;
    u8 pad_8[0xe];
    u16 f_0x16;
} UnkObj_u5;
typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    u16 f_0x10;
} UnkMsg_u5;
typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    f32 pad[3];
} UnkSp10_u5;
typedef struct { u16 f_0x0; } UnkA144;
typedef struct { s32 a; s32 b; s32 c; s16 d; } Msg_80061124;

extern s32 g_HeightCache;
extern u8 k_shadow_quad_template[];
extern SunLight *g_WorldSun;
extern s32 g_RenderFrameCount;
extern CamView *g_ViewCamera;
extern u16 g_shadow_raycast_frame_cnt;
extern s32 g_shadow_raycast_last_frame;
extern UnkA164 g_ObjListDrawOnly;
extern UnkA144 g_ObjListMisc;

extern u8 *asset_load_file(char *);
extern void tex_hdr_relocate(void *, void *);
extern u16 hal_MaterialCreateAuto(UnkSp10 *, void *, s32);
extern void heap_free(void *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern void *heap_alloc(s32, s32);
extern void node_pending_pair_clear(void *);
extern void c_memcpy(void *, void *, s32);
extern s32 Rand_Next(void);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern s32 World_LineOfSight(Vec3f *, Vec3f *, void *, void *);
extern void actor_destroy(u16);
extern s32 level_obj_in_despawn_range(UnkState *);
extern u16 actor_create(void *, void *, s32, s32);

void Shadow_LoadMaterial(s32 arg0) {
    extern u16 g_shadow_tex_ids[];

    UnkSp10 sp10;
    ShadowTexEntry *buf;
    ShadowTexEntry *p;
    s32 i;
    if (g_shadow_tex_ids[arg0] == 0xFFFF) {
        buf = (ShadowTexEntry *)asset_load_file("pl_crafts/shadows_TM");
        while (1) {
            p = buf;
            for (i = 0; i < arg0; i++) {
                p = (ShadowTexEntry *)(((s32)((u8 *)p + p->size) + 7) & ~3);
            }
            tex_hdr_relocate(&p->tex, &p->tex);
            p->tex.flags |= 0x2000;
            sp10.f_0x0 = 1;
            sp10.f_0x14 = 0;
            g_shadow_tex_ids[arg0] = hal_MaterialCreateAuto(&sp10, &p->tex, 1);
            if (g_shadow_tex_ids[9] == 0xFFFF) {
                arg0 = 9;
                continue;
            }
            if (g_shadow_tex_ids[10] == 0xFFFF) {
                arg0 = 10;
                continue;
            }
            if (g_shadow_tex_ids[11] == 0xFFFF) {
                arg0 = 11;
                continue;
            }
            if (g_shadow_tex_ids[12] == 0xFFFF) {
                arg0 = 12;
                continue;
            }
            break;
        }
        heap_free(buf);
    }
}

void shadow_project_grid_verts(Vec3 *center, Shadow *sh, ShadowFrame *frame, f32 arg3, f32 arg4) {
    f32 side[3];
    f32 hw = sh->halfWidth;
    f32 hl = sh->halfLength;
    Vec3 *v = sh->verts;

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

Unk60798 *shadow_mesh_alloc(f32 arg0, f32 arg1, s32 arg2) {
    extern u16 g_shadow_tex_ids[];

    Unk60798 *obj = (Unk60798 *)heap_alloc(0x1e4, 0);
    u16 mat;

    arg2 &= 0xF;
    Shadow_LoadMaterial(arg2);
    mat = g_shadow_tex_ids[arg2];

    obj->f_0x20 = obj->f_0x24 = obj->f_0x28 = obj->f_0x2c = 0;
    obj->f_0x30 = &obj->f_0x6c;
    obj->f_0x34 = 0;

    obj->f_0x6c = obj->f_0x70 = 0;
    obj->f_0x74 = 0;
    obj->f_0x78 = 0x02960001;
    obj->f_0x7c = obj->f_0x88 = 0;
    obj->f_0x80 = 9;
    obj->f_0x84 = 0;
    obj->f_0x8c = &obj->f_0xc8;
    obj->f_0x90 = &obj->f_0x178;
    obj->f_0x94 = 0;
    node_pending_pair_clear(&obj->f_0x6c);

    obj->f_0xc8 = obj->f_0xcc = 0;
    obj->f_0xd0 = &obj->quads[0];
    obj->f_0xd4 = 4;
    c_memcpy(&obj->quads[0], k_shadow_quad_template, 0xA0);

    obj->quads[0].mat = obj->quads[1].mat = obj->quads[2].mat = obj->quads[3].mat = (u32)mat << 16;

    if (mat == g_shadow_tex_ids[5] || mat == g_shadow_tex_ids[12]) {
        obj->quads[0].f_0x1c = obj->quads[0].f_0x20 =
        obj->quads[1].f_0x14 = obj->quads[1].f_0x18 =
        obj->quads[2].f_0x1c = obj->quads[2].f_0x20 =
        obj->quads[3].f_0x14 = obj->quads[3].f_0x18 = 0x800;
        obj->quads[1].f_0x1c = obj->quads[1].f_0x20 =
        obj->quads[3].f_0x1c = obj->quads[3].f_0x20 = 0x1000;
    }

    obj->f_0x08 = arg0;
    obj->f_0x0c = arg1;
    obj->f_0x1c = 0;
    obj->f_0x1e = 0xFF;
    obj->f_0x00 = obj->f_0x04 = 0.0f;
    obj->f_0x14 = 2.0f;
    obj->f_0x18 = 1.0f;
    obj->f_0x10 = 0.5f;
    return obj;
}

static inline void set_prims_alpha(ShadowPrims *prims, u8 a) {
    u32 i;
    ShadowPrim *p = prims->arr;
    for (i = 0; i < prims->count; ) {
        p->alpha = a;
        p++;
        i++;
    }
}

void shadow_mesh_submit(HalNode **renderList, void *view, ShadowFrame_u3 *frame, Shadow_u3 *sh) {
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
        t = (pos.y - frame->pos.y) * sh->heightShift;
        pos.x += g_WorldSun->x * t;
        pos.z += g_WorldSun->z * t;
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
            delta.x = g_ViewCamera->pos.x - pos.x;
            delta.y = g_ViewCamera->pos.y - pos.y;
            delta.z = g_ViewCamera->pos.z - pos.z;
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
            if ((((u32)sh) << 1) & 1U) { sh->offsSide = af2; }
            set_prims_alpha(&sh->prims, (u8)(u32)prod);
        }
        shadow_project_grid_verts(&pos, sh, frame, 0.5f, 0.5f);
        cast_walk_rec_init_triple(sh->localMtx, pos.x, pos.y, pos.z);
    }
    if (renderList != NULL) {
        sh->node.next = *renderList;
        if (sh->node.next != NULL) {
            sh->node.next->prev = &sh->node;
        }
        *renderList = &sh->node;
        sh->node.prev = NULL;
    }
}

s32 actor_static_decal_handler(UnkObj *arg0, u16 arg1, void *arg2) {
    extern void actor_list_add(u16, UnkObj *);

    UnkState *state = arg0->state;
    Unk60798_u4 *res;
    switch (arg1) {
    case 1: {
        UnkMsg *in = (UnkMsg *)arg2;
        res = shadow_mesh_alloc(in->f_0x4, in->f_0x8, in->f_0xc);
        state->f_0xc = res;
        if (res == NULL) {
            actor_destroy(arg0->f_0x16);
            return 1;
        }
        res->f_0x10 = 0;
        res->f_0x14 = 100.0f;
        shadow_mesh_submit(0, 0, in->f_0x0, res);
        res->f_0x78 = (res->f_0x78 & 0xF1FFFFFF) | 0x08000000;
        state->f_0x0 = res->f_0x60;
        state->f_0x4 = res->f_0x64;
        state->f_0x8 = res->f_0x68;
        actor_list_add(g_ObjListDrawOnly.f_0x0, arg0);
        return 1;
    }
    case 2:
        heap_free(state->f_0xc);
        return 1;
    case 4: {
        ShadowDrawMsg *draw = (ShadowDrawMsg *)arg2;
        if (level_obj_in_despawn_range(state) == 0) {
            actor_destroy(arg0->f_0x16);
            return 1;
        }
        shadow_mesh_submit(draw->drawList1, draw->view, 0, state->f_0xc);
        break;
    }
    }
    return 1;
}

s32 actor_scorch_decal_handler(UnkObj_u5 *arg0, u16 arg1, void *arg2) {
    extern void actor_list_add(u16, UnkObj_u5 *);

    UnkSp10_u5 sp10;
    UnkState_u5 *state = arg0->state;
    Unk60798_u5 *res;
    switch (arg1) {
    case 1: {
        UnkMsg_u5 *in = (UnkMsg_u5 *)arg2;
        state->f_0x10 = 1.0f;
        res = shadow_mesh_alloc(in->f_0x8, in->f_0xc, in->f_0x10);
        state->f_0xc = res;
        if (res == NULL) {
            actor_destroy(arg0->f_0x16);
            return 1;
        }
        res->f_0x18 = state->f_0x10;
        res->f_0x14 = 100.0f;
        res->f_0x10 = 0;
        sp10.f_0x0 = in->f_0x0;
        sp10.f_0x4 = 0.0f;
        sp10.f_0x8 = in->f_0x4;
        sp10.f_0xc = 0.0f;
        sp10.f_0x10 = 0.0f;
        sp10.f_0x14 = 1.0f;
        sp10.f_0x18 = 0.0f;
        sp10.f_0x1c = 1.0f;
        sp10.f_0x20 = 0.0f;
        shadow_mesh_submit(0, 0, &sp10, res);
        res->f_0x78 = (res->f_0x78 & 0xF1FFFFFF) | 0x08000000;
        state->f_0x0 = res->f_0x60;
        state->f_0x4 = res->f_0x64;
        state->f_0x8 = res->f_0x68;
        actor_list_add(g_ObjListMisc.f_0x0, arg0);
        return 1;
    }
    case 2:
        heap_free(state->f_0xc);
        return 1;
    case 3:
        state->f_0x10 -= *(f32 *)arg2 * 0.5f;
        if (state->f_0x10 <= 0.0f) {
            actor_destroy(arg0->f_0x16);
            return 1;
        }
        state->f_0xc->f_0x18 = state->f_0x10;
        break;
    case 4: {
        ShadowDrawMsg *draw = (ShadowDrawMsg *)arg2;
        shadow_mesh_submit(draw->drawList1, draw->view, 0, state->f_0xc);
        break;
    }
    }
    return 1;
}

void shadow_tex_table_init(void) {
    extern u16 g_shadow_tex_ids[14];

    s32 i;
    u16 v = 0xFFFF;
    for (i = 13; i >= 0; i--) {
        g_shadow_tex_ids[i] = v;
    }
}

void shadow_spawn_static_decal(s32 arg0, s32 arg1, s32 arg2, s16 arg3) {
    Msg_80061124 sp10;
    sp10.a = arg0;
    sp10.b = arg1;
    sp10.c = arg2;
    sp10.d = arg3;
    actor_create(&actor_static_decal_handler, &sp10, 1, 0xA);
}
