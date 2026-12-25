/* Merged Pure-C TU: main/engine/math/pose_math (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct HobNode {
    F5_PTR_CELL(struct HobNode) next;
    u32 f4;
    u32 f8;
    F5_PTR_CELL(struct HobNode) child;
    F5_PTR_CELL(struct HobNode) list;
} HobNode;
typedef struct { F5_PTR_CELL(void) key; u32 a; u32 b; } HobExcludeEntry;
typedef struct {
    f32 m[3][4];
} Mtx3x4;
typedef struct {
    u8 pad0[0xC];
    f32 fwdX;
    f32 fwdY;
    f32 fwdZ;
    f32 upX;
    f32 upY;
    f32 upZ;
} PoseEulerTarget;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct { f32 m[12]; } Mtx34Flat;
typedef struct { Vec3f right, up, fwd, pos; } PoseFrame4;
typedef struct { Vec3f right; Vec3f up; Vec3f fwd; } PoseFrame3;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} BasisObj;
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
extern void hal_MtxTransformPoint(Mtx34Flat *, Vec3f *, Vec3f *);
extern f32 math_scalar_util_1(f32, f32);
extern void rot_matrix_angle_fill_b(Mtx34Flat *, f32);
extern double fabs(double);
void basis_orthonormalize(PoseFrame3 *arg0);

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern void sincos_rotate_buffer_apply(void *, f32);

void hob_node_tree_set_flags(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a0;
    void *temp_v0;
    void *var_s0;
    void *var_v1;

    var_s0 = arg0;
    if (var_s0 != NULL) {
        do {
            temp_v0 = F5_PTR_LOAD((s8 *)(var_s0) + (0x10), s32);
            if (temp_v0 != NULL) {
                var_v1 = temp_v0;
                do {
                    (*(s32 *)((s8 *)(var_v1) + (0xC))) = (s32) (((*(s32 *)((s8 *)(var_v1) + (0xC))) & ~arg2) | arg1);
                    var_v1 = F5_PTR_LOAD(var_v1, s32);
                } while (var_v1 != NULL);
            }
            temp_a0 = F5_PTR_LOAD((s8 *)(var_s0) + (0xC), s32);
            if (temp_a0 != NULL) {
                hob_node_tree_set_flags(temp_a0, arg1, arg2);
            }
            var_s0 = F5_PTR_LOAD(var_s0, s32);
        } while (var_s0 != NULL);
    }
}

void hob_node_tree_emit_meshes(HobNode *arg0, HobExcludeEntry *arg1) {
    while (arg0 != NULL) {
        if (F5_PTR_GET(arg0->list, HobNode) != NULL) {
            HobNode *cur = F5_PTR_GET(arg0->list, HobNode);
            do {
                s32 i = 0;
                while (F5_PTR_GET(arg1[i].key, void) != NULL && cur != F5_PTR_GET(arg1[i].key, void)) {
                    i++;
                }
                if (F5_PTR_GET(arg1[i].key, void) == NULL) {
                    record_emit_driver(cur, 0, 0);
                }
                cur = F5_PTR_GET(cur->next, HobNode);
            } while (cur != NULL);
        }
        if (F5_PTR_GET(arg0->child, HobNode) != NULL) {
            hob_node_tree_emit_meshes(F5_PTR_GET(arg0->child, HobNode), arg1);
        }
        arg0 = F5_PTR_GET(arg0->next, HobNode);
    }
}

void pose_to_mtx34_scaled(void *arg0, void *arg1, f32 arg2) {
    (*(f32 *)(arg0)) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg1) + (0x14)))) - ((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg1) + (0x10))))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg1) + (0xC)))) - ((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg1) + (0x14))))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0x18))) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg1) + (0x10)))) - ((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg1) + (0xC))))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x18))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0x10))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x1C))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0x1C))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x20))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0xC))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0x14))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x10))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0x20))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x14))) * arg2);
    (*(f32 *)((s8 *)(arg0) + (0x24))) = (f32) (*(f32 *)(arg1));
    (*(f32 *)((s8 *)(arg0) + (0x28))) = (f32) (*(f32 *)((s8 *)(arg1) + (4)));
    (*(f32 *)((s8 *)(arg0) + (0x2C))) = (f32) (*(f32 *)((s8 *)(arg1) + (8)));
}

void pose_to_mtx34_vec_scale(void *arg0, void *arg1, void *arg2) {
    (*(f32 *)(arg0)) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg1) + (0x14)))) - ((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg1) + (0x10))))) * (*(f32 *)(arg2)));
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg1) + (0xC)))) - ((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg1) + (0x14))))) * (*(f32 *)(arg2)));
    (*(f32 *)((s8 *)(arg0) + (0x18))) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg1) + (0x10)))) - ((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg1) + (0xC))))) * (*(f32 *)(arg2)));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg2) + (4))));
    (*(f32 *)((s8 *)(arg0) + (0x10))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg2) + (4))));
    (*(f32 *)((s8 *)(arg0) + (0x1C))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg2) + (4))));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0xC))) * (*(f32 *)((s8 *)(arg2) + (8))));
    (*(f32 *)((s8 *)(arg0) + (0x14))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x10))) * (*(f32 *)((s8 *)(arg2) + (8))));
    (*(f32 *)((s8 *)(arg0) + (0x20))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x14))) * (*(f32 *)((s8 *)(arg2) + (8))));
    (*(f32 *)((s8 *)(arg0) + (0x24))) = (f32) (*(f32 *)(arg1));
    (*(f32 *)((s8 *)(arg0) + (0x28))) = (f32) (*(f32 *)((s8 *)(arg1) + (4)));
    (*(f32 *)((s8 *)(arg0) + (0x2C))) = (f32) (*(f32 *)((s8 *)(arg1) + (8)));
}

void matrix_scatter_copy_orthonormalize(void *arg0, void *arg1) {
    (*(f32 *)(arg0)) = (f32) (*(f32 *)((s8 *)(arg1) + (0x24)));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) (*(f32 *)((s8 *)(arg1) + (0x28)));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) (*(f32 *)((s8 *)(arg1) + (0x2C)));
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) (*(f32 *)((s8 *)(arg1) + (8)));
    (*(f32 *)((s8 *)(arg0) + (0x10))) = (f32) (*(f32 *)((s8 *)(arg1) + (0x14)));
    (*(f32 *)((s8 *)(arg0) + (0x14))) = (f32) (*(f32 *)((s8 *)(arg1) + (0x20)));
    (*(f32 *)((s8 *)(arg0) + (0x18))) = (f32) (*(f32 *)((s8 *)(arg1) + (4)));
    (*(f32 *)((s8 *)(arg0) + (0x1C))) = (f32) (*(f32 *)((s8 *)(arg1) + (0x10)));
    (*(f32 *)((s8 *)(arg0) + (0x20))) = (f32) (*(f32 *)((s8 *)(arg1) + (0x1C)));
    basis_orthonormalize((PoseFrame3 *)arg0);
}

void pose_set_euler(PoseEulerTarget *arg0, f32 arg1, f32 arg2, f32 arg3) {
    Mtx3x4 mat;

    sincos_rotate_buffer_apply(&mat, arg1);
    rot_matrix_angle_neg_call(&mat, arg2);
    rot_matrix_angle_fill(&mat, arg3);
    arg0->fwdX = mat.m[0][2];
    arg0->fwdY = mat.m[1][1];
    arg0->fwdZ = mat.m[2][0];
    arg0->upX = mat.m[0][1];
    arg0->upY = mat.m[1][0];
    arg0->upZ = mat.m[1][3];
}

void Frame_GetEuler(PoseFrame4 *arg0, Vec3f *arg1) {
    Vec3f v1, v2;
    Mtx34Flat m;
    arg1->y = math_scalar_util_1(arg0->up.x, arg0->up.z) * 57.29578f;
    rot_matrix_angle_fill_b(&m, -arg1->y);
    hal_MtxTransformPoint(&m, &arg0->up, &v1);
    hal_MtxTransformPoint(&m, &arg0->fwd, &v2);
    v1.x = 0.0f;
    arg1->x = -math_scalar_util_1(v1.y, v1.z) * 57.29578f;
    sincos_rotate_buffer_apply(&m, -arg1->x);
    hal_MtxTransformPoint(&m, &v2, &v1);
    if (v1.y >= 0.0f) {
        arg1->z = 0.0f;
    } else {
        arg1->z = 180.0f;
        arg1->x = -arg1->x;
        arg1->y = -arg1->y;
    }
}

void basis_orthonormalize(PoseFrame3 *arg0) {

    Vec3f sp10;
    hal_VecNormalize(&arg0->up);
    hal_VecCross(&sp10, &arg0->fwd, &arg0->up);
    hal_VecNormalize(&sp10);
    hal_VecCross(&arg0->fwd, &arg0->up, &sp10);
}

void pose_orthonormalize_clamp(BasisObj *arg0) {

    Vec3f right;

    hal_VecNormalize(&arg0->fwd);
    hal_VecCross(&right, &arg0->up, &arg0->fwd);
    hal_VecNormalize(&right);
    hal_VecCross(&arg0->up, &arg0->fwd, &right);
    if (fabs((f64)arg0->fwd.x) < 1.0000000116860974e-07) {
        arg0->fwd.x = 0.0f;
    }
    if (fabs((f64)arg0->fwd.y) < 1.0000000116860974e-07) {
        arg0->fwd.y = 0.0f;
    }
    if (fabs((f64)arg0->fwd.z) < 1.0000000116860974e-07) {
        arg0->fwd.z = 0.0f;
    }
    if (fabs((f64)arg0->up.x) < 1.0000000116860974e-07) {
        arg0->up.x = 0.0f;
    }
    if (fabs((f64)arg0->up.y) < 1.0000000116860974e-07) {
        arg0->up.y = 0.0f;
    }
    if (fabs((f64)arg0->up.z) < 1.0000000116860974e-07) {
        arg0->up.z = 0.0f;
    }
}

s32 Box_ContainsPoint(Vec3f *arg0, Box *arg1, s32 arg2) {
    if (arg0->x < arg1->minX) {
        return 0;
    }
    if (arg0->x > arg1->minX + arg1->sizeX) {
        return 0;
    }
    if (arg0->z < arg1->minZ) {
        return 0;
    }
    if (arg0->z > arg1->minZ + arg1->sizeZ) {
        return 0;
    }
    if (arg2 == 0) {
        if (arg0->y < arg1->minY) {
            return 0;
        }
        if (arg0->y > arg1->minY + arg1->sizeY) {
            return 0;
        }
    }
    return 1;
}
