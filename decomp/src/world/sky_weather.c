/* Merged Pure-C TU: main/engine/terrain/sky_weather (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"
#include "rs_types.h"

enum {
    LEVEL_BONUS_ATST = 20
};

typedef struct Quat {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} Quat; /* sizeof == 0x10 */

typedef struct HalObject HalObject;
struct HalObject {
    /* 0x00 */ F5_PTR_CELL(HalObject) next;
    /* 0x04 */ F5_PTR_CELL(HalObject) prev;
    /* 0x08 */ F5_PTR_CELL(void) source;
    /* 0x0C */ u32 flags;
    /* 0x10 */ F5_PTR_CELL(void) lights;
    /* 0x14 */ u32 numVerts;
    /* 0x18 */ u32 numNormals;
    /* 0x1C */ f32 fogDist;
    /* 0x20 */ F5_PTR_CELL(void) prims;
    /* 0x24 */ F5_PTR_CELL(void) verts;
    /* 0x28 */ F5_PTR_CELL(void) normals;
    /* 0x2C */ u8 pad2C[0x30];
}; /* sizeof == 0x5C */

typedef HalObject SkySegNode;

typedef struct HalMesh HalMesh;
struct HalMesh {
    /* 0x00 */ F5_PTR_CELL(HalMesh) next;
    /* 0x04 */ F5_PTR_CELL(HalMesh) prev;
    /* 0x08 */ F5_PTR_CELL(void) polys;
    /* 0x0C */ u32 numPolys;
}; /* sizeof == 0x10 */

typedef struct CloudQuad {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 word1;
    /* 0x08 */ u32 material;
    /* 0x0C */ u16 v[4];
    /* 0x14 */ u16 uv[4][2];
    /* 0x24 */ u8 rgba[4];
} CloudQuad; /* sizeof == 0x28 */

typedef struct CloudLayer {
    /* 0x00 */ f32 height;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 offX;
    /* 0x0C */ f32 offZ;
    /* 0x10 */ f32 lastX;
    /* 0x14 */ f32 lastZ;
    /* 0x18 */ u8 cells[4][4];
    /* 0x28 */ u8 pad28[0x10];
} CloudLayer; /* sizeof == 0x38 */

typedef struct CloudVars {
    /* 0x0000 */ ModelNode nodes[50];
    /* 0x0ED8 */ HalObject objs[50];
    /* 0x20D0 */ HalObject shapes[14];
    /* 0x25D8 */ HalMesh meshes[14];
    /* 0x26B8 */ CloudQuad quads[14];
    /* 0x28E8 */ u8 pad28E8[0x25C];
    /* 0x2B44 */ F5_PTR_CELL(u16) c_mat;
    /* 0x2B48 */ u8 cellSlots[50];
    /* 0x2B7A */ u8 freeNodes[50];
    /* 0x2BAC */ s8 numFree;
    /* 0x2BB0 */ CloudLayer layers[4];
} CloudVars; /* sizeof == 0x2C90 */

typedef struct SkyVert {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 pad;
} SkyVert; /* sizeof == 0x08 */

typedef struct SkyQuad {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 word1;
    /* 0x08 */ u32 material;
    /* 0x0C */ u16 v[4];
    /* 0x14 */ Color4 rgba[4];
} SkyQuad; /* sizeof == 0x24 */

typedef struct ClearRect {
    /* 0x00 */ s16 x0;
    /* 0x02 */ s16 y0;
    /* 0x04 */ s16 x1;
    /* 0x06 */ s16 y1;
} ClearRect; /* sizeof == 0x08 */

typedef struct ClearList {
    /* 0x00 */ s32 count;
    /* 0x04 */ F5_PTR_CELL(ClearRect) rects;
} ClearList; /* sizeof == 0x08 */

typedef struct SkyVars {
    /* 0x000 */ s32 stateFlags;
    /* 0x004 */ f32 domeScale;
    /* 0x008 */ f32 heightOfs;
    /* 0x00C */ f32 heightDiv;
    /* 0x010 */ f32 horizonY;
    /* 0x014 */ f32 horizonR;
    /* 0x018 */ F5_PTR_CELL(ModelInst) inst;
    /* 0x01C */ HalObject a[16];
    /* 0x5DC */ HalMesh mesh[16];
    /* 0x6DC */ SkyQuad strips[30];
    /* 0xB14 */ SkyVert stripVerts[30][4];
    /* 0xED4 */ F5_PTR_CELL(ModelInst) moons[2];
    /* 0xEDC */ s32 numMoons;
    /* 0xEE0 */ Vec3f moonDir[2];
    /* 0xEF8 */ f32 moonScale[2];
    /* 0xF00 */ F5_PTR_CELL(CloudVars) clouds;
    /* 0xF04 */ Vec3f lightDir;
    /* 0xF10 */ s32 sunState;
} SkyVars; /* sizeof == 0xF14 */

