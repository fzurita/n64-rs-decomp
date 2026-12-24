/* @rodata_f32 0x3c8efa35=ovl0_D_80096134 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mat3x4;

extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);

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
