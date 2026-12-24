/* @rodata_f32 0xc2fa0000=D_80000874,D_80000898 0x42fa0000=D_80000878,D_8000089c 0x3c0efa35=D_8000087c,D_800008a0 0xbf800000=D_80000890,D_800008b8 0x3f800000=D_80000894,D_800008bc */
/* @rodata_f64 0x41f0000000000000=D_80000880,D_80000888,D_800008a8,D_800008b0 */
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
#include "f5_fpu_intrinsics.h"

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

extern void func_80013e38(void *, void *, Vec3f *);
extern void func_80013ef4(void *, void *, Vec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern f64 fabs(f64);

extern FovCache D_8002e7d4;
extern Vec3f D_8002e7dc;
extern HalCtx D_8010c430;

s32 func_8001780c(HalView *cam, void *m, void *center, f32 radius, f32 *outDepth) {
    Vec3f p;
    Vec3f axis;
    f32 k;
    f32 px, py;

    m = (m != NULL) ? m : (void *)&cam->matrix;
    func_80013e38(m, center, &p);
    if (outDepth != NULL) {
        *outDepth = p.z;
    }

    if (radius != 0.0f) {
        func_80013ef4(m, &D_8002e7dc, &axis);
        radius *= sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
        if (!(p.x - radius < -125.0f) && !(p.y - radius < -125.0f) && !(p.z - radius < -125.0f) &&
            !(p.x + radius > 125.0f) && !(p.y + radius > 125.0f) && !(p.z + radius > 125.0f) &&
            (p.z + radius > 0.0f)) {
            if (p.z < cam->zNear) {
                p.z = cam->zNear;
            }
            if (p.z - radius < cam->zFar) {
                f32 bottom, left, right, top;

                if (cam->fovDeg == D_8002e7d4.fov) {
                    k = D_8002e7d4.cot / p.z;
                } else {
                    D_8002e7d4.fov = cam->fovDeg;
                    k = cam->fovDeg * 0.008726646f;
                    D_8002e7d4.cot = __cosf(k) / __sinf(k);
                    k = D_8002e7d4.cot / p.z;
                }
                radius *= k;
            px = p.x * k;
            py = p.y * k;
            right = ((f32)cam->width / (f32)cam->height) * ((f32)D_8010c430.modeHeight / (f32)D_8010c430.width) * D_8010c430.aspect;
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
        if (cam->fovDeg == D_8002e7d4.fov) {
                    k = D_8002e7d4.cot / p.z;
                } else {
                    D_8002e7d4.fov = cam->fovDeg;
                    k = cam->fovDeg * 0.008726646f;
                    D_8002e7d4.cot = __cosf(k) / __sinf(k);
                    k = D_8002e7d4.cot / p.z;
                }
        {
            f32 aspect;
            px = (p.x * k) / (((f32)cam->width / (f32)cam->height) * ((f32)D_8010c430.modeHeight / (f32)D_8010c430.width) * D_8010c430.aspect);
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
