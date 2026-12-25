/* Merged Pure-C TU: ovl0/rs3d/camera_modes (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mat3x4;
typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    f32 s;
    f32 c;
} SinCos;

extern f32 func_80016ce0(f32);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern double fabs(double);
extern f32 func_80017dc0(f32, f32);
extern f32 __cosf(f32);
extern f32 __sinf(f32);

void ovl0_func_8009ae20(f32 *mtx, Vec3f *pos, Vec3f *rot) {
    extern f32 func_800188a4(Vec3f *);

    Vec3f fwd;
    Vec3f up;
    Vec3f right;
    Vec3f proj;
    Vec3f perp;
    f32 len;
    f32 len2;
    f32 dot;

    pos->x = mtx[9];
    pos->y = mtx[10];
    pos->z = mtx[11];

    fwd.x = mtx[2];
    fwd.y = mtx[5];
    fwd.z = mtx[8];

    up.x = mtx[1];
    up.y = mtx[4];
    up.z = mtx[7];

    right.x = mtx[0];
    right.y = mtx[3];
    right.z = mtx[6];

    proj.x = fwd.x;
    proj.y = 0.0f;
    proj.z = fwd.z;
    len = func_800188a4(&proj);

    if (len < 0.001f) {
        dot = 90.0f - func_80016ce0(-right.x) * 57.29578f;
        if ((right.z > 0.0f) == (fwd.y > 0.0f)) {
            dot = -dot;
        }
        rot->z = dot;
        rot->x = 0.0f;
    } else {
        dot = 90.0f - func_80016ce0(proj.z / len) * 57.29578f;
        if (fwd.x > 0.0f) {
            dot = -dot;
        }
        rot->x = dot;
    }

    if (len < 0.001f) {
        rot->y = 90.0f;
    } else {
        dot = func_80018960(&proj, &fwd) / len;
        if (dot >= 1.0f) {
            rot->y = 0.0f;
        } else {
            dot = 90.0f - func_80016ce0(dot) * 57.29578f;
            rot->y = dot;
        }
    }

    if (fwd.y < 0.0f) {
        rot->y = -rot->y;
    }

    perp.x = proj.z;
    perp.y = 0.0f;
    perp.z = -proj.x;
    len2 = func_800188a4(&perp);

    if ((f64)len >= 0.001) {
        dot = func_80018960(&perp, &right) / len2;
        if (dot >= 1.0f) {
            rot->z = 0.0f;
        } else if (dot <= -1.0f) {
            rot->z = 180.0f;
        } else {
            rot->z = 90.0f - func_80016ce0(dot) * 57.29578f;
        }
        if (right.y > 0.0f) {
            rot->z = -rot->z;
        }
    }
}

static __inline__ void f5_sincosf(f32 a, f32 *s, f32 *c) {
    *c = func_80025000(a);
    *s = func_8002b2e0(a);
}

void ovl0_func_8009b110(Mat3x4 *arg0, Vec3f *arg1, Vec3f *arg2) {
    f32 sx, cx, sy, cy, sz, cz;
    f32 ax, ay, az;
    f32 cxcz, cxsz, sxcz, sxsz;

    arg0->pos.x = arg1->x;
    arg0->pos.y = arg1->y;
    arg0->pos.z = arg1->z;
    ax = arg2->x * 0.017453292f;
    ay = arg2->y * 0.017453292f;
    az = arg2->z;
    f5_sincosf(ax, &sx, &cx);
    f5_sincosf(ay, &sy, &cy);
    f5_sincosf(az * 0.017453292f, &sz, &cz);
    cxcz = cx * cz;
    cxsz = cx * sz;
    sxcz = sx * cz;
    sxsz = sx * sz;
    arg0->m[1][2] = sy;
    arg0->m[0][0] = cxcz - sxsz * sy;
    arg0->m[1][0] = -sz * cy;
    {
        f32 p1 = cxsz * sy;
        arg0->m[0][2] = -sx * cy;
        arg0->m[2][2] = cx * cy;
        {
            f32 p2 = sxcz * sy;
            arg0->m[1][1] = cz * cy;
            arg0->m[2][0] = sxcz + p1;
            arg0->m[0][1] = cxsz + p2;
            arg0->m[2][1] = sxsz - cxcz * sy;
        }
    }
}

static __inline__ f32 lerp_angle(f32 a, f32 b, f32 t) {
    f32 res;
    if ((a >= 0.0f && b >= 0.0f) || (a <= 0.0f && b <= 0.0f)) {
        a += 180.0f;
        b += 180.0f;
        res = (a + (b - a) * t) - 180.0f;
    } else {
        f32 d = (f32)(fabs(a) + fabs(b));
        f32 step;
        if (d < 180.0f) {
            step = d * t;
        } else {
            step = (360.0f - d) * t;
        }
        if (a > 0.0f) {
            if (d <= 180.0f) {
                res = a - step;
            } else {
                res = a + step;
            }
        } else {
            if (d <= 180.0f) {
                res = a + step;
            } else {
                res = a - step;
            }
        }
    }
    return func_80017dc0(res + 180.0f, 360.0f) - 180.0f;
}

void ovl0_func_8009b26c(Vec3f *arg0, Vec3f *arg1, f32 arg2, Vec3f *arg3) {
    arg3->x = lerp_angle(arg0->x, arg1->x, arg2);
    arg3->y = lerp_angle(arg0->y, arg1->y, arg2);
    arg3->z = lerp_angle(arg0->z, arg1->z, arg2);
}

void ovl0_func_8009b62c(Vec3 *arg0) {
    extern f32 func_800188a4(Vec3 *);

    f32 temp_f0;

    temp_f0 = func_800188a4(arg0);
    if (temp_f0 >= 0.0001f) {
        arg0->x /= temp_f0;
        arg0->y /= temp_f0;
        arg0->z /= temp_f0;
    }
}

void ovl0_func_8009b690(void *arg0, f32 arg1, void *arg2) {
    (*(f32 *)(arg0)) = (f32) ((*(f32 *)(arg2)) * arg1);
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg2) + (4))) * arg1);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg2) + (8))) * arg1);
}

void ovl0_func_8009b6bc(void *arg0, void *arg1, f32 arg2, void *arg3) {
    (*(f32 *)(arg0)) = (f32) ((*(f32 *)(arg1)) + ((*(f32 *)(arg3)) * arg2));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg1) + (4))) + ((*(f32 *)((s8 *)(arg3) + (4))) * arg2));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg1) + (8))) + ((*(f32 *)((s8 *)(arg3) + (8))) * arg2));
}

void ovl0_func_8009b700(f32 *out, f32 rx, f32 ry, f32 rz) {
    SinCos a, b, c;
    f32 radx, rady, radz;
    f32 cxcz, cxsz, sxcz, sxsz;
    f32 m0, m1, m2, m3, m4, m5, m6, m7, m8;
    f32 t0, t6, t1, t7;

    radx = rx * 0.017453292f;
    a.c = __cosf(radx);
    a.s = __sinf(radx);

    rady = ry * 0.017453292f;
    b.c = __cosf(rady);
    b.s = __sinf(rady);

    radz = rz * 0.017453292f;
    c.c = __cosf(radz);
    c.s = __sinf(radz);

    cxcz = a.c * c.c;
    cxsz = a.c * c.s;
    sxcz = a.s * c.c;
    sxsz = a.s * c.s;

    m5 = b.s;
    t0 = sxsz * b.s;
    m3 = -c.s * b.c;
    t6 = cxsz * b.s;
    m2 = -a.s * b.c;
    m8 = a.c * b.c;
    t1 = sxcz * b.s;
    m4 = c.c * b.c;
    t7 = cxcz * b.s;
    m0 = cxcz - t0;
    m6 = sxcz + t6;
    m1 = cxsz + t1;
    m7 = sxsz - t7;

    out[5] = m5;
    out[3] = m3;
    out[2] = m2;
    out[8] = m8;
    out[4] = m4;
    out[0] = m0;
    out[6] = m6;
    out[1] = m1;
    out[7] = m7;
}

void ovl0_func_8009b84c(Mat3x4 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sx, cx, sy, cy, sz, cz;
    f32 cxcz, cxsz, sxcz, sxsz;

    arg0->pos.x = 0.0f;
    arg0->pos.y = 0.0f;
    arg0->pos.z = 0.0f;
    f5_sincosf(arg1 * 0.017453292f, &sx, &cx);
    f5_sincosf(arg2 * 0.017453292f, &sy, &cy);
    f5_sincosf(arg3 * 0.017453292f, &sz, &cz);
    cxcz = cx * cz;
    cxsz = cx * sz;
    sxcz = sx * cz;
    sxsz = sx * sz;
    arg0->m[1][2] = sy;
    arg0->m[0][0] = cxcz - sxsz * sy;
    arg0->m[1][0] = -sz * cy;
    {
        f32 p1 = cxsz * sy;
        arg0->m[0][2] = -sx * cy;
        arg0->m[2][2] = cx * cy;
        {
            f32 p2 = sxcz * sy;
            arg0->m[1][1] = cz * cy;
            arg0->m[2][0] = sxcz + p1;
            arg0->m[0][1] = cxsz + p2;
            arg0->m[2][1] = sxsz - cxcz * sy;
        }
    }
}
