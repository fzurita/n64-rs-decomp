/* @rodata_f32 0x3c8efa35=ovl0_D_80096194 */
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
