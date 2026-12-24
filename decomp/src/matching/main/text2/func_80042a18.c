typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 r;
    f32 g;
    f32 b;
    f32 fC;
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} Light;

void func_80042a18(u8 *arg0, Vec3f *arg1, Light **arg2, u8 *arg3, f32 arg4, f32 arg5, f32 arg6) {
    Light *light;
    f32 r;
    f32 g;
    f32 b;

    r = arg3[0];
    g = arg3[1];
    b = arg3[2];

    while ((light = *arg2++) != NULL) {
        f32 distSq;
        f32 dot;
        f32 d;

        distSq = arg4 - light->x;
        dot = arg1->x * distSq;
        distSq = distSq * distSq;

        d = arg5 - light->y;
        dot += arg1->y * d;
        distSq += d * d;

        d = arg6 - light->z;
        dot += arg1->z * d;
        distSq += d * d;

        if (dot > 0.01f) {
            f32 rad = light->radius;
            if (distSq < rad * rad) {
                if (distSq < 0.0001f) {
                    r += light->r;
                    g += light->g;
                    b += light->b;
                } else {
                    dot *= (1.0f / sqrtf(distSq)) - (1.0f / rad);
                    r += light->r * dot;
                    g += light->g * dot;
                    b += light->b * dot;
                }
            }
        }
    }

    if (r >= 256.0f) {
        arg0[0] = 255;
    } else if (r < 0.0f) {
        arg0[0] = 0;
    } else {
        arg0[0] = (u8)r;
    }

    if (g >= 256.0f) {
        arg0[1] = 255;
    } else if (g < 0.0f) {
        arg0[1] = 0;
    } else {
        arg0[1] = (u8)g;
    }

    if (b >= 256.0f) {
        arg0[2] = 255;
    } else if (b < 0.0f) {
        arg0[2] = 0;
    } else {
        arg0[2] = (u8)b;
    }
}
