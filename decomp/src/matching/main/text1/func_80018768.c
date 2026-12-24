typedef float f32;
extern void func_80013c14(void *, void *, void *);

typedef struct { f32 m[3][3]; f32 t[3]; } Mtx34;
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
void func_80018768(void *dst, f32 *q) {
    Mtx34 m;
    quat_to_mtx33(&m, q);
    func_80013c14(&m, dst, dst);
}