typedef struct WorldLight {
    /* 0x00 */ Vec3f color;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 neg;
    /* 0x0E */ u8 pad0E;
    /* 0x0F */ u8 hiMemOnly;
    /* 0x10 */ Vec3f dir;
    /* 0x1C */ f32 radius;
} WorldLight; /* sizeof == 0x20 */

typedef struct WorldMap {
    /* 0x00 */ F5_PTR_CELL(u16) tileGrid;
    /* 0x04 */ F5_PTR_CELL(void) tiles;
    /* 0x08 */ F5_PTR_CELL(u16) cellHeads;
    /* 0x0C */ F5_PTR_CELL(u16) texTable;
    /* 0x10 */ f32 heightScale;
    /* 0x14 */ Vec3f origin;
    /* 0x20 */ f32 minX;
    /* 0x24 */ f32 maxX;
    /* 0x28 */ f32 sizeX;
    /* 0x2C */ f32 minZ;
    /* 0x30 */ f32 maxZ;
    /* 0x34 */ f32 sizeZ;
    /* 0x38 */ u16 width;
    /* 0x3A */ u16 height;
    /* 0x3C */ Vec3f ambColor;
    /* 0x48 */ F5_PTR_CELL(WorldLight) dirLights[4];
} WorldMap; /* sizeof == 0x58 */

typedef struct ViewCam {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 mode;
    /* 0x08 */ u8 pad08[0x20];
    /* 0x28 */ Mat3x4 view;
} ViewCam; /* sizeof == 0x58 */

extern s32 k_cloud_quad_verts;
extern f32 k_cloud_layer_tilt_angles[];
extern s32 g_CurrentLevelId;
extern Color4 g_WorldFogColor;
extern u8 g_MedalCutscene;
extern u8 g_InFrontend;
extern GameInfo g_GameInfo;
extern u8 g_ExpansionPakPresent;
extern WorldMap world_hmap;
extern F5_PTR_CELL(ViewCam) g_ViewCamera;

extern u16 *tex_load_pack(const char *, void *, void *, s32, s32);
extern s16 Rand_Next(void);
extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern f32 math_scalar_util(f32);
extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
extern f32 float_fmod_wrap(f32, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void quat_to_matrix_convert(Quat *, Mat3x4 *);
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
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern f32 __cosf(f32);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void hal_MtxRotateVector(Mat3x4 *, Vec3f *, Vec3f *);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern s32 sprintf(char *, const char *, ...);
extern void hob_model_load(const char *, void *, s32, s32);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_SetDrawFlags(ModelInst *, void *, s32, s32);
extern void pose_to_mtx34_scaled(Mat3x4 *, ObjFrame *, f32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat3x4 *);
extern void basis_orthonormalize(ObjFrame *);
extern s32 level_config_get_flag(s32);
extern f32 level_config_get_sky_y_off(void);
extern f32 level_config_get_sky_y_div(void);

extern float fabsf(float);
extern void *heap_alloc(u32, u16);
extern s32 node_pending_pair_clear(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern f32 hal_VecNormalize(Vec3f *);

static inline void InitMesh(HalMesh *m, void *polys, s32 n) {
    F5_PTR_SET(m->prev, HalMesh, NULL);
    F5_PTR_SET(m->next, HalMesh, NULL);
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
        F5_PTR_SET(cv->nodes[i].child, ModelNode, NULL);
        F5_PTR_SET(cv->nodes[i].parent, ModelNode, NULL);
        F5_PTR_SET(cv->nodes[i].prev, ModelNode, NULL);
        F5_PTR_SET(cv->nodes[i].next, ModelNode, NULL);
        F5_PTR_SET(cv->nodes[i].objects, void, &cv->objs[i]);
        cv->nodes[i].nodeFlags = 0;
        F5_PTR_SET(cv->objs[i].prev, HalObject, NULL);
        F5_PTR_SET(cv->objs[i].next, HalObject, NULL);
        F5_PTR_SET(cv->objs[i].source, void, NULL);
        cv->objs[i].flags = 4;
        cv->objs[i].fogDist = 0.0f;
        F5_PTR_SET(cv->objs[i].lights, void, NULL);
        cv->objs[i].numVerts = 4;
        cv->objs[i].numNormals = 0;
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
        F5_PTR_SET(cv->objs[i].prev, HalObject, NULL);
        F5_PTR_SET(cv->shapes[i].next, HalObject, NULL);
        F5_PTR_SET(cv->shapes[i].source, void, NULL);
        cv->shapes[i].flags = 0x02970008;
        cv->shapes[i].fogDist = 0.0f;
        F5_PTR_SET(cv->shapes[i].lights, void, NULL);
        cv->shapes[i].numVerts = 4;
        cv->shapes[i].numNormals = 0;
        F5_PTR_SET(cv->shapes[i].prims, void, &cv->meshes[i]);
        F5_PTR_SET(cv->shapes[i].verts, void, &k_cloud_quad_verts);
        F5_PTR_SET(cv->shapes[i].normals, void, NULL);
        node_pending_pair_clear(&cv->shapes[i]);
        F5_PTR_SET(cv->meshes[i].prev, HalMesh, NULL);
        F5_PTR_SET(cv->meshes[i].next, HalMesh, NULL);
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
            layer->cells[0][i] = 0xFF;
        }
    }
    cv->numFree = 49;
}

