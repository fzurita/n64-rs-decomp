typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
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
    f32 m[12];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    s32 width;
    s32 height;
    u8 pad18[4];
    s32 centerY;
    f32 fovDeg;
    u8 pad24[8];
    Matrix matrix;
} HalView;

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} ClearRect;

typedef struct {
    s32 count;
    ClearRect *rects;
} ClearList;

typedef struct {
    HalView *view;
    u8 pad4[0x10];
    ClearList *clear;
} DrawMsgArgs;

typedef struct {
    u8 pad0[0x4C];
    Vec3f t;
} InstNode;

typedef struct {
    u8 pad0[4];
    f32 domeScale;
    u8 pad8[8];
    f32 horizonY;
    f32 horizonR;
    InstNode *inst;
} SkyVars;

typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
} ObjFrame;

extern int abs(int);
extern void func_80013e38(Matrix *, Vec3f *, Vec3f *);
extern void func_80017e4c(Matrix *, f32, f32, f32);
extern void func_800181b4(Matrix *, f32);
extern f32 func_800188d0(Vec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern u16 func_8005fe50(void);
extern u16 func_8005fe60(void);

static inline s32 s_min(s32 a, s32 b) {
    return (a < b) ? a : b;
}

static inline s32 s_max(s32 a, s32 b) {
    return (a > b) ? a : b;
}

#define CLAMP(v, lo, hi) \
    if ((v) < (lo)) { \
        (v) = (lo); \
    } else if ((v) >= (hi)) { \
        (v) = (hi) - 1; \
    }

void func_80052d5c(DrawMsgArgs *arg0, SkyVars *arg1, ObjFrame *arg2) {
    Vec3f dir;
    Vec3f world;
    Vec3f v;
    Matrix m;
    Vec3f p[3];
    s32 marginY;
    s32 marginX;
    f32 radius;
    f32 len;
    s32 i;
    HalView *view;
    ClearRect *r;
    s32 w;
    s32 h;
    s32 halfW;
    s32 halfH;
    s32 x;
    s32 y;

    marginY = (u16)(func_8005fe60() / 30);
    marginX = (u16)(func_8005fe50() / 20);
    radius = sqrtf(arg1->horizonR * arg1->horizonR + arg1->horizonY * arg1->horizonY) * arg1->domeScale;

    dir.x = arg2->fwd.x;
    dir.y = 0.0f;
    dir.z = arg2->fwd.z;
    len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    if (len < 0.5f) {
        return;
    }

    dir.x /= len;
    dir.y = (arg1->horizonY / arg1->horizonR) / len;
    dir.z /= len;
    func_800188d0(&dir);
    dir.x *= radius;
    dir.y *= radius;
    dir.z *= radius;

    radius = arg0->view->fovDeg * 0.008726646f;
    len = __cosf(radius) / __sinf(radius);

    for (i = 0; i < 3; i++) {
        func_800181b4(&m, (i == 0) ? -25.0f : (i == 2) ? 25.0f : 0.0f);
        func_80017e4c(&m, arg1->inst->t.x, arg1->inst->t.y, arg1->inst->t.z);
        func_80013e38(&m, &dir, &world);
        func_80013e38(&arg0->view->matrix, &world, &v);
        p[i].x = ((v.x * len) / v.z) * 0.75f;
        p[i].y = (v.y * len) / v.z;
        p[i].z = v.z;
    }

    view = arg0->view;
    r = &arg0->clear->rects[arg0->clear->count];
    w = view->width;
    h = view->height;
    halfW = w / 2;
    x = (s32)((f32)halfW + (f32)halfW * p[1].x);
    halfH = h / 2;
    x = abs(x);
    y = (s32)((f32)halfH + (f32)halfH * p[1].y);

    if (fabs((f64)view->matrix.m[4]) > fabs((f64)view->matrix.m[3])) {
        s32 left;
        s32 right;
        s32 bottom;
        s32 top;

        if (x & 3) {
            x = (x + 4) & 0xFFFC;
        }
        top = view->centerY - halfH;
        left = (s32)((f32)y - (f32)x * ((p[1].y - p[0].y) / (p[1].x - p[0].x)));
        right = (s32)((f32)y + (f32)(w - x) * ((p[2].y - p[1].y) / (p[2].x - p[1].x)));
        bottom = view->centerY + halfH;
        if (p[0].x < p[2].x) {
            y -= marginY;
            CLAMP(y, top, bottom);
            right -= marginY;
            CLAMP(right, top, bottom);
            left -= marginY;
            CLAMP(left, top, bottom);
            marginY = bottom - arg0->view->height / 10;
            if (marginY < left) {
                left = marginY;
            }
            if (marginY < right) {
                right = marginY;
            }
            r[0].x0 = x;
            r[0].x1 = arg0->view->width - 1;
            r[0].y0 = s_min(right, y);
            r[0].y1 = bottom - 1;
            r[1].x0 = 0;
            r[1].x1 = x - 1;
            r[1].y0 = s_min(left, y);
            r[1].y1 = bottom - 1;
        } else {
            y += marginY;
            CLAMP(y, top, bottom);
            right += marginY;
            CLAMP(right, top, bottom);
            left += marginY;
            CLAMP(left, top, bottom);
            marginY = top + arg0->view->height / 10;
            if (left < marginY) {
                left = marginY;
            }
            if (right < marginY) {
                right = marginY;
            }
            r[0].x0 = x;
            r[0].x1 = arg0->view->width - 1;
            r[0].y0 = top;
            r[0].y1 = s_max(right, y);
            r[1].x0 = 0;
            r[1].x1 = x - 1;
            r[1].y0 = top;
            r[1].y1 = s_max(left, y);
        }
    } else {
        s32 atTop = (s32)((f32)x - (f32)y * ((p[1].x - p[0].x) / (p[1].y - p[0].y)));
        s32 atBottom = (s32)((f32)x + (f32)(h - y) * ((p[2].x - p[1].x) / (p[2].y - p[1].y)));

        if (p[0].y < p[2].y) {
            x += marginY;
            CLAMP(x, 0, w);
            atTop += marginX;
            CLAMP(atTop, 0, arg0->view->width);
            atBottom += marginX;
            CLAMP(atBottom, 0, arg0->view->width);
            if (x & 3) {
                x = (x + 4) & 0xFFFC;
            }
            if (atTop & 3) {
                atTop = (atTop + 4) & 0xFFFC;
            }
            if (atBottom & 3) {
                atBottom = (atBottom + 4) & 0xFFFC;
            }
            r[0].x0 = 0;
            r[0].x1 = s_max(atTop, x) - 1;
            r[0].y0 = 0;
            r[0].y1 = y;
            r[1].x0 = 0;
            r[1].x1 = s_max(atBottom, x) - 1;
            r[1].y0 = y + 1;
        } else {
            x -= marginY;
            CLAMP(x, 0, w);
            atTop -= marginX;
            CLAMP(atTop, 0, arg0->view->width);
            atBottom -= marginX;
            CLAMP(atBottom, 0, arg0->view->width);
            x &= 0xFFFC;
            atTop &= 0xFFFC;
            atBottom &= 0xFFFC;
            r[0].x0 = s_min(atTop, x);
            r[0].x1 = arg0->view->width - 1;
            r[0].y0 = 0;
            r[0].y1 = y;
            r[1].x0 = s_min(atBottom, x);
            r[1].x1 = arg0->view->width - 1;
            r[1].y0 = y + 1;
        }
        r[1].y1 = arg0->view->height - 1;
    }
    arg0->clear->count += 2;
}
