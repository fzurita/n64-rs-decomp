/* Merged Pure-C TU: main/math/math_lib (32 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"
#include "f5_fpu_intrinsics.h"

typedef enum CardinalAxis {
    AXIS_POS_X = 0,
    AXIS_POS_Y = 1,
    AXIS_POS_Z = 2,
    AXIS_NEG_X = 3,
    AXIS_NEG_Y = 4,
    AXIS_NEG_Z = 5
} CardinalAxis;

typedef struct F5Mat3x4 {
    f32 m[3][3];
    f32 t[3];
} F5Mat3x4;
typedef struct {
    u8 pad00[0x10];
    s32 width;
    s32 height;
    u8 pad18[0x8];
    f32 fovDeg;
    f32 zNear;
    f32 zFar;
    f32 matrix[12];
} HalView;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    f32 fov;
    f32 cot;
} FovCache;
typedef struct {
    u32 width;
    u32 height;
    f32 aspect;
    u32 modeHeight;
} HalCtx;
typedef struct { f32 m[3][3]; f32 t[3]; } Mtx34;
typedef struct { s16 i[4][4]; s16 f[4][4]; } MtxFixed;
typedef struct { f32 m[3][3]; f32 t[3]; } Mat34;

extern u8 matrix_to_quat_nxt[4];
extern FovCache g_math_camera_fov_cache;
extern Vec3f k_math_unit_diagonal;
extern HalCtx coldtbl_ptr;

extern f64 fabs(f64);
extern f32 __sinf(f32);
extern void hal_MtxTransformPoint(void *, void *, Vec3f *);
extern void hal_MtxRotateVector(void *, void *, Vec3f *);
extern f32 __cosf(f32);
extern void hal_MtxMul(void *, void *, void *);
extern void hal_VecCross(f32 *, f32 *, f32 *);
extern f32 sqrtf(f32);

#define HALF_PI_F 1.5707963705062866f
#define INV_SQRT2_F 0.7071067690849304f
f32 math_scalar_util(f32 x) {
    f32 orig;
    u8 is_in_range;
    if (x > 0.999999f) {
        return HALF_PI_F;
    }
    if (x < -0.999999f) {
        return -HALF_PI_F;
    }
    is_in_range = (x < INV_SQRT2_F) && (x > -INV_SQRT2_F);
    if (!is_in_range) {
        orig = x;
        if (x < 0.0f) {
            if (orig >= 0.0f) x = 0.0f;
            x = -sqrtf(1.0f - (orig * orig));
        } else {
            if (orig < -0.999999f) x = 0.0f;
            x = sqrtf(1.0f - (orig * orig));
        }
    }
    if (!(x < 0.001f && x > -0.001f)) {
        f32 x2 = x * x;
        f32 x3 = x * x2;
        f32 x5 = x3 * x2;
        f32 x7 = x5 * x2;
        f32 x9 = x7 * x2;
        x = x + x3 * 0.16666667f + x5 * 0.075f + x7 * 0.04464286f + x9 * 0.047446f;
    }
    if (!is_in_range) {
        if (orig < 0.0f) {
            return -HALF_PI_F - x;
        }
        return HALF_PI_F - x;
    }
    return x;
}

#define PI_F 3.1415927410125732f
#define TWO_PI_F 6.2831854820251465f
f32 math_scalar_util_1(f32 x, f32 y) {
    f32 len = (x * x) + (y * y);
    f32 out;
    if (len > 0.0f) {
        f32 ny;
        len = sqrtf(len);
        ny = y / len;
        len = x / len;
        if (fabs((f64)len) < fabs((f64)ny)) {
            if (len >= 0.0f) {
                if (ny >= 0.0f) {
                    return math_scalar_util(len);
                }
                out = PI_F - math_scalar_util(len);
            } else if (ny >= 0.0f) {
                out = TWO_PI_F - math_scalar_util(-len);
            } else {
                out = math_scalar_util(-len) + PI_F;
            }
        } else if (len >= 0.0f) {
            if (ny >= 0.0f) {
                out = HALF_PI_F - math_scalar_util(ny);
            } else {
                out = math_scalar_util(-ny) + HALF_PI_F;
            }
        } else if (ny >= 0.0f) {
            out = math_scalar_util(ny) + 4.712389f;
        } else {
            out = 4.712389f - math_scalar_util(-ny);
        }
    } else {
        out = 0.0f;
    }
    return out;
}

void hal_MtxInverse(f32 *dst, f32 *src) {
    f32 c0 = src[4] * src[8] - src[7] * src[5];
    f32 c1 = -(src[3] * src[8] - src[6] * src[5]);
    f32 c2 = src[3] * src[7] - src[6] * src[4];
    f32 inv_det = 1.0f / (src[0] * c0 + src[1] * c1 + src[2] * c2);
    f32 neg_inv_det;

    dst[0] = inv_det * c0;
    dst[3] = inv_det * c1;
    dst[6] = inv_det * c2;
    neg_inv_det = -inv_det;
    dst[1] = neg_inv_det * (src[1] * src[8] - src[7] * src[2]);
    dst[4] = inv_det * (src[0] * src[8] - src[6] * src[2]);
    dst[7] = neg_inv_det * (src[0] * src[7] - src[6] * src[1]);
    dst[2] = inv_det * (src[1] * src[5] - src[4] * src[2]);
    dst[5] = neg_inv_det * (src[0] * src[5] - src[3] * src[2]);
    dst[8] = inv_det * (src[0] * src[4] - src[3] * src[1]);

    dst[9] = -src[9] * dst[0] - src[10] * dst[1] - src[11] * dst[2];
    dst[10] = -src[9] * dst[3] - src[10] * dst[4] - src[11] * dst[5];
    dst[11] = -src[9] * dst[6] - src[10] * dst[7] - src[11] * dst[8];
}

void quat_rotate_vector(f32 *q, f32 *v, f32 *out) {
    f32 tmp[4];
    tmp[0] = -(q[1] * v[0] + q[2] * v[1] + q[3] * v[2]);
    tmp[1] = q[0] * v[0] + q[2] * v[2] - q[3] * v[1];
    tmp[2] = q[0] * v[1] + q[3] * v[0] - q[1] * v[2];
    tmp[3] = q[0] * v[2] + q[1] * v[1] - q[2] * v[0];
    out[0] = q[0] * tmp[1] - tmp[0] * q[1] + tmp[3] * q[2] - tmp[2] * q[3];
    out[1] = q[0] * tmp[2] - tmp[0] * q[2] + tmp[1] * q[3] - tmp[3] * q[1];
    out[2] = q[0] * tmp[3] - tmp[0] * q[3] + tmp[2] * q[1] - tmp[1] * q[2];
}

void matrix_to_quat(F5Mat3x4 *mat, f32 *q) {
    f32 tr = mat->m[0][0] + mat->m[1][1] + mat->m[2][2];
    f32 s;
    if (tr > 0.0f) {
        s = sqrtf(tr + 1.0f);
        q[0] = s * 0.5f;
        s = 0.5f / s;
        q[1] = (mat->m[2][1] - mat->m[1][2]) * s;
        q[2] = (mat->m[0][2] - mat->m[2][0]) * s;
        q[3] = (mat->m[1][0] - mat->m[0][1]) * s;
    } else {
        u8 i = 0;
        u8 j;
        u8 k;
        f32 *qv = &q[1];
        if (mat->m[0][0] < mat->m[1][1]) {
            i = 1;
        }
        if (mat->m[i][i] < mat->m[2][2]) {
            i = 2;
        }
        j = matrix_to_quat_nxt[i];
        k = matrix_to_quat_nxt[j];
        s = sqrtf((mat->m[i][i] - (mat->m[j][j] + mat->m[k][k])) + 1.0f);
        qv[i] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (mat->m[k][j] - mat->m[j][k]) * s;
        qv[j] = (mat->m[j][i] + mat->m[i][j]) * s;
        qv[k] = (mat->m[k][i] + mat->m[i][k]) * s;
    }
}

#define DEG2RAD_F 0.01745329238474369f
void quat_slerp_step(f32 *q0, f32 *q1, f32 t, f32 *out) {
    f64 cosom = q0[1] * q1[1] + q0[2] * q1[2] + q0[3] * q1[3] + q0[0] * q1[0];
    f64 sclp, sclq;
    if ((1.0 + cosom) > 0.00001f) {
        if ((1.0 - cosom) > 0.00001f) {
            f64 omega = 1.5707963705062866f - math_scalar_util((f32)cosom);
            f64 sinom = sqrtf(1.0f - (f32)(cosom * cosom));
            sclp = __sinf((f32)((1.0f - t) * omega)) / sinom;
            sclq = __sinf((f32)(t * omega)) / sinom;
        } else {
            sclp = 1.0f - t;
            sclq = t;
        }
        out[1] = sclp * q0[1] + sclq * q1[1];
        out[2] = sclp * q0[2] + sclq * q1[2];
        out[3] = sclp * q0[3] + sclq * q1[3];
        out[0] = sclp * q0[0] + sclq * q1[0];
    } else {
        out[1] = -q0[2];
        out[2] = q0[1];
        out[3] = -q0[0];
        out[0] = q0[3];
        sclp = __sinf((1.0f - t) * 1.5707963705062866f);
        sclq = __sinf(t * 1.5707963705062866f);
        out[1] = sclp * q0[1] + sclq * out[1];
        out[2] = sclp * q0[2] + sclq * out[2];
        out[3] = sclp * q0[3] + sclq * out[3];
    }
}

s32 frustum_sphere_test(HalView *cam, void *m, void *center, f32 radius, f32 *outDepth) {
    Vec3f p;
    Vec3f axis;
    f32 k;
    f32 px, py;

    m = (m != NULL) ? m : (void *)&cam->matrix;
    hal_MtxTransformPoint(m, center, &p);
    if (outDepth != NULL) {
        *outDepth = p.z;
    }

    if (radius != 0.0f) {
        hal_MtxRotateVector(m, &k_math_unit_diagonal, &axis);
        radius *= sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
        if (!(p.x - radius < -125.0f) && !(p.y - radius < -125.0f) && !(p.z - radius < -125.0f) &&
            !(p.x + radius > 125.0f) && !(p.y + radius > 125.0f) && !(p.z + radius > 125.0f) &&
            (p.z + radius > 0.0f)) {
            if (p.z < cam->zNear) {
                p.z = cam->zNear;
            }
            if (p.z - radius < cam->zFar) {
                f32 bottom, left, right, top;

                if (cam->fovDeg == g_math_camera_fov_cache.fov) {
                    k = g_math_camera_fov_cache.cot / p.z;
                } else {
                    g_math_camera_fov_cache.fov = cam->fovDeg;
                    k = cam->fovDeg * 0.008726646f;
                    g_math_camera_fov_cache.cot = __cosf(k) / __sinf(k);
                    k = g_math_camera_fov_cache.cot / p.z;
                }
                radius *= k;
            px = p.x * k;
            py = p.y * k;
            right = ((f32)cam->width / (f32)cam->height) * ((f32)coldtbl_ptr.modeHeight / (f32)coldtbl_ptr.width) * coldtbl_ptr.aspect;
            bottom = -1.0f;
            top = 1.0f;
            left = -right;
            bottom -= py;
            left -= px;
            right -= px;
            top -= py;

                if (right < 0.0f) {
                    if (top < 0.0f) {
                        if (right * right + top * top < radius * radius) {
                            return 1;
                        }
                        return 0;
                    }
                    if (bottom > 0.0f) {
                        if (right * right + bottom * bottom < radius * radius) {
                            return 1;
                        }
                        return 0;
                    }
                    if (fabs((f64)right) < (f64)radius) {
                        return 1;
                    }
                    return 0;
                }
                if (left > 0.0f) {
                    if (top < 0.0f) {
                        if (left * left + top * top < radius * radius) {
                            return 1;
                        }
                        return 0;
                    }
                    if (bottom > 0.0f) {
                        if (left * left + bottom * bottom < radius * radius) {
                            return 1;
                        }
                        return 0;
                    }
                    if (left < radius) {
                        return 1;
                    }
                    return 0;
                }
                if (top < 0.0f) {
                    if (fabs((f64)top) < (f64)radius) {
                        return 1;
                    }
                    return 0;
                }
                if (bottom > 0.0f) {
                    if (bottom < radius) {
                        return 1;
                    }
                    return 0;
                }
                return 1;
            }
        }
        return 0;
    }

    if (!(p.x < -125.0f) && !(p.y < -125.0f) && !(p.z < -125.0f) &&
        !(p.x > 125.0f) && !(p.y > 125.0f) && !(p.z > 125.0f) &&
        (p.z > 0.0f)) {
        if (p.z < cam->zFar) {
        if (cam->fovDeg == g_math_camera_fov_cache.fov) {
                    k = g_math_camera_fov_cache.cot / p.z;
                } else {
                    g_math_camera_fov_cache.fov = cam->fovDeg;
                    k = cam->fovDeg * 0.008726646f;
                    g_math_camera_fov_cache.cot = __cosf(k) / __sinf(k);
                    k = g_math_camera_fov_cache.cot / p.z;
                }
        {
            f32 aspect;
            px = (p.x * k) / (((f32)cam->width / (f32)cam->height) * ((f32)coldtbl_ptr.modeHeight / (f32)coldtbl_ptr.width) * coldtbl_ptr.aspect);
            py = p.y * k;
            {
                s32 ret = 0;
                if (px > -1.0f && px < 1.0f && py > -1.0f && py < 1.0f) {
                    ret = 1;
                }
                return ret;
            }
        }
        }
    }
    return 0;
}

f32 float_fmod_wrap(f32 arg0, f32 arg1) {
    f32 temp_f0;

    temp_f0 = arg0 / arg1;
    return (temp_f0 - (f32) (s32) temp_f0) * arg1;
}

f32 math_acos_via_asin_complement(f32 x) {
    return 1.5707964f - math_scalar_util(x);
}

void hal_MtxIdentity(f32 *m) {
    m[0] = m[4] = m[8] = 1.0f;
    m[6] = m[7] = m[11] = m[3] = m[5] = m[10] = m[1] = m[2] = m[9] = 0.0f;
}

void vec3_add_inplace(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    (*(f32 *)((s8 *)(arg0) + (0x24))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x24))) + arg1);
    (*(f32 *)((s8 *)(arg0) + (0x28))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x28))) + arg2);
    (*(f32 *)((s8 *)(arg0) + (0x2C))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x2C))) + arg3);
}

void matrix_scale_mul(f32 *dst, f32 sx, f32 sy, f32 sz) {
    f32 m[12];
    m[0] = sx;
    m[4] = sy;
    m[8] = sz;
    m[6] = m[7] = m[11] = m[3] = m[5] = m[10] = m[1] = m[2] = m[9] = 0.0f;
    hal_MtxMul(m, dst, dst);
}

void sincos_rotate_buffer_scaled(f32 *dst, f32 deg) {
    f32 m[12];
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[4] = c;
    m[5] = -s;
    m[7] = s;
    m[8] = c;
    m[0] = 1.0f;
    m[3] = m[6] = m[10] = m[11] = m[1] = m[2] = m[9] = 0.0f;
    hal_MtxMul(m, dst, dst);
}

void rot_matrix_angle_neg_call(f32 *dst, f32 deg) {
    f32 m[12];
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[2] = s;
    m[0] = c;
    m[6] = -s;
    m[8] = c;
    m[4] = 1.0f;
    m[5] = m[7] = m[10] = m[11] = m[1] = m[3] = m[9] = 0.0f;
    hal_MtxMul(m, dst, dst);
}

void rot_matrix_angle_fill(f32 *dst, f32 deg) {
    f32 m[12];
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[0] = c;
    m[1] = -s;
    m[3] = s;
    m[4] = c;
    m[8] = 1.0f;
    m[6] = m[7] = m[10] = m[11] = m[2] = m[5] = m[9] = 0.0f;
    hal_MtxMul(m, dst, dst);
}

void cast_walk_rec_init_triple(f32 *m, f32 x, f32 y, f32 z) {
    m[9] = x;
    m[10] = y;
    m[11] = z;
    m[0] = m[4] = m[8] = 1.0f;
    m[6] = m[7] = m[3] = m[5] = m[1] = m[2] = 0.0f;
}

void hal_MtxSetScale(f32 *m, f32 sx, f32 sy, f32 sz) {
    m[0] = sx;
    m[4] = sy;
    m[8] = sz;
    m[6] = m[7] = m[11] = m[3] = m[5] = m[10] = m[1] = m[2] = m[9] = 0.0f;
}

void sincos_rotate_buffer_apply(f32 *m, f32 deg) {
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[4] = c;
    m[5] = -s;
    m[7] = s;
    m[8] = c;
    m[0] = 1.0f;
    m[3] = m[6] = m[10] = m[11] = m[1] = m[2] = m[9] = 0.0f;
}

void rot_matrix_angle_fill_b(f32 *m, f32 deg) {
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[2] = s;
    m[0] = c;
    m[6] = -s;
    m[8] = c;
    m[4] = 1.0f;
    m[5] = m[7] = m[10] = m[11] = m[1] = m[3] = m[9] = 0.0f;
}

void hal_MtxSetRotZ(f32 *m, f32 deg) {
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[0] = c;
    m[1] = -s;
    m[3] = s;
    m[4] = c;
    m[8] = 1.0f;
    m[6] = m[7] = m[10] = m[11] = m[2] = m[5] = m[9] = 0.0f;
}

void quat_from_cardinal_axis_angle(f32 *q, u8 axis_idx, f32 deg) {
    f32 z = 0.0f;
    f32 half;
    q[3] = z;
    q[2] = z;
    q[1] = z;
    half = deg * 0.008726646f;
    switch (axis_idx) {
    case AXIS_POS_X: q[1] = 1.0f; break;
    case AXIS_POS_Y: q[2] = 1.0f; break;
    case AXIS_POS_Z: q[3] = 1.0f; break;
    case AXIS_NEG_X: q[1] = -1.0f; break;
    case AXIS_NEG_Y: q[2] = -1.0f; break;
    case AXIS_NEG_Z: q[3] = -1.0f; break;
    }
    q[0] = __cosf(half);
    half = __sinf(half);
    q[1] *= half;
    q[2] *= half;
    q[3] *= half;
}

void drive_trig_pair_step(f32 *q, f32 *axis, f32 angle) {
    f32 half = angle * 0.008726646f;
    f32 len = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    if (half != 0.0f && len != 0.0f) {
        q[0] = __cosf(half);
        half = __sinf(half) / len;
        q[1] = axis[0] * half;
        q[2] = axis[1] * half;
        q[3] = axis[2] * half;
    } else {
        q[0] = 1.0f;
        q[1] = q[2] = q[3] = 0.0f;
    }
}

void quat_from_unit_axis_angle(void *arg0, void *arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f20;

    temp_f20 = arg2 * 0.008726646f;
    (*(f32 *)(arg0)) = __cosf(temp_f20);
    temp_f0 = __sinf(temp_f20);
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)(arg1)) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg1) + (4))) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) ((*(f32 *)((s8 *)(arg1) + (8))) * temp_f0);
}

void hal_QuatMul(f32 *a, f32 *b, f32 *out) {
    f32 cr[3];
    f32 *va = &a[1];
    f32 *vb = &b[1];
    f32 dot = va[0] * vb[0] + va[1] * vb[1] + va[2] * vb[2];
    out[0] = a[0] * b[0] - dot;
    hal_VecCross(cr, va, vb);
    out[1] = a[0] * b[1] + b[0] * a[1] + cr[0];
    out[2] = a[0] * b[2] + b[0] * a[2] + cr[1];
    out[3] = a[0] * b[3] + b[0] * a[3] + cr[2];
}

void quat_to_matrix_convert(f32 *q, f32 *m) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s;
    f32 ys = q[2] * s;
    f32 zs = q[3] * s;
    f32 wx = q[0] * xs;
    f32 wy = q[0] * ys;
    f32 wz = q[0] * zs;
    f32 xx = q[1] * xs;
    f32 xy = q[1] * ys;
    f32 xz = q[1] * zs;
    f32 yy = q[2] * ys;
    f32 zz = q[3] * zs;
    f32 yz = q[2] * zs;
    m[0] = 1.0f - (yy + zz);
    m[3] = xy + wz;
    m[6] = xz - wy;
    m[1] = xy - wz;
    m[4] = 1.0f - (xx + zz);
    m[7] = yz + wx;
    m[2] = xz + wy;
    m[5] = yz - wx;
    m[8] = 1.0f - (xx + yy);
    m[9] = m[10] = m[11] = 0.0f;
}

static inline void quat_to_mtx33(Mtx34 *dst, f32 *q) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s, ys = q[2] * s, zs = q[3] * s;
    f32 wx = q[0] * xs, wy = q[0] * ys, wz = q[0] * zs;
    f32 xx = q[1] * xs, xy = q[1] * ys, xz = q[1] * zs;
    f32 yy = q[2] * ys, zz = q[3] * zs, yz = q[2] * zs;
    f32 a00 = 1.0f - (yy + zz), a10 = xy + wz, a20 = xz - wy;
    f32 a01 = xy - wz, a11 = 1.0f - (xx + zz), a21 = yz + wx;
    f32 a02 = xz + wy, a12 = yz - wx, a22 = 1.0f - (xx + yy);
    dst->m[0][0] = a00; dst->m[1][0] = a10; dst->m[2][0] = a20;
    dst->m[0][1] = a01; dst->m[1][1] = a11; dst->m[2][1] = a21;
    dst->m[0][2] = a02; dst->m[1][2] = a12; dst->m[2][2] = a22;
    dst->t[0] = dst->t[1] = dst->t[2] = 0.0f;
}

void quat_to_matrix_convert_b(void *dst, f32 *q) {
    Mtx34 m;
    quat_to_mtx33(&m, q);
    hal_MtxMul(&m, dst, dst);
}

f32 vec3_length(void *arg0) {
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f4;

    temp_f0 = (*(f32 *)(arg0));
    temp_f4 = (*(f32 *)((s8 *)(arg0) + (4)));
    temp_f2 = (*(f32 *)((s8 *)(arg0) + (8)));
    return sqrtf((temp_f0 * temp_f0) + (temp_f4 * temp_f4) + (temp_f2 * temp_f2));
}

f32 hal_VecNormalize(f32 *v) {
    f32 len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] /= len;
    v[1] /= len;
    v[2] /= len;
    return len;
}

f32 hal_VecNormalizeTo(f32 *dst, f32 *src) {
    f32 len = sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
    dst[0] = src[0] / len;
    dst[1] = src[1] / len;
    dst[2] = src[2] / len;
    return len;
}

f32 three_component_dot_product(void *arg0, void *arg1) {
    return ((*(f32 *)(arg0)) * (*(f32 *)(arg1))) + ((*(f32 *)((s8 *)(arg0) + (4))) * (*(f32 *)((s8 *)(arg1) + (4)))) + ((*(f32 *)((s8 *)(arg0) + (8))) * (*(f32 *)((s8 *)(arg1) + (8))));
}

f32 hal_VecCross2D(void *arg0, void *arg1) {
    return ((*(f32 *)(arg0)) * (*(f32 *)((s8 *)(arg1) + (4)))) - ((*(f32 *)((s8 *)(arg0) + (4))) * (*(f32 *)(arg1)));
}

void mtx34_to_fixed_rsp(MtxFixed *dst, Mat34 *src) {
    s32 row, col, v;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            s32 idx = col * 8 + row * 2;
            v = (s32)(src->m[row][col] * 65536.0f);
            *(s16 *)((u8 *)dst + idx) = v >> 16;
            *(s16 *)((u8 *)dst + idx + 32) = v;
        }
        dst->i[3][row] = (v = (s32)(src->t[row] * 16777216.0f)) >> 16;
        dst->f[3][row] = v;
    }
    dst->f[2][3] = 0; dst->i[2][3] = 0;
    dst->f[1][3] = 0; dst->i[1][3] = 0;
    dst->f[0][3] = 0; dst->i[0][3] = 0;
    dst->i[3][3] = 1; dst->f[3][3] = 0;
}
