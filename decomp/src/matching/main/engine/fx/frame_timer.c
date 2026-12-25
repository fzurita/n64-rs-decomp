/* Merged Pure-C TU: main/engine/fx/frame_timer (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    f32 m[3][4];
} HalMatrix;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 m[4][3];
} Mat43;
typedef struct {
    u8 pad_0x00[0x24];
    f32 nearPlane;
    u8 pad_0x28[4];
    Mat43 viewMtx;
} FrustumView;

extern Vec3 k_bbox_corner_signs[8];
extern u8 k_bbox_edge_indices[12][2];

extern f32 math_scalar_util(f32);
extern void rot_matrix_angle_fill_b(HalMatrix *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern void hal_MtxMul(Mat43 *, Mat43 *, Mat43 *);

void Camera_SplineLookAtEx(void *spline, Vec3f *offset, Vec3f *outPos, Vec3f *angles, f32 smooth, f32 unused, f32 t) {
    extern f64 fabs(f64);
    extern void hal_SplineEval(void *, f32, Vec3f *);
    extern void hal_MtxTransformPoint(HalMatrix *, Vec3f *, Vec3f *);

    Vec3f p0;
    Vec3f p1;
    Vec3f dir;
    Vec3f v;
    HalMatrix rot;
    f32 prevYaw;
    f32 turn;

    prevYaw = angles->y;
    t = t * 0.999f + 0.001f;
    hal_SplineEval(spline, t - 0.0009f, &p0);
    p0.x += offset->x;
    p0.y += offset->y;
    p0.z += offset->z;
    hal_SplineEval(spline, t, &p1);
    p1.x += offset->x;
    p1.y += offset->y;
    p1.z += offset->z;
    dir.x = p1.x - p0.x;
    dir.y = p1.y - p0.y;
    dir.z = p1.z - p0.z;
    *outPos = p1;
    v = dir;
    v.y = 0.0f;
    hal_VecNormalize(&v);
    if (v.x < 0.0f && v.z < 0.0f) {
        angles->y = (f32)(fabs(math_scalar_util(-v.x) * 57.29578f) - 180.0);
    } else if (v.x >= 0.0f && v.z < 0.0f) {
        angles->y = (f32)(-fabs(math_scalar_util(v.x) * 57.29578f) - 180.0);
    } else if (v.x < 0.0f && v.z >= 0.0f) {
        angles->y = (f32)-fabs(math_scalar_util(-v.x) * 57.29578f);
    } else {
        angles->y = (f32)fabs(math_scalar_util(v.x) * 57.29578f);
    }
    rot_matrix_angle_fill_b(&rot, -angles->y);
    hal_MtxTransformPoint(&rot, &dir, &v);
    v.x = 0.0f;
    hal_VecNormalize(&v);
    if (v.y < 0.0f && v.z < 0.0f) {
        angles->x = (f32)(fabs(math_scalar_util(-v.z) * 57.29578f) - 270.0);
    } else if (v.y >= 0.0f && v.z < 0.0f) {
        angles->x = (f32)(-fabs(math_scalar_util(-v.z) * 57.29578f) - 90.0);
    } else if (v.y < 0.0f && v.z >= 0.0f) {
        angles->x = (f32)(-fabs(math_scalar_util(v.z) * 57.29578f) - 270.0);
    } else {
        angles->x = (f32)(fabs(math_scalar_util(v.z) * 57.29578f) - 90.0);
    }
    turn = angles->y - prevYaw;
    if (turn > 180.0f) {
        turn -= 360.0f;
    }
    if (turn < -180.0f) {
        turn += 360.0f;
    }
    turn = angles->z + turn * smooth; angles->z = turn * 0.9375f;
}

u32 Frustum_TestBox(FrustumView *view, Mat43 *mtx, Vec3 *minPt, Vec3 *maxPt, u8 skipDepth) {
    extern void hal_MtxTransformPoint(Mat43 *, Vec3 *, Vec3 *);
    extern double fabs(double);

    Vec3 corners[8];
    Vec3 proj;
    Mat43 mv;
    u8 i;

    hal_MtxMul(&view->viewMtx, mtx, &mv);

    for (i = 0; i < 8; i++) {
        corners[i].x = (k_bbox_corner_signs[i].x < 0.0f) ? minPt->x : maxPt->x;
        corners[i].y = (k_bbox_corner_signs[i].y < 0.0f) ? minPt->y : maxPt->y;
        corners[i].z = (k_bbox_corner_signs[i].z < 0.0f) ? minPt->z : maxPt->z;
        hal_MtxTransformPoint(&mv, &corners[i], &corners[i]);
        if (!skipDepth) {
            if (corners[i].z == 0.0f) {
                return 1;
            }
            proj.x = corners[i].x * (1.0f / corners[i].z);
            proj.y = corners[i].y * (1.0f / corners[i].z);
            proj.z = corners[i].z * (1.0f / corners[i].z);
            if (proj.z > view->nearPlane && fabs((f64)proj.x) < 1.0 && fabs((f64)proj.y) < 1.0) {
                return 1;
            }
        }
        corners[i].x *= (4.0f / 3.0f);
        corners[i].y *= (4.0f / 3.0f);
    }

    for (i = 0; i < 12; i++) {
        u8 c1 = 0;
        u8 c0 = 0;
        Vec3 *p0 = &corners[k_bbox_edge_indices[i][0]];
        Vec3 *p1;

        if (p0->z <= view->nearPlane && corners[k_bbox_edge_indices[i][1]].z <= view->nearPlane) {
            continue;
        }
        if (p0->x < -p0->z) c0 |= 1;
        if (p0->x > p0->z) c0 |= 2;
        if (p0->y < -p0->z) c0 |= 4;
        if (p0->y > p0->z) c0 |= 8;

        p1 = &corners[k_bbox_edge_indices[i][1]];
        if (p1->x < -p1->z) c1 |= 1;
        if (p1->x > p1->z) c1 |= 2;
        if (p1->y < -p1->z) c1 |= 4;
        if (p1->y > p1->z) c1 |= 8;

        if ((c0 & c1) == 0) {
            return 1;
        }
    }

    return 0;
}

void Spline_EvalOffset(s32 arg0, void *arg1, void *arg2) {
    extern void hal_SplineEval(s32, s32, void *);

    hal_SplineEval(arg0, 0, arg2);
    (*(f32 *)(arg2)) = (f32) ((*(f32 *)(arg2)) + (*(f32 *)(arg1)));
    (*(f32 *)((s8 *)(arg2) + (4))) = (f32) ((*(f32 *)((s8 *)(arg2) + (4))) + (*(f32 *)((s8 *)(arg1) + (4))));
    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg2) + (8))) + (*(f32 *)((s8 *)(arg1) + (8))));
}

void Camera_SplineLookAt(s32 arg0, s32 arg1, s32 arg2, void *arg3, f32 arg4) {
    Camera_SplineLookAtEx(arg0, arg1, arg2, arg3, 1.0f, 1.0f, arg4);
    *(s32 *)((u8 *)arg3 + 8) = 0;
}

f32 math_ease_in_out_quad(f32 arg0) {
    if (arg0 < 0.0f) {
        arg0 = 0.0f;
    } else if (arg0 > 1.0f) {
        arg0 = 1.0f;
    }
    if (!(arg0 <= 0.5f)) {
        f32 t = 1.0f - arg0;
        return 1.0f - (2.0f * t * t);
    }
    return 2.0f * arg0 * arg0;
}

void Vec3_Lerp(void *arg0, void *arg1, void *arg2, f32 arg3) {
    f32 temp_f4;

    temp_f4 = 1.0f - arg3;
    (*(f32 *)(arg0)) = (f32) (((*(f32 *)(arg1)) * temp_f4) + ((*(f32 *)(arg2)) * arg3));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) (((*(f32 *)((s8 *)(arg1) + (4))) * temp_f4) + ((*(f32 *)((s8 *)(arg2) + (4))) * arg3));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) (((*(f32 *)((s8 *)(arg1) + (8))) * temp_f4) + ((*(f32 *)((s8 *)(arg2) + (8))) * arg3));
}