void Sky_DrawClouds(F5Ptr32 *drawList, void *view, SkyVars *sky, ObjFrame *cam, Vec3f *centre) {
    CloudVars *cv = F5_PTR_GET(sky->clouds, CloudVars);
    HalObject *shapes = cv->shapes;
    s32 used = 0;
    s32 l;

    for (l = 0; l < 4; l++) {
        CloudLayer *layer = &cv->layers[l];
        Vec3f pos;
        Mat3x4 lean;
        Mat3x4 unusedMtx;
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
                    ModelNode *node = &cv->nodes[used];
                    ModelNode *head;
                    F5_PTR_SET(cv->objs[used].source, void, &shapes[(l >= 3) ? (layer->cells[0][i] + 7) : layer->cells[0][i]]);
                    hal_MtxSetScale((Mat3x4 *)node->local, 30.0f, 1.0f, 30.0f);
                    vec3_add_inplace(node->local, pos.x, pos.y, pos.z);
                    if (tilt != 0.0f) {
                        vec3_add_inplace(node->local, -cam->pos.x, -cam->pos.y, -cam->pos.z);
                        hal_MtxMul(&lean, (Mat3x4 *)node->local, (Mat3x4 *)node->local);
                    }
                    head = F5_PTR_LOAD(drawList, ModelNode);
                    F5_PTR_SET(node->next, ModelNode, head);
                    if (head != NULL) {
                        F5_PTR_SET(head->prev, ModelNode, node);
                    }
                    F5_PTR_SET(node->prev, ModelNode, NULL);
                    F5_PTR_STORE(drawList, ModelNode, node);
                    used++;
                    if (used >= 50) {
                        break;
                    }
                }
            }
        }
    }
}

void sky_dome_build_octants(SkyVars *sky) {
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
    HalMesh *mesh;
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
    mesh = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(def->root, ModelNode)->objects, HalObject)->prims, HalMesh);
    verts = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(def->root, ModelNode)->objects, HalObject)->verts, SkyVert);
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
        c_memcpy(&sky->a[i], F5_PTR_GET(F5_PTR_GET(def->root, ModelNode)->objects, HalObject), sizeof(HalObject));
        F5_PTR_SET(sky->a[i].next, HalObject, NULL);
        F5_PTR_SET(sky->a[i].prev, HalObject, NULL);
        if (i < 8) {
            sky->a[i].flags = domeFlags;
        } else {
            sky->a[i].flags = stripFlags;
        }
        F5_PTR_SET(sky->a[i].prims, void, &sky->mesh[i]);
        sky->a[i].fogDist = 1.0f;
        node_pending_pair_clear(&sky->a[i]);
        F5_PTR_SET(sky->mesh[i].next, HalMesh, NULL);
        F5_PTR_SET(sky->mesh[i].prev, HalMesh, NULL);
        F5_PTR_SET(sky->mesh[i].polys, void, poly);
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
                F5_PTR_SET(sky->mesh[i].polys, void, &sky->strips[n]);
                sky->mesh[i].numPolys = count[i];
                v = sky->stripVerts[n];
                F5_PTR_SET(sky->a[i].verts, void, v);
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
                sky->a[i].numVerts = j * 4;
            } else {
                F5_PTR_SET(sky->mesh[i].polys, void, &sky->strips[n]);
                sky->mesh[i].numPolys = 0;
                v = sky->stripVerts[n];
                F5_PTR_SET(sky->a[i].verts, void, v);
            }
        }
    }

    heap_free(nf);
    for (i = 0; i < 16; i++) {
        heap_free(pie_faces[i]);
    }
}

