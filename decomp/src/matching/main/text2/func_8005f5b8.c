#include "f5_fpu_intrinsics.h"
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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z, r2; } Sphere;
typedef struct { u8 *f_0x0; } UnkObj;

extern Sphere *func_8005f898(UnkObj *, u8 *, Vec3 *, Vec3 *);

f32 func_8005f5b8(UnkObj *arg0, Vec3 *arg1, Vec3 *arg2) {
    Sphere *s = func_8005f898(arg0, arg0->f_0x0 + 0x48, arg1, arg2);
    f32 dx, dy, dz;
    f32 dotx, doty, dotz, dot;
    f32 dx2, dy2, dz2, d2;
    f32 lx2, ly2, lz2, l2;
    f32 disc, len, ret;
    if (s == NULL) {
        ret = -1.0f;
    } else {
        dx = s->x - arg1->x;
        dotx = dx * arg2->x;
        dx2 = dx * dx;
        lx2 = arg2->x * arg2->x;
        dy = s->y - arg1->y;
        doty = dy * arg2->y;
        dy2 = dy * dy;
        ly2 = arg2->y * arg2->y;
        do { dz = s->z - arg1->z; } while (0);
        dotz = dz * arg2->z;
        dz2 = dz * dz;
        lz2 = arg2->z * arg2->z;
        dot = (dotx + doty) + dotz;
        d2 = dx2 + dy2 + dz2;
        l2 = lx2 + ly2 + lz2;
        disc = (s->r2 - d2) + (dot * dot) / l2;
        do { len = sqrtf(l2); } while (0);
        dot = dot / len - sqrtf(disc);
        ret = dot / len;
        if ((((u32)arg1) << 1) & 1U) { arg1->x = disc; dotz = arg1->y; arg1->y = dotz; do { arg1->z = doty; } while (0); }
    }
    return ret;
}
