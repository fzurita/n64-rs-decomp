/* Merged Pure-C TU: main/engine/terrain/sky_weather (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum {
    LEVEL_BONUS_ATST = 20
};

typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) parent;
    F5_PTR_CELL(void) children;
    F5_PTR_CELL(void) objects;
    s32 nodeFlags;
    u8 pad18[0x34];
} HalNode;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) source;
    u32 flags;
    f32 fogDist;
    u32 numVerts;
    F5_PTR_CELL(void) lights;
    u32 numNormals;
    F5_PTR_CELL(void) prims;
    F5_PTR_CELL(void) verts;
    F5_PTR_CELL(void) normals;
    u8 pad2C[0x30];
} HalObject;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) polys;
    s32 numPolys;
} HalMesh;
typedef struct {
    u32 flags;
    u32 word1;
    u32 material;
    u16 v[4];
    u16 uv[4][2];
    u8 rgba[4];
} CloudQuad;
typedef struct {
    f32 height;
    f32 speed;
    f32 offX;
    f32 offZ;
    f32 lastX;
    f32 lastZ;
    u8 cells[16];
    u8 pad28[0x10];
} CloudLayer;
typedef struct {
    HalNode nodes[50];
    HalObject objs[50];
    HalObject shapes[14];
    HalMesh meshes[14];
    CloudQuad quads[14];
    u8 pad28E8[0x25C];
    F5_PTR_CELL(u16) c_mat;
    u8 cellSlots[50];
    u8 freeNodes[50];
    s8 numFree;
    u8 pad2BAD[3];
    CloudLayer layers[4];
} CloudVars;
typedef struct {
    u8 pad0[0xF00];
    F5_PTR_CELL(CloudVars) clouds;
} SkyVars;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;
typedef struct CloudDrawNode CloudDrawNode;
struct CloudDrawNode {
    F5_PTR_CELL(CloudDrawNode) next;
    F5_PTR_CELL(CloudDrawNode) prev;
    u8 pad8[0x14];
    Matrix local;
};
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) source;
    u8 padC[0x50];
} HalObj;
typedef struct {
    u8 pad0[0x5C];
} HalShape;
typedef struct {
    f32 height;
    f32 speed;
    f32 offX;
    f32 offZ;
    f32 lastX;
    f32 lastZ;
    u8 cells[4][4];
    u8 pad28[0x10];
} CloudLayerGrid;
typedef struct {
    CloudDrawNode nodes[50];
    HalObj objs[50];
    HalShape shapes[30];
    u8 pad2B98[0x18];
    CloudLayerGrid layers[4];
} CloudDrawVars;
typedef struct {
    u8 pad0[0xF00];
    F5_PTR_CELL(CloudDrawVars) clouds;
} SkyCloudDrawVars;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
} ObjFrame;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SkyVert;
typedef struct {
    u32 pad0;
    u32 pad4;
    F5_PTR_CELL(u32) polys;
    u32 numPolys;
} SkyOctantMesh;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    u32 pad8;
    u32 flags;
    u32 pad10;
    u32 numVerts;
    u32 pad18;
    f32 fogDist;
    F5_PTR_CELL(SkyOctantMesh) prims;
    F5_PTR_CELL(SkyVert) verts;
    u8 pad28[0x34];
} SkyOctantObj;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(SkyOctantObj) objects;
} SkyModelNode;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(SkyModelNode) root;
} ModelDef;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    u32 flags;
    u32 word1;
    u32 material;
    u16 v[4];
    Color4 rgba[4];
} SkyQuad;
typedef struct {
    u8 pad0[0x10];
    f32 horizonY;
    f32 horizonR;
    u32 pad18;
    SkyOctantObj seg[16];
    SkyOctantMesh mesh[16];
    SkyQuad strips[30];
    SkyVert stripVerts[30][4];
} SkyOctantVars;
typedef struct SkySegNode {
    F5_PTR_CELL(struct SkySegNode) next;
    F5_PTR_CELL(struct SkySegNode) prev;
    u8 pad[0x54];
} SkySegNode;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(SkySegNode) objects;
} SkyInstNode;
typedef struct {
    u8 pad[0x18];
    F5_PTR_CELL(SkyInstNode) inst;
    SkySegNode a[8];
    SkySegNode b[8];
} SkySunVars;
typedef struct {
    f32 m[12];
} SkyClearMtx;
typedef struct {
    u8 pad0[0x10];
    s32 width;
    s32 height;
    u8 pad18[4];
    s32 centerY;
    f32 fovDeg;
    u8 pad24[8];
    SkyClearMtx matrix;
} HalView;
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} ClearRect;
typedef struct {
    s32 count;
    F5_PTR_CELL(ClearRect) rects;
} ClearList;
typedef struct {
    F5_PTR_CELL(HalView) view;
    u8 pad4[0x10];
    F5_PTR_CELL(ClearList) clear;
} DrawMsgArgs;
typedef struct {
    u8 pad0[0x4C];
    Vec3f t;
} InstNode;
typedef struct {
    u8 pad0[4];
    f32 domeScale;
    u8 pad8[8];
    f32 horizonY;
    f32 horizonR;
    F5_PTR_CELL(InstNode) inst;
} SkyClearVars;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
} SkyFwdFrame;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} SkyActorFrame;
typedef struct SkyDrawNode SkyDrawNode;
struct SkyDrawNode {
    F5_PTR_CELL(SkyDrawNode) next;
    F5_PTR_CELL(SkyDrawNode) prev;
    u8 pad8[0x14];
    Matrix local;
};
typedef struct {
    u8 pad0[0xC];
    SkyDrawNode node;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    f32 fogDist;
    u8 pad20[0x3C];
} SkySegObj;
typedef struct {
    u8 pad0[0x2B44];
    F5_PTR_CELL(void) c_mat;
} SkyCloudHandle;
typedef struct {
    s32 stateFlags;
    f32 domeScale;
    f32 heightOfs;
    f32 heightDiv;
    f32 horizonY;
    f32 horizonR;
    F5_PTR_CELL(ModelInst) inst;
    SkySegObj seg[16];
    u8 pad5DC[0x8F8];
    F5_PTR_CELL(ModelInst) moons[2];
    s32 numMoons;
    Vec3f moonDir[2];
    f32 moonScale[2];
    F5_PTR_CELL(SkyCloudHandle) clouds;
    Vec3f lightDir;
    s32 sunState;
} SkyActorVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(SkyActorVars) data;
} GameObj;
typedef struct {
    u8 pad0[0x28];
    f32 zFar;
} SkyActorView;
typedef struct {
    F5_PTR_CELL(SkyActorView) view;
    F5_PTR_CELL(F5Ptr32) drawList;
} SkyDrawMsgArgs;
typedef struct {
    u8 pad0[0x10];
    Vec3f dir;
} LightInfo;
typedef struct {
    u8 pad0[0x48];
    F5_PTR_CELL(LightInfo) lightInfo;
} TerrainInfo;
typedef struct {
    u8 pad0[0x28];
    Matrix view;
} ViewCam;
typedef struct {
    u8 level;
} MissionInfo;

extern s32 k_cloud_quad_verts;
extern f32 k_cloud_layer_tilt_angles[];
extern s32 g_CurrentLevelId;
extern Color4 g_WorldFogColor;
extern u8 g_MedalCutscene;
extern u8 g_InFrontend;
extern MissionInfo g_GameInfo;
extern u8 g_ExpansionPakPresent;
extern TerrainInfo world_hmap;
extern F5_PTR_CELL(ViewCam) g_ViewCamera;

extern u16 *tex_load_pack(const char *, void *, void *, s32, s32);
extern s16 Rand_Next(void);
extern void hal_MtxMul(Matrix *, Matrix *, Matrix *);
extern f32 math_scalar_util(f32);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern f32 float_fmod_wrap(f32, f32);
extern void hal_MtxSetScale(Matrix *, f32, f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void quat_to_matrix_convert(Quat *, Matrix *);
extern f32 __sinf(f32);
extern void heap_free(void *);
extern void c_memcpy(void *, void *, u32);
extern f32 math_scalar_util_1(f32, f32);
extern u16 hal_MaterialFind(void *);
extern ModelDef *hob_model_find_simple(const char *);
extern u32 Level_GetSkyDomeFlags(void);
extern u32 Level_GetSkyStripFlags(void);
extern void level_config_get_sky_zenith_rgba(Color4 *);
extern F5_RET_ABI(s16, s32) level_config_get_sky_skirt_height(void);
extern int abs(int);
extern f64 fabs(f64);
extern void hal_MtxTransformPoint(SkyClearMtx *, Vec3f *, Vec3f *);
extern void rot_matrix_angle_fill_b(SkyClearMtx *, f32);
extern f32 __cosf(f32);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void hal_MtxRotateVector(Matrix *, Vec3f *, Vec3f *);
extern void sincos_rotate_buffer_scaled(Matrix *, f32);
extern void rot_matrix_angle_neg_call(Matrix *, f32);
extern void rot_matrix_angle_fill(Matrix *, f32);
extern s32 sprintf(char *, const char *, ...);
extern void hob_model_load(const char *, void *, s32, s32);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_SetDrawFlags(ModelInst *, void *, s32, s32);
extern void pose_to_mtx34_scaled(Matrix *, SkyActorFrame *, f32);
extern void matrix_scatter_copy_orthonormalize(SkyActorFrame *, Matrix *);
extern void basis_orthonormalize(SkyActorFrame *);
extern s32 level_config_get_flag(s32);
extern f32 level_config_get_sky_y_off(void);
extern f32 level_config_get_sky_y_div(void);

extern float fabsf(float);
extern void *heap_alloc(u32, u16);
extern s32 node_pending_pair_clear(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern f32 hal_VecNormalize(Vec3f *);

static inline void InitMesh(HalMesh *m, void *polys, s32 n) {
    F5_PTR_SET(m->prev, void, NULL);
    F5_PTR_SET(m->next, void, NULL);
    F5_PTR_SET(m->polys, void, polys);
    m->numPolys = n;
}

void Sky_LoadClouds(SkyVars *sky) {
    CloudVars *cv = heap_alloc(sizeof(CloudVars), 0);
    s32 i;
    s32 l;

    F5_PTR_SET(sky->clouds, CloudVars, cv);
    F5_PTR_SET(cv->c_mat, u16, tex_load_pack("gnrc_stuff/tl_clouds", NULL, NULL, 0, 0));

    for (i = 0; i < 50; i++) {
        F5_PTR_SET(cv->nodes[i].children, void, NULL);
        F5_PTR_SET(cv->nodes[i].parent, void, NULL);
        F5_PTR_SET(cv->nodes[i].prev, void, NULL);
        F5_PTR_SET(cv->nodes[i].next, void, NULL);
        F5_PTR_SET(cv->nodes[i].objects, void, &cv->objs[i]);
        cv->nodes[i].nodeFlags = 0;
        F5_PTR_SET(cv->objs[i].prev, void, NULL);
        F5_PTR_SET(cv->objs[i].next, void, NULL);
        F5_PTR_SET(cv->objs[i].source, void, NULL);
        cv->objs[i].flags = 4;
        cv->objs[i].numNormals = 0;
        cv->objs[i].fogDist = 0.0f;
        cv->objs[i].numVerts = 4;
        F5_PTR_SET(cv->objs[i].lights, void, NULL);
        F5_PTR_SET(cv->objs[i].prims, void, NULL);
        F5_PTR_SET(cv->objs[i].verts, void, &k_cloud_quad_verts);
        F5_PTR_SET(cv->objs[i].normals, void, NULL);
        node_pending_pair_clear(&cv->objs[i]);
        cv->freeNodes[i] = (u8)i;
        cv->cellSlots[i] = 0xFF;
    }

    {
    CloudQuad *q;
    for (i = 0, q = cv->quads; i < 14; i++, q++) {
        F5_PTR_SET(cv->objs[i].prev, void, NULL);
        F5_PTR_SET(cv->shapes[i].next, void, NULL);
        F5_PTR_SET(cv->shapes[i].source, void, NULL);
        cv->shapes[i].flags = 0x02970008;
        cv->shapes[i].numNormals = 0;
        cv->shapes[i].fogDist = 0.0f;
        cv->shapes[i].numVerts = 4;
        F5_PTR_SET(cv->shapes[i].lights, void, NULL);
        F5_PTR_SET(cv->shapes[i].prims, void, &cv->meshes[i]);
        F5_PTR_SET(cv->shapes[i].verts, void, &k_cloud_quad_verts);
        F5_PTR_SET(cv->shapes[i].normals, void, NULL);
        node_pending_pair_clear(&cv->shapes[i]);
        F5_PTR_SET(cv->meshes[i].prev, void, NULL);
        F5_PTR_SET(cv->meshes[i].next, void, NULL);
        F5_PTR_SET(cv->meshes[i].polys, void, &cv->quads[i]);
        cv->meshes[i].numPolys = 1;
        (&cv->quads[i])->flags = 0xC;
        (&cv->quads[i])->word1 = 0x0A0C9005;
        (&cv->quads[i])->material = 0;
        q->flags |= 0x82;
        q->material = (u32)F5_PTR_GET(cv->c_mat, u16)[i % 7] << 16;
        q->v[0] = 0;
        q->v[3] = 1;
        q->v[2] = 2;
        q->v[1] = 3;
        q->uv[0][0] = 0;
        q->uv[0][1] = 0;
        q->uv[3][0] = 0x1000;
        q->uv[3][1] = 0;
        q->uv[2][0] = 0x1000;
        q->uv[2][1] = 0x1000;
        q->uv[1][0] = 0;
        q->uv[1][1] = 0x1000;
        if (i < 7) {
            q->rgba[0] = 0xC3;
            q->rgba[1] = 0xA3;
            q->rgba[2] = 0x77;
        } else {
            q->rgba[0] = 0xB6;
            q->rgba[1] = 0x8C;
            q->rgba[2] = 0x57;
        }
        q->rgba[3] = 0xFF;
    }
    }

    for (l = 0; l < 4; l++) {
        CloudLayer *layer = &cv->layers[l];
        layer->height = (l == 0) ? 5.0f : ((l == 1) ? -5.0f : ((l == 2) ? 15.0f : -15.0f));
        layer->speed = (l == 0 || l == 1) ? 1.0f : 0.5f;
        layer->lastX = layer->lastZ = layer->offX = layer->offZ = 0.0f;
        for (i = 0; i < 16; i++) {
            layer->cells[i] = 0xFF;
        }
    }
    cv->numFree = 49;
}

void Sky_DrawClouds(F5Ptr32 *drawList, void *view, SkyCloudDrawVars *sky, ObjFrame *cam, Vec3f *centre) {
    CloudDrawVars *cv = F5_PTR_GET(sky->clouds, CloudDrawVars);
    HalShape *shapes = cv->shapes;
    s32 used = 0;
    s32 l;

    for (l = 0; l < 4; l++) {
        CloudLayerGrid *layer = &cv->layers[l];
        Vec3f pos;
        Matrix lean;
        Matrix unusedMtx;
        Vec3f axis;
        Vec3f dir;
        Vec3f unusedV;
        Quat q;
        f32 tilt;
        f32 off;
        f32 cellZ;
        s32 i;
        s32 z;

        pos.y = centre->y + layer->height;

        off = layer->offX + (centre->x * layer->speed - layer->lastX);
        layer->offX = off;
        if (off < 0.0f) {
            layer->offX = 30.0f - float_fmod_wrap(-off, 30.0f);
            for (z = 0; z < 4; z++) {
                for (i = 3; i > 0; i--) {
                    layer->cells[z][i] = layer->cells[z][i - 1];
                }
                layer->cells[z][0] = 0xFF;
            }
        } else if (off > 30.0f) {
            layer->offX = float_fmod_wrap(off, 30.0f);
            for (z = 0; z < 4; z++) {
                for (i = 1; i < 4; i++) {
                    layer->cells[z][i - 1] = layer->cells[z][i];
                }
                layer->cells[z][i - 1] = 0xFF;
            }
        }
        layer->lastX = centre->x * layer->speed;

        off = layer->offZ + (centre->z * layer->speed - layer->lastZ);
        layer->offZ = off;
        if (off < 0.0f) {
            layer->offZ = 30.0f - float_fmod_wrap(-off, 30.0f);
            for (z = 3; z > 0; z--) {
                for (i = 0; i < 4; i++) {
                    layer->cells[z][i] = layer->cells[z - 1][i];
                }
            }
            for (i = 0; i < 4; i++) {
                layer->cells[0][i] = 0xFF;
            }
        } else if (off > 30.0f) {
            layer->offZ = float_fmod_wrap(off, 30.0f);
            for (z = 1; z < 4; z++) {
                for (i = 0; i < 4; i++) {
                    layer->cells[z - 1][i] = layer->cells[z][i];
                }
            }
            for (i = 0; i < 4; i++) { layer->cells[0][i + 12] = 0xFF; }
        }
        layer->lastZ = centre->z * layer->speed;

        {
            off = fabsf(cam->fwd.y);
        }
        if (off < 0.999f) {
            tilt = 1.0f - (math_scalar_util(off) * 0.63661975f);
            tilt = (1.0f - __sinf((0.5f - tilt) * 3.1415927f)) * 0.5f;
            dir.x = cam->fwd.x;
            dir.y = 0.0f;
            dir.z = cam->fwd.z;
            hal_VecNormalize(&dir);
            axis.x = dir.z;
            axis.y = 0.0f;
            axis.z = -dir.x;
            quat_from_unit_axis_angle(&q, &axis, k_cloud_layer_tilt_angles[l] * tilt);
            quat_to_matrix_convert(&q, &lean);
            vec3_add_inplace(&lean, cam->pos.x, cam->pos.y, cam->pos.z);
        } else {
            tilt = 0.0f;
        }

        cellZ = -30.0f;
        for (i = 0; i < 16 && used < 50; cellZ += 30.0f) {
            f32 cellX = -30.0f;
            for (z = 0; z < 4; i++, z++, cellX += 30.0f) {
                if (layer->cells[0][i] == 0xFF) {
                    layer->cells[0][i] = Rand_Next() % 7;
                }
                pos.x = (centre->x - layer->offX) + cellX;
                pos.z = (centre->z - layer->offZ) + cellZ;
                if (frustum_sphere_test(view, NULL, &pos, 30.0f, NULL)) {
                    CloudDrawNode *node = &cv->nodes[used];
                    CloudDrawNode *head;
                    F5_PTR_SET(cv->objs[used].source, void, &shapes[(l >= 3) ? (layer->cells[0][i] + 7) : layer->cells[0][i]]);
                    hal_MtxSetScale(&node->local, 30.0f, 1.0f, 30.0f);
                    vec3_add_inplace(&node->local, pos.x, pos.y, pos.z);
                    if (tilt != 0.0f) {
                        vec3_add_inplace(&node->local, -cam->pos.x, -cam->pos.y, -cam->pos.z);
                        hal_MtxMul(&lean, &node->local, &node->local);
                    }
                    head = F5_PTR_LOAD(drawList, CloudDrawNode);
                    F5_PTR_SET(node->next, CloudDrawNode, head);
                    if (head != NULL) {
                        F5_PTR_SET(head->prev, CloudDrawNode, node);
                    }
                    F5_PTR_SET(node->prev, CloudDrawNode, NULL);
                    F5_PTR_STORE(drawList, CloudDrawNode, node);
                    used++;
                    if (used >= 50) {
                        break;
                    }
                }
            }
        }
    }
}

void sky_dome_build_octants(SkyOctantVars *sky) {
    u16 *pie_faces[16];
    u16 count[16];
    SkyVert mid;
    Color4 horizonColor;
    ModelDef *def;
    u8 *nf;
    u32 domeFlags;
    u32 stripFlags;
    s32 maxY = -20000;
    s32 maxX = -20000;
    SkyOctantMesh *mesh;
    SkyVert *verts;
    s32 i;
    s32 j;
    s32 k;
    u32 *poly;
    u16 *idx;
    u16 ofs;
    s32 n;

    domeFlags = Level_GetSkyDomeFlags() | 0x3D0008;
    stripFlags = Level_GetSkyStripFlags() | 0x3D0008;
    level_config_get_sky_zenith_rgba(&horizonColor);
    def = hob_model_find_simple("sky");
    mesh = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(def->root, SkyModelNode)->objects, SkyOctantObj)->prims, SkyOctantMesh);
    verts = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(def->root, SkyModelNode)->objects, SkyOctantObj)->verts, SkyVert);
    hal_MaterialFind("sky_horizon");

    for (i = 0; i < 16; i++) {
        pie_faces[i] = heap_alloc(mesh->numPolys * 2, 0);
        count[i] = 0;
    }

    poly = F5_PTR_GET(mesh->polys, u32);
    for (i = 0; i < mesh->numPolys; i++) {
        idx = (u16 *)((u8 *)poly + ((poly[1] & 0xFC0000) >> 16));
        if (poly[0] & 8) {
            for (j = 0; j < 4; j++) {
                if (verts[idx[j]].y > maxY) {
                    maxY = verts[idx[j]].y;
                }
                if (verts[idx[j]].x > maxX) {
                    maxX = verts[idx[j]].x;
                }
            }
        }
        poly = (u32 *)((u8 *)poly + ((poly[1] & 0x3F000000) >> 22));
    }

    ofs = 0;
    n = 0;
    sky->horizonY = (f32)maxY * 0.00390625f;
    sky->horizonR = (f32)maxX * 0.00390625f;

    poly = F5_PTR_GET(mesh->polys, u32);
    for (i = 0; i < mesh->numPolys; i++) {
        idx = (u16 *)((u8 *)poly + ((poly[1] & 0xFC0000) >> 16));
        mid.x = verts[idx[0]].x + ((verts[idx[1]].x + verts[idx[2]].x) - verts[idx[0]].x * 2) / 2;
        mid.z = verts[idx[0]].z + ((verts[idx[1]].z + verts[idx[2]].z) - verts[idx[0]].z * 2) / 2;
        j = (s32)(math_scalar_util_1((f32)mid.x, (f32)mid.z) / 0.7853982f) & 7;
        pie_faces[j][count[j]] = ofs;
        count[j]++;
        if ((poly[0] & 8) && n < 30) {
            for (k = 0; k < 4; k++) {
                if (abs(maxY - verts[idx[k]].y) < 10) {
                    pie_faces[j + 8][count[j + 8]] = ofs;
                    n++;
                    count[j + 8]++;
                    break;
                }
            }
        }
        ofs += (poly[1] & 0x3F000000) >> 22;
        poly = (u32 *)((u8 *)poly + ((poly[1] & 0x3F000000) >> 22));
    }

    nf = heap_alloc(ofs, 0);
    c_memcpy(nf, F5_PTR_GET(mesh->polys, u32), ofs);
    maxX = level_config_get_sky_skirt_height();

    n = 0;
    poly = F5_PTR_GET(mesh->polys, u32);
    for (i = 0; i < 16; i++) {
        c_memcpy(&sky->seg[i], F5_PTR_GET(F5_PTR_GET(def->root, SkyModelNode)->objects, SkyOctantObj), sizeof(SkyOctantObj));
        F5_PTR_SET(sky->seg[i].next, void, NULL);
        F5_PTR_SET(sky->seg[i].prev, void, NULL);
        if (i < 8) {
            sky->seg[i].flags = domeFlags;
        } else {
            sky->seg[i].flags = stripFlags;
        }
        F5_PTR_SET(sky->seg[i].prims, SkyOctantMesh, &sky->mesh[i]);
        sky->seg[i].fogDist = 1.0f;
        node_pending_pair_clear(&sky->seg[i]);
        sky->mesh[i].pad0 = 0;
        sky->mesh[i].pad4 = 0;
        F5_PTR_SET(sky->mesh[i].polys, u32, poly);
        sky->mesh[i].numPolys = count[i];

        if (i < 8) {
            for (j = 0; j < count[i]; j++) {
                u32 *src = (u32 *)(nf + pie_faces[i][j]);
                c_memcpy(poly, src, (src[1] & 0x3F000000) >> 22);
                poly = (u32 *)((u8 *)poly + ((poly[1] & 0x3F000000) >> 22));
            }
        } else {
            SkyVert *v;
            if (g_CurrentLevelId != 10) {
                F5_PTR_SET(sky->mesh[i].polys, u32, (u32 *)&sky->strips[n]);
                sky->mesh[i].numPolys = count[i];
                v = sky->stripVerts[n];
                F5_PTR_SET(sky->seg[i].verts, SkyVert, v);
                for (j = 0; j < count[i]; v += 4, j++, n++) {
                    poly = (u32 *)(nf + pie_faces[i][j]);
                    idx = (u16 *)((u8 *)poly + ((poly[1] & 0xFC0000) >> 16));
                    poly = (u32 *)&sky->strips[n];
                    ((SkyQuad *)poly)->flags = 0x18;
                    ((SkyQuad *)poly)->word1 = 0x090C5000;
                    ((SkyQuad *)poly)->flags |= 0x80;
                    ((SkyQuad *)poly)->material = 0;
                    ((SkyQuad *)poly)->rgba[0] = g_WorldFogColor;
                    ((SkyQuad *)poly)->rgba[1] = g_WorldFogColor;
                    ((SkyQuad *)poly)->rgba[2] = horizonColor;
                    ((SkyQuad *)poly)->rgba[3] = horizonColor;
                    ((SkyQuad *)poly)->v[0] = j * 4 + 3;
                    ((SkyQuad *)poly)->v[1] = j * 4 + 2;
                    ((SkyQuad *)poly)->v[2] = j * 4 + 1;
                    ((SkyQuad *)poly)->v[3] = j * 4;
                    for (k = 0; k < 4; k++) {
                        if (abs(maxY - verts[idx[k]].y) < 10) {
                            v[3] = verts[idx[k]];
                            v[0] = v[3];
                            v[2] = verts[idx[k + 1]];
                            v[1] = v[2];
                            v[2].y += maxX;
                            v[3].y += maxX;
                            break;
                        }
                    }
                }
                sky->seg[i].numVerts = j * 4;
            } else {
                F5_PTR_SET(sky->mesh[i].polys, u32, (u32 *)&sky->strips[n]);
                sky->mesh[i].numPolys = 0;
                v = sky->stripVerts[n];
                F5_PTR_SET(sky->seg[i].verts, SkyVert, v);
            }
        }
    }

    heap_free(nf);
    for (i = 0; i < 16; i++) {
        heap_free(pie_faces[i]);
    }
}

void Sky_SunAngle(SkyFwdFrame *frame, SkySunVars *sky) {
    s32 i, end, start;
    SkySegNode *a = sky->a;

    if (fabs((f64)frame->fwd.y) > 0.699999988079071) {
        start = 0;
        end = 7;
    } else {
        s32 dir = (s32)(math_scalar_util_1(frame->fwd.x, frame->fwd.z) / 0.7853982f) & 7;
        start = dir - 2;
        end = dir + 2;
    }
    for (i = start; i <= end; i++) {
        F5_PTR_SET(a[i & 7].prev, SkySegNode, (i != start) ? &a[((i - 1) & 7) + 8] : NULL);
        F5_PTR_SET(a[i & 7].next, SkySegNode, &a[(i & 7) + 8]);
        F5_PTR_SET(a[(i & 7) + 8].prev, SkySegNode, &a[i & 7]);
        F5_PTR_SET(a[(i & 7) + 8].next, SkySegNode, (i != end) ? &a[(i + 1) & 7] : NULL);
    }
    F5_PTR_SET(F5_PTR_GET(sky->inst, SkyInstNode)->objects, SkySegNode, &sky->a[start & 7]);
}

static inline s32 s_min(s32 a, s32 b) {
    return (a < b) ? a : b;
}

static inline s32 s_max(s32 a, s32 b) {
    return (a > b) ? a : b;
}

#define CLAMP(v, lo, hi) \
    if ((v) < (lo)) { \
        (v) = (lo); \
    } else if ((v) >= (hi)) { \
        (v) = (hi) - 1; \
    }
#include "f5_fpu_intrinsics.h"

void Sky_AddClearRects(DrawMsgArgs *args, SkyClearVars *sky, SkyFwdFrame *frame) {
    Vec3f dir;
    Vec3f world;
    Vec3f v;
    SkyClearMtx m;
    Vec3f p[3];
    s32 marginY;
    s32 marginX;
    f32 radius;
    f32 len;
    s32 i;
    HalView *view;
    ClearRect *r;
    s32 w;
    s32 h;
    s32 halfW;
    s32 halfH;
    s32 x;
    s32 y;

    marginY = (u16)(Subtitles_LayoutHeight() / 30);
    marginX = (u16)(Subtitles_LayoutWidth() / 20);
    radius = sqrtf(sky->horizonR * sky->horizonR + sky->horizonY * sky->horizonY) * sky->domeScale;

    dir.x = frame->fwd.x;
    dir.y = 0.0f;
    dir.z = frame->fwd.z;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (len < 0.5f) {
        return;
    }

    dir.x /= len;
    dir.y = (sky->horizonY / sky->horizonR) / len;
    dir.z /= len;
    hal_VecNormalize(&dir);
    dir.x *= radius;
    dir.y *= radius;
    dir.z *= radius;

    radius = F5_PTR_GET(args->view, HalView)->fovDeg * 0.008726646f;
    len = __cosf(radius) / __sinf(radius);

    for (i = 0; i < 3; i++) {
        rot_matrix_angle_fill_b(&m, (i == 0) ? -25.0f : (i == 2) ? 25.0f : 0.0f);
        vec3_add_inplace(&m, F5_PTR_GET(sky->inst, InstNode)->t.x, F5_PTR_GET(sky->inst, InstNode)->t.y, F5_PTR_GET(sky->inst, InstNode)->t.z);
        hal_MtxTransformPoint(&m, &dir, &world);
        hal_MtxTransformPoint(&F5_PTR_GET(args->view, HalView)->matrix, &world, &v);
        p[i].x = ((v.x * len) / v.z) * 0.75f;
        p[i].y = (v.y * len) / v.z;
        p[i].z = v.z;
    }

    view = F5_PTR_GET(args->view, HalView);
    r = &F5_PTR_GET(F5_PTR_GET(args->clear, ClearList)->rects, ClearRect)[F5_PTR_GET(args->clear, ClearList)->count];
    w = view->width;
    h = view->height;
    halfW = w / 2;
    x = (s32)((f32)halfW + (f32)halfW * p[1].x);
    halfH = h / 2;
    x = abs(x);
    y = (s32)((f32)halfH + (f32)halfH * p[1].y);

    if (fabs((f64)view->matrix.m[4]) > fabs((f64)view->matrix.m[3])) {
        s32 left;
        s32 right;
        s32 bottom;
        s32 top;

        if (x & 3) {
            x = (x + 4) & 0xFFFC;
        }
        top = view->centerY - halfH;
        left = (s32)((f32)y - (f32)x * ((p[1].y - p[0].y) / (p[1].x - p[0].x)));
        right = (s32)((f32)y + (f32)(w - x) * ((p[2].y - p[1].y) / (p[2].x - p[1].x)));
        bottom = view->centerY + halfH;
        if (p[0].x < p[2].x) {
            y -= marginY;
            CLAMP(y, top, bottom);
            right -= marginY;
            CLAMP(right, top, bottom);
            left -= marginY;
            CLAMP(left, top, bottom);
            marginY = bottom - F5_PTR_GET(args->view, HalView)->height / 10;
            if (marginY < left) {
                left = marginY;
            }
            if (marginY < right) {
                right = marginY;
            }
            r[0].x0 = x;
            r[0].x1 = F5_PTR_GET(args->view, HalView)->width - 1;
            r[0].y0 = s_min(right, y);
            r[0].y1 = bottom - 1;
            r[1].x0 = 0;
            r[1].x1 = x - 1;
            r[1].y0 = s_min(left, y);
            r[1].y1 = bottom - 1;
        } else {
            y += marginY;
            CLAMP(y, top, bottom);
            right += marginY;
            CLAMP(right, top, bottom);
            left += marginY;
            CLAMP(left, top, bottom);
            marginY = top + F5_PTR_GET(args->view, HalView)->height / 10;
            if (left < marginY) {
                left = marginY;
            }
            if (right < marginY) {
                right = marginY;
            }
            r[0].x0 = x;
            r[0].x1 = F5_PTR_GET(args->view, HalView)->width - 1;
            r[0].y0 = top;
            r[0].y1 = s_max(right, y);
            r[1].x0 = 0;
            r[1].x1 = x - 1;
            r[1].y0 = top;
            r[1].y1 = s_max(left, y);
        }
    } else {
        s32 atTop = (s32)((f32)x - (f32)y * ((p[1].x - p[0].x) / (p[1].y - p[0].y)));
        s32 atBottom = (s32)((f32)x + (f32)(h - y) * ((p[2].x - p[1].x) / (p[2].y - p[1].y)));

        if (p[0].y < p[2].y) {
            x += marginY;
            CLAMP(x, 0, w);
            atTop += marginX;
            CLAMP(atTop, 0, F5_PTR_GET(args->view, HalView)->width);
            atBottom += marginX;
            CLAMP(atBottom, 0, F5_PTR_GET(args->view, HalView)->width);
            if (x & 3) {
                x = (x + 4) & 0xFFFC;
            }
            if (atTop & 3) {
                atTop = (atTop + 4) & 0xFFFC;
            }
            if (atBottom & 3) {
                atBottom = (atBottom + 4) & 0xFFFC;
            }
            r[0].x0 = 0;
            r[0].x1 = s_max(atTop, x) - 1;
            r[0].y0 = 0;
            r[0].y1 = y;
            r[1].x0 = 0;
            r[1].x1 = s_max(atBottom, x) - 1;
            r[1].y0 = y + 1;
        } else {
            x -= marginY;
            CLAMP(x, 0, w);
            atTop -= marginX;
            CLAMP(atTop, 0, F5_PTR_GET(args->view, HalView)->width);
            atBottom -= marginX;
            CLAMP(atBottom, 0, F5_PTR_GET(args->view, HalView)->width);
            x &= 0xFFFC;
            atTop &= 0xFFFC;
            atBottom &= 0xFFFC;
            r[0].x0 = s_min(atTop, x);
            r[0].x1 = F5_PTR_GET(args->view, HalView)->width - 1;
            r[0].y0 = 0;
            r[0].y1 = y;
            r[1].x0 = s_min(atBottom, x);
            r[1].x1 = F5_PTR_GET(args->view, HalView)->width - 1;
            r[1].y0 = y + 1;
        }
        r[1].y1 = F5_PTR_GET(args->view, HalView)->height - 1;
    }
    F5_PTR_GET(args->clear, ClearList)->count += 2;
}

static __inline__ void setup_sun(Vec3f *out, f32 div, f32 rx, f32 ry, f32 rz) {
    Vec3f dir;
    Matrix mtx;
    dir.x = -F5_PTR_GET(world_hmap.lightInfo, LightInfo)->dir.x;
    dir.z = -F5_PTR_GET(world_hmap.lightInfo, LightInfo)->dir.z;
    if (dir.x == 0.0f) {
        dir.x = 1.0f;
    }
    dir.y = -sqrtf(dir.x * dir.x + dir.z * dir.z) / div;
    hal_VecNormalize(&dir);
    hal_MtxSetScale(&mtx, 18.0f, 18.0f, 18.0f);
    sincos_rotate_buffer_scaled(&mtx, rx);
    rot_matrix_angle_fill(&mtx, rz);
    rot_matrix_angle_neg_call(&mtx, ry);
    hal_MtxRotateVector(&mtx, &dir, out);
}

s32 sky_weather_actor_handler(GameObj *obj, u16 msgId, void *msgData) {
    SkyActorVars *sv = F5_PTR_GET(obj->data, SkyActorVars);
    s32 i;
    switch (msgId) {
    case MSG_UPDATE:
        break;
    case MSG_CREATE: {
        char buf[40];
        sv = (SkyActorVars *)heap_alloc(sizeof(SkyActorVars), 0);
        F5_PTR_SET(obj->data, SkyActorVars, sv);
        i = g_GameInfo.level;
        if (g_InFrontend != 0) {
            if (i == 0x13) {
                i = 0;
            }
            if (g_MedalCutscene != 0) {
                i = 0x11;
            }
        }
        switch (i) {
        case LEVEL_KESSEL_2:
            i = LEVEL_KESSEL_1;
            break;
        case LEVEL_BONUS_1:
            i = LEVEL_MOS_EISLEY;
            break;
        case LEVEL_BONUS_2:
            i = LEVEL_JADE_MOON;
            break;
        case LEVEL_BONUS_ATST:
            i = LEVEL_BARKHESH;
            break;
        }
        sprintf(buf, "level/sky_%c", i < 10 ? i + '0' : i + 'a' - 10);
        hob_model_load(buf, NULL, (level_config_get_flag(0) != 0) * 2, 0);
        F5_PTR_SET(sv->inst, ModelInst, hob_inst_create("sky"));
        sky_dome_build_octants(sv);
        if (g_InFrontend != 0 && g_MedalCutscene != 0) {
            sv->heightOfs = 7.0f;
            sv->heightDiv = 1.5f;
        } else {
            sv->heightOfs = (level_config_get_sky_y_off() * 18.0f) / 18.0f;
            sv->heightDiv = (level_config_get_sky_y_div() * 18.0f) / 18.0f;
        }
        sv->stateFlags = 0;
        sv->numMoons = 0;
        F5_PTR_SET(sv->clouds, SkyCloudHandle, NULL);
        switch (g_CurrentLevelId) {
        case LEVEL_TALORAAN:
            Sky_LoadClouds(sv);
            break;
        case LEVEL_JADE_MOON: {
            const char *pkg;
            if (g_ExpansionPakPresent != 0 || g_InFrontend != 0) {
                pkg = "gnrc_stuff/1ade_moon";
            } else {
                pkg = "gnrc_stuff/jade_moon";
            }
            hob_model_load(pkg, NULL, 0, 0);
            F5_PTR_SET(sv->moons[0], ModelInst, hob_inst_create("jade_moon"));
            setup_sun(&sv->moonDir[0], 2.0f, 0.0f, 0.0f, 13.0f);
            sv->moonScale[0] = 2.0f;
            Model_SetDrawFlags(F5_PTR_GET(sv->moons[0], ModelInst), NULL, 0x00470000, 0);
            sv->numMoons = 1;
            break;
        }
        case LEVEL_MOS_EISLEY:
        case LEVEL_BONUS_1:
            hob_model_load("gnrc_stuff/tat_sun", NULL, 0, 0);
            F5_PTR_SET(sv->moons[0], ModelInst, hob_inst_create("tat_sun"));
            setup_sun(&sv->moonDir[0], 1.8f, 0.0f, 0.0f, 0.0f);
            sv->moonScale[0] = 1.4f;
            Model_SetDrawFlags(F5_PTR_GET(sv->moons[0], ModelInst), NULL, 0x09070000, 0);
            F5_PTR_SET(sv->moons[1], ModelInst, hob_inst_create("tat_sun2"));
            setup_sun(&sv->moonDir[1], 1.8f, -10.0f, 15.0f, 0.0f);
            sv->moonScale[1] = 1.5f;
            Model_SetDrawFlags(F5_PTR_GET(sv->moons[1], ModelInst), NULL, 0x09070000, 0);
            sv->numMoons = 2;
            break;
        case LEVEL_BARKHESH:
            hob_model_load("gnrc_stuff/bark_moon", NULL, 0, 0);
            F5_PTR_SET(sv->moons[0], ModelInst, hob_inst_create("moon"));
            setup_sun(&sv->moonDir[0], 1.8f, 5.0f, 30.0f, 0.0f);
            sv->moonScale[0] = 1.0f;
            Model_SetDrawFlags(F5_PTR_GET(sv->moons[0], ModelInst), NULL, 0x00070000, 0);
            sv->numMoons = 1;
            break;
        }
        sv->lightDir = F5_PTR_GET(world_hmap.lightInfo, LightInfo)->dir;
        sv->sunState = 0;
        break;
    }
    case MSG_DESTROY: {
        for (i = 0; i < sv->numMoons; i++) {
            hob_inst_destroy(F5_PTR_GET(sv->moons[i], ModelInst));
        }
        hob_inst_destroy(F5_PTR_GET(sv->inst, ModelInst));
        if (F5_PTR_GET(sv->clouds, SkyCloudHandle) != NULL) {
            heap_free(F5_PTR_GET(F5_PTR_GET(sv->clouds, SkyCloudHandle)->c_mat, void));
            heap_free(F5_PTR_GET(sv->clouds, SkyCloudHandle));
        }
        break;
    }
    case MSG_DRAW: {
        SkyDrawMsgArgs *msg = (SkyDrawMsgArgs *)msgData;
        Vec3f centre;
        SkyActorFrame cam;
        matrix_scatter_copy_orthonormalize(&cam, &F5_PTR_GET(g_ViewCamera, ViewCam)->view);
        if (F5_PTR_GET(sv->inst, ModelInst) != NULL) {
            SkyDrawNode *node;
            sv->domeScale = 18.0f;
            for (i = 0; i < 16; i++) {
                sv->seg[i].fogDist = F5_PTR_GET(msg->view, SkyActorView)->zFar - 0.2f;
            }
            centre.x = cam.pos.x;
            centre.y = (cam.pos.y / sv->heightDiv) + sv->heightOfs;
            centre.z = cam.pos.z;
            for (i = 0; i < sv->numMoons; i++) {
                SkyActorFrame moon;
                node = &F5_PTR_GET(sv->moons[i], ModelInst)->node;
                moon.pos.x = centre.x + sv->moonDir[i].x;
                moon.pos.y = centre.y + sv->moonDir[i].y;
                moon.pos.z = centre.z + sv->moonDir[i].z;
                moon.fwd.x = -(moon.pos.x - cam.pos.x);
                moon.fwd.y = -(moon.pos.y - cam.pos.y);
                moon.fwd.z = -(moon.pos.z - cam.pos.z);
                if (g_CurrentLevelId == 0) {
                    moon.up.x = cam.up.x;
                    moon.up.y = cam.up.y;
                    moon.up.z = cam.up.z;
                } else {
                    moon.up.x = 0.0f;
                    moon.up.z = 0.0f;
                    moon.up.y = 1.0f;
                }
                basis_orthonormalize(&moon);
                pose_to_mtx34_scaled(&node->local, &moon, sv->moonScale[i]);
                F5_PTR_SET(node->next, SkyDrawNode, F5_PTR_LOAD(F5_PTR_GET(msg->drawList, F5Ptr32), SkyDrawNode));
                if (F5_PTR_GET(node->next, SkyDrawNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->next, SkyDrawNode)->prev, SkyDrawNode, node);
                }
                F5_PTR_STORE(F5_PTR_GET(msg->drawList, F5Ptr32), SkyDrawNode, node);
                F5_PTR_SET(node->prev, SkyDrawNode, NULL);
            }
            if (F5_PTR_GET(sv->clouds, SkyCloudHandle) != NULL) {
                Sky_DrawClouds(F5_PTR_GET(msg->drawList, F5Ptr32), F5_PTR_GET(msg->view, SkyActorView), sv, &cam, &centre);
            }
            node = &F5_PTR_GET(sv->inst, ModelInst)->node;
            hal_MtxSetScale(&node->local, sv->domeScale, sv->domeScale, sv->domeScale);
            vec3_add_inplace(&node->local, centre.x, centre.y, centre.z);
            Sky_SunAngle(&cam, sv);
            if (g_CurrentLevelId != 10) {
                Sky_AddClearRects(msg, sv, &cam);
            }
            F5_PTR_SET(node->next, SkyDrawNode, F5_PTR_LOAD(F5_PTR_GET(msg->drawList, F5Ptr32), SkyDrawNode));
            if (F5_PTR_GET(node->next, SkyDrawNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(node->next, SkyDrawNode)->prev, SkyDrawNode, node);
            }
            F5_PTR_STORE(F5_PTR_GET(msg->drawList, F5Ptr32), SkyDrawNode, node);
            F5_PTR_SET(node->prev, SkyDrawNode, NULL);
        }
        break;
    }
    }
    return 1;
}
