/* Merged Pure-C TU: main/engine/math/pose_math (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct HobMesh {
    F5_PTR_CELL(struct HobMesh) next;
    u32 pad4;
    u32 pad8;
    s32 flags;
} HobMesh;

typedef struct HobNode {
    F5_PTR_CELL(struct HobNode) next;
    u32 pad4;
    u32 pad8;
    F5_PTR_CELL(struct HobNode) child;
    F5_PTR_CELL(HobMesh) list;
} HobNode;

typedef struct {
    F5_PTR_CELL(void) key;
    u32 a;
    u32 b;
} HobExcludeEntry;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Pose;

typedef struct {
    u8 pad0[0x10];
    f32 minX;
    f32 minY;
    f32 minZ;
    u8 pad1C[0xC];
    f32 sizeX;
    f32 sizeY;
    f32 sizeZ;
} Box;

extern s32 record_emit_driver(void *, void *, void *);
extern void rot_matrix_angle_neg_call(Mtx3x4 *, f32);
extern void rot_matrix_angle_fill(Mtx3x4 *, f32);
extern void hal_MtxTransformPoint(Mtx3x4 *, Vec3f *, Vec3f *);
extern f32 math_scalar_util_1(f32, f32);
extern void rot_matrix_angle_fill_b(Mtx3x4 *, f32);
extern double fabs(double);
void basis_orthonormalize(Pose *pose);

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern void sincos_rotate_buffer_apply(void *, f32);

void hob_node_tree_set_flags(HobNode *node, s32 setMask, s32 clearMask) {
    HobNode *child;
    HobMesh *meshList;
    HobNode *curNode;
    HobMesh *curMesh;

    curNode = node;
    if (curNode != NULL) {
        do {
            meshList = F5_PTR_GET(curNode->list, HobMesh);
            if (meshList != NULL) {
                curMesh = meshList;
                do {
                    curMesh->flags = (curMesh->flags & ~clearMask) | setMask;
                    curMesh = F5_PTR_GET(curMesh->next, HobMesh);
                } while (curMesh != NULL);
            }
            child = F5_PTR_GET(curNode->child, HobNode);
            if (child != NULL) {
                hob_node_tree_set_flags(child, setMask, clearMask);
            }
            curNode = F5_PTR_GET(curNode->next, HobNode);
        } while (curNode != NULL);
    }
}

void hob_node_tree_emit_meshes(HobNode *node, HobExcludeEntry *excludes) {
    while (node != NULL) {
        if (F5_PTR_GET(node->list, HobMesh) != NULL) {
            HobMesh *cur = F5_PTR_GET(node->list, HobMesh);
            do {
                s32 i = 0;
                while (F5_PTR_GET(excludes[i].key, void) != NULL && cur != F5_PTR_GET(excludes[i].key, void)) {
                    i++;
                }
                if (F5_PTR_GET(excludes[i].key, void) == NULL) {
                    record_emit_driver(cur, 0, 0);
                }
                cur = F5_PTR_GET(cur->next, HobMesh);
            } while (cur != NULL);
        }
        if (F5_PTR_GET(node->child, HobNode) != NULL) {
            hob_node_tree_emit_meshes(F5_PTR_GET(node->child, HobNode), excludes);
        }
        node = F5_PTR_GET(node->next, HobNode);
    }
}

void pose_to_mtx34_scaled(Mtx3x4 *out, Pose *pose, f32 scale) {
    out->m[0][0] = ((pose->up.y * pose->fwd.z) - (pose->up.z * pose->fwd.y)) * scale;
    out->m[1][0] = ((pose->up.z * pose->fwd.x) - (pose->up.x * pose->fwd.z)) * scale;
    out->m[2][0] = ((pose->up.x * pose->fwd.y) - (pose->up.y * pose->fwd.x)) * scale;
    out->m[0][1] = pose->up.x * scale;
    out->m[1][1] = pose->up.y * scale;
    out->m[2][1] = pose->up.z * scale;
    out->m[0][2] = pose->fwd.x * scale;
    out->m[1][2] = pose->fwd.y * scale;
    out->m[2][2] = pose->fwd.z * scale;
    out->pos.x = pose->pos.x;
    out->pos.y = pose->pos.y;
    out->pos.z = pose->pos.z;
}

void pose_to_mtx34_vec_scale(Mtx3x4 *out, Pose *pose, Vec3f *scale) {
    out->m[0][0] = ((pose->up.y * pose->fwd.z) - (pose->up.z * pose->fwd.y)) * scale->x;
    out->m[1][0] = ((pose->up.z * pose->fwd.x) - (pose->up.x * pose->fwd.z)) * scale->x;
    out->m[2][0] = ((pose->up.x * pose->fwd.y) - (pose->up.y * pose->fwd.x)) * scale->x;
    out->m[0][1] = pose->up.x * scale->y;
    out->m[1][1] = pose->up.y * scale->y;
    out->m[2][1] = pose->up.z * scale->y;
    out->m[0][2] = pose->fwd.x * scale->z;
    out->m[1][2] = pose->fwd.y * scale->z;
    out->m[2][2] = pose->fwd.z * scale->z;
    out->pos.x = pose->pos.x;
    out->pos.y = pose->pos.y;
    out->pos.z = pose->pos.z;
}

void matrix_scatter_copy_orthonormalize(Pose *out, Mtx3x4 *mtx) {
    out->pos.x = mtx->pos.x;
    out->pos.y = mtx->pos.y;
    out->pos.z = mtx->pos.z;
    out->fwd.x = mtx->m[0][2];
    out->fwd.y = mtx->m[1][2];
    out->fwd.z = mtx->m[2][2];
    out->up.x = mtx->m[0][1];
    out->up.y = mtx->m[1][1];
    out->up.z = mtx->m[2][1];
    basis_orthonormalize(out);
}

void pose_set_euler(Pose *pose, f32 rx, f32 ry, f32 rz) {
    Mtx3x4 mat;

    sincos_rotate_buffer_apply(&mat, rx);
    rot_matrix_angle_neg_call(&mat, ry);
    rot_matrix_angle_fill(&mat, rz);
    pose->fwd.x = mat.m[0][2];
    pose->fwd.y = mat.m[1][2];
    pose->fwd.z = mat.m[2][2];
    pose->up.x = mat.m[0][1];
    pose->up.y = mat.m[1][1];
    pose->up.z = mat.m[2][1];
}

void Frame_GetEuler(Pose *pose, Vec3f *euler) {
    Vec3f v1, v2;
    Mtx3x4 m;
    euler->y = math_scalar_util_1(pose->fwd.x, pose->fwd.z) * 57.29578f;
    rot_matrix_angle_fill_b(&m, -euler->y);
    hal_MtxTransformPoint(&m, &pose->fwd, &v1);
    hal_MtxTransformPoint(&m, &pose->up, &v2);
    v1.x = 0.0f;
    euler->x = -math_scalar_util_1(v1.y, v1.z) * 57.29578f;
    sincos_rotate_buffer_apply(&m, -euler->x);
    hal_MtxTransformPoint(&m, &v2, &v1);
    if (v1.y >= 0.0f) {
        euler->z = 0.0f;
    } else {
        euler->z = 180.0f;
        euler->x = -euler->x;
        euler->y = -euler->y;
    }
}

void basis_orthonormalize(Pose *pose) {
    Vec3f right;

    hal_VecNormalize(&pose->fwd);
    hal_VecCross(&right, &pose->up, &pose->fwd);
    hal_VecNormalize(&right);
    hal_VecCross(&pose->up, &pose->fwd, &right);
}

void pose_orthonormalize_clamp(Pose *pose) {
    Vec3f right;

    hal_VecNormalize(&pose->fwd);
    hal_VecCross(&right, &pose->up, &pose->fwd);
    hal_VecNormalize(&right);
    hal_VecCross(&pose->up, &pose->fwd, &right);
    if (fabs((f64)pose->fwd.x) < 1.0000000116860974e-07) {
        pose->fwd.x = 0.0f;
    }
    if (fabs((f64)pose->fwd.y) < 1.0000000116860974e-07) {
        pose->fwd.y = 0.0f;
    }
    if (fabs((f64)pose->fwd.z) < 1.0000000116860974e-07) {
        pose->fwd.z = 0.0f;
    }
    if (fabs((f64)pose->up.x) < 1.0000000116860974e-07) {
        pose->up.x = 0.0f;
    }
    if (fabs((f64)pose->up.y) < 1.0000000116860974e-07) {
        pose->up.y = 0.0f;
    }
    if (fabs((f64)pose->up.z) < 1.0000000116860974e-07) {
        pose->up.z = 0.0f;
    }
}

s32 Box_ContainsPoint(Vec3f *point, Box *box, s32 ignoreY) {
    if (point->x < box->minX) {
        return 0;
    }
    if (point->x > box->minX + box->sizeX) {
        return 0;
    }
    if (point->z < box->minZ) {
        return 0;
    }
    if (point->z > box->minZ + box->sizeZ) {
        return 0;
    }
    if (ignoreY == 0) {
        if (point->y < box->minY) {
            return 0;
        }
        if (point->y > box->minY + box->sizeY) {
            return 0;
        }
    }
    return 1;
}
