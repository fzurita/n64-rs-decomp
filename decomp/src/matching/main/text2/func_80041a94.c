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
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 r;
    f32 g;
    f32 b;
    u8 padC[2];
    u8 isBox;
    u8 padF;
    Vec3f pos;
    f32 radius;
} Light;

typedef struct {
    u8 pad0[0x3C];
    f32 ambR;
    f32 ambG;
    f32 ambB;
    Light *sun;
} WorldMap;

extern WorldMap D_80127990;

void func_80041a94(Color *arg0, Vec3f *arg1, Light **arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 r;
    f32 g;
    f32 b;
    f32 dist2;
    f32 atten;
    Light *light;

    atten = arg1->x * D_80127990.sun->pos.x + arg1->y * D_80127990.sun->pos.y + arg1->z * D_80127990.sun->pos.z;
    if (atten > 0.0f) {
        r = D_80127990.ambR + D_80127990.sun->r * atten;
        g = D_80127990.ambG + D_80127990.sun->g * atten;
        b = D_80127990.ambB + D_80127990.sun->b * atten;
    } else {
        r = D_80127990.ambR;
        g = D_80127990.ambG;
        b = D_80127990.ambB;
    }

    while ((light = *arg2++) != NULL) {
        if (light->isBox != 0) {
            dist2 = arg3 - light->pos.x;
            if (dist2 < 0.0f) {
                dist2 = -dist2;
            }
            atten = arg5 - light->pos.z;
            if (atten < 0.0f) {
                atten = -atten;
            }
            {
                f32 rad = light->radius;
                if (dist2 >= rad || atten >= rad) {
                    continue;
                }
                {
                    f32 t = (dist2 > atten) ? (dist2 / rad) : (atten / rad);
                    atten = sqrtf(1.0f - t);
                    if (((u32)light << 1) & 1U) {
                        f32 *q = (f32 *)arg1;
                        f32 z0 = q[0];
                        atten = (z0 + rad) + atten;
                    }
                    goto apply_atten;
                }
            }
        } else {
            f32 d;
            dist2 = arg3 - light->pos.x;
            atten = arg1->x * dist2;
            dist2 = dist2 * dist2;
            d = arg4 - light->pos.y;
            atten += arg1->y * d;
            dist2 += d * d;
            d = arg5 - light->pos.z;
            atten += arg1->z * d;
            dist2 += d * d;
            if (atten > 0.01f && dist2 < light->radius * light->radius) {
                if (dist2 < 0.0001f) {
                    r += light->r;
                    g += light->g;
                    b += light->b;
                } else {
                    atten = atten * ((1.0f / sqrtf(dist2)) - (1.0f / light->radius));
                apply_atten:
                    r += light->r * atten;
                    g += light->g * atten;
                    b += light->b * atten;
                }
            }
        }
    }

    if (r >= 256.0f) {
        arg0->r = 0xFF;
    } else if (r < 0.0f) {
        arg0->r = 0;
    } else {
        arg0->r = (u8)r;
    }
    if (g >= 256.0f) {
        arg0->g = 0xFF;
    } else if (g < 0.0f) {
        arg0->g = 0;
    } else {
        arg0->g = (u8)g;
    }
    if (b >= 256.0f) {
        arg0->b = 0xFF;
    } else if (b < 0.0f) {
        arg0->b = 0;
    } else {
        arg0->b = (u8)b;
    }
}