void Sky_SunAngle(ObjFrame *frame, SkyVars *sky) {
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
    F5_PTR_SET(F5_PTR_GET(sky->inst, ModelInst)->rootObjects, void, &sky->a[start & 7]);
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

void Sky_AddClearRects(DrawMsgArgs *args, SkyVars *sky, ObjFrame *frame) {
    Vec3f dir;
    Vec3f world;
    Vec3f v;
    Mat3x4 m;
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
        vec3_add_inplace(&m, F5_PTR_GET(sky->inst, ModelInst)->local[9], F5_PTR_GET(sky->inst, ModelInst)->local[10], F5_PTR_GET(sky->inst, ModelInst)->local[11]);
        hal_MtxTransformPoint(&m, &dir, &world);
        hal_MtxTransformPoint((Mat3x4 *)F5_PTR_GET(args->view, HalView)->matrix, &world, &v);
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

    if (fabs((f64)view->matrix[4]) > fabs((f64)view->matrix[3])) {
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
    Mat3x4 mtx;
    dir.x = -F5_PTR_GET(world_hmap.dirLights[0], WorldLight)->dir.x;
    dir.z = -F5_PTR_GET(world_hmap.dirLights[0], WorldLight)->dir.z;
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
    SkyVars *sv = F5_PTR_GET(obj->data, SkyVars);
    s32 i;
    switch (msgId) {
    case MSG_UPDATE:
        break;
    case MSG_CREATE: {
        char buf[40];
        sv = (SkyVars *)heap_alloc(sizeof(SkyVars), 0);
        F5_PTR_SET(obj->data, void, sv);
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
        F5_PTR_SET(sv->clouds, CloudVars, NULL);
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
        sv->lightDir = F5_PTR_GET(world_hmap.dirLights[0], WorldLight)->dir;
        sv->sunState = 0;
        break;
    }
    case MSG_DESTROY: {
        for (i = 0; i < sv->numMoons; i++) {
            hob_inst_destroy(F5_PTR_GET(sv->moons[i], ModelInst));
        }
        hob_inst_destroy(F5_PTR_GET(sv->inst, ModelInst));
        if (F5_PTR_GET(sv->clouds, CloudVars) != NULL) {
            heap_free(F5_PTR_GET(F5_PTR_GET(sv->clouds, CloudVars)->c_mat, void));
            heap_free(F5_PTR_GET(sv->clouds, CloudVars));
        }
        break;
    }
    case MSG_DRAW: {
        DrawMsgArgs *msg = (DrawMsgArgs *)msgData;
        Vec3f centre;
        ObjFrame cam;
        matrix_scatter_copy_orthonormalize(&cam, &F5_PTR_GET(g_ViewCamera, ViewCam)->view);
        if (F5_PTR_GET(sv->inst, ModelInst) != NULL) {
            ModelNode *node;
            sv->domeScale = 18.0f;
            for (i = 0; i < 16; i++) {
                sv->a[i].fogDist = F5_PTR_GET(msg->view, HalView)->zFar - 0.2f;
            }
            centre.x = cam.pos.x;
            centre.y = (cam.pos.y / sv->heightDiv) + sv->heightOfs;
            centre.z = cam.pos.z;
            for (i = 0; i < sv->numMoons; i++) {
                ObjFrame moon;
                node = (ModelNode *)&F5_PTR_GET(sv->moons[i], ModelInst)->drawNext;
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
                pose_to_mtx34_scaled((Mat3x4 *)node->local, &moon, sv->moonScale[i]);
                F5_PTR_SET(node->next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(msg->drawList[0], F5Ptr32), ModelNode));
                if (F5_PTR_GET(node->next, ModelNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->next, ModelNode)->prev, ModelNode, node);
                }
                F5_PTR_STORE(F5_PTR_GET(msg->drawList[0], F5Ptr32), ModelNode, node);
                F5_PTR_SET(node->prev, ModelNode, NULL);
            }
            if (F5_PTR_GET(sv->clouds, CloudVars) != NULL) {
                Sky_DrawClouds(F5_PTR_GET(msg->drawList[0], F5Ptr32), F5_PTR_GET(msg->view, HalView), sv, &cam, &centre);
            }
            node = (ModelNode *)&F5_PTR_GET(sv->inst, ModelInst)->drawNext;
            hal_MtxSetScale((Mat3x4 *)node->local, sv->domeScale, sv->domeScale, sv->domeScale);
            vec3_add_inplace(node->local, centre.x, centre.y, centre.z);
            Sky_SunAngle(&cam, sv);
            if (g_CurrentLevelId != 10) {
                Sky_AddClearRects(msg, sv, &cam);
            }
            F5_PTR_SET(node->next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(msg->drawList[0], F5Ptr32), ModelNode));
            if (F5_PTR_GET(node->next, ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(node->next, ModelNode)->prev, ModelNode, node);
            }
            F5_PTR_STORE(F5_PTR_GET(msg->drawList[0], F5Ptr32), ModelNode, node);
            F5_PTR_SET(node->prev, ModelNode, NULL);
        }
        break;
    }
    }
    return 1;
}
