/* Merged Pure-C TU: main/engine/sys/collision_2 (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 m[3][3];
    Vec3 t;
} Mtx34;
typedef struct ColNode {
    u32 pad00[2];
    F5_PTR_CELL(struct ColNode) parent;
    u32 pad0C[4];
    Mtx34 local; /* +0x1C */
} ColNode;
typedef struct {
    u8 type;
    u8 nodeIdx;
    u16 pad02;
    Vec3 min; /* +0x04 */
    Vec3 max; /* +0x10 (for cyl: max.x=height, max.y=radSq) */
} ColShape;
typedef struct {
    u8 pad00[0x28];
    F5_PTR_CELL(u8) parts;
    u8 pad2C[0x2C];
    F5_PTR_CELL(ColShape) shapes;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad04[0x08];
    ColNode nodes[1]; /* +0x0C, nodes[0].local at +0x28 */
} ModelInst;
typedef struct {
    Vec3 hitPos;   /* 0x00 */
    Vec3 normal;   /* 0x0C */
    f32 t;         /* 0x18 */
    f32 dist;      /* 0x1C */
    f32 volume;    /* 0x20 */
    F5_PTR_CELL(u8) partName;  /* 0x24 */
} RayHit;
typedef struct { Vec3 center; f32 r2; } Sphere;
typedef struct { u8 pad_0x00[0x48]; u8 boundSphere[0x10]; F5_PTR_CELL(void) shapes; } ColDef;
typedef struct { F5_PTR_CELL(ColDef) def; } ColObj;
typedef struct { f32 x, y, z, r2; } ColSphere;
typedef struct { F5_PTR_CELL(u8) def; } ColInstRaw;

extern void hal_MtxMul(Mtx34 *, Mtx34 *, Mtx34 *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern void *coll_SphereRayAsm(void *, void *, Vec3 *, Vec3 *);

static __inline__ Mtx34 *Object_GetWorldMatrix(ColNode *n, Mtx34 *scratch) {
    u32 depth = 0;
    Mtx34 *acc;
    Mtx34 *out;
    if (F5_PTR_GET(n->parent, struct ColNode) == NULL) {
        return &n->local;
    }
    acc = &n->local;
    while ((n = F5_PTR_GET(n->parent, struct ColNode)) != NULL) {
        depth++;
        out = scratch + (depth & 1);
        hal_MtxMul(&n->local, acc, out);
        acc = out;
    }
    return out;
}

s32 coll_ray_vs_model_prims(ModelInst *inst, Vec3 *origin, Vec3 *dir, RayHit *hit) {
    Mtx34 mtxBuf[2];
    f32 pMin[4];
    f32 pMax[4];
    s32 curNode = 0;
    ColShape *shape = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->shapes, ColShape);
    Mtx34 *mtx = &inst->nodes[0].local;
    f32 ax, ay, az;
    f32 d, tMin, tMax, v;
    s32 face;

    while (shape->nodeIdx != 0xFF) {
        if (shape->nodeIdx != curNode) {
            curNode = shape->nodeIdx;
            mtx = Object_GetWorldMatrix(&inst->nodes[curNode], mtxBuf);
        }
        if (shape->type == 0) {
            hal_MtxTransformPoint(mtx, &shape->min, (Vec3 *)pMin);
            pMin[0] -= origin->x;
            pMin[1] -= origin->y;
            pMin[2] -= origin->z;
            hal_MtxTransformPoint(mtx, &shape->max, (Vec3 *)pMax);
            pMax[0] -= origin->x;
            pMax[1] -= origin->y;
            pMax[2] -= origin->z;

            az = 1.0f / sqrtf(mtx->m[0][0] * mtx->m[0][0] + mtx->m[1][0] * mtx->m[1][0] + mtx->m[2][0] * mtx->m[2][0]);
            ax = mtx->m[0][0] * az;
            ay = mtx->m[1][0] * az;
            az = az * mtx->m[2][0];
            d = ax * dir->x + ay * dir->y + az * dir->z;
            if (d != 0.0f) {
                if (d >= 0.0f) {
                    tMin = (ax * pMin[0] + ay * pMin[1] + az * pMin[2]) / d;
                    tMax = (ax * pMax[0] + ay * pMax[1] + az * pMax[2]) / d;
                    face = 0;
                } else {
                    tMax = (ax * pMin[0] + ay * pMin[1] + az * pMin[2]) / d;
                    tMin = (ax * pMax[0] + ay * pMax[1] + az * pMax[2]) / d;
                    face = 3;
                }
            } else {
                v = ax * pMin[0] + ay * pMin[1] + az * pMin[2];
                d = ax * pMax[0] + ay * pMax[1] + az * pMax[2];
                if ((v >= 0.0f && d >= 0.0f) || (v < 0.0f && d < 0.0f)) {
                    goto next_shape;
                }
                tMax = 10000.0f;
                tMin = -10000.0f;
                face = (dir->y != 0.0f) ? 1 : 2;
            }

            az = 1.0f / sqrtf(mtx->m[0][1] * mtx->m[0][1] + mtx->m[1][1] * mtx->m[1][1] + mtx->m[2][1] * mtx->m[2][1]);
            ax = mtx->m[0][1] * az;
            ay = mtx->m[1][1] * az;
            az = az * mtx->m[2][1];
            d = ax * dir->x + ay * dir->y + az * dir->z;
            if (d != 0.0f) {
                if (d >= 0.0f) {
                    v = (ax * pMin[0] + ay * pMin[1] + az * pMin[2]) / d;
                    if (tMin < v) {
                        tMin = v;
                        face = 1;
                    }
                    d = (ax * pMax[0] + ay * pMax[1] + az * pMax[2]) / d;
                    if (d < tMax) {
                        tMax = d;
                    }
                } else {
                    v = (ax * pMin[0] + ay * pMin[1] + az * pMin[2]) / d;
                    if (v < tMax) {
                        tMax = v;
                    }
                    d = (ax * pMax[0] + ay * pMax[1] + az * pMax[2]) / d;
                    if (tMin < d) {
                        tMin = d;
                        face = 4;
                    }
                }
                if (tMax < tMin) {
                    goto next_shape;
                }
            } else {
                v = ax * pMin[0] + ay * pMin[1] + az * pMin[2];
                d = ax * pMax[0] + ay * pMax[1] + az * pMax[2];
                if ((v >= 0.0f && d >= 0.0f) || (v < 0.0f && d < 0.0f)) {
                    goto next_shape;
                }
            }

            az = 1.0f / sqrtf(mtx->m[0][2] * mtx->m[0][2] + mtx->m[1][2] * mtx->m[1][2] + mtx->m[2][2] * mtx->m[2][2]);
            ax = mtx->m[0][2] * az;
            ay = mtx->m[1][2] * az;
            az = az * mtx->m[2][2];
            d = ax * dir->x + ay * dir->y + az * dir->z;
            if (d != 0.0f) {
                if (d >= 0.0f) {
                    v = (ax * pMin[0] + ay * pMin[1] + az * pMin[2]) / d;
                    if (tMin < v) {
                        tMin = v;
                        face = 2;
                    }
                    d = (ax * pMax[0] + ay * pMax[1] + az * pMax[2]) / d;
                    if (d < tMax) {
                        tMax = d;
                    }
                } else {
                    v = (ax * pMin[0] + ay * pMin[1] + az * pMin[2]) / d;
                    if (v < tMax) {
                        tMax = v;
                    }
                    d = (ax * pMax[0] + ay * pMax[1] + az * pMax[2]) / d;
                    if (tMin < d) {
                        tMin = d;
                        face = 5;
                    }
                }
            } else {
                v = ax * pMin[0] + ay * pMin[1] + az * pMin[2];
                d = ax * pMax[0] + ay * pMax[1] + az * pMax[2];
                if ((v >= 0.0f && d >= 0.0f) || (v < 0.0f && d < 0.0f)) {
                    goto next_shape;
                }
            }

            if (!(tMin < tMax) || !(tMin <= 1.0f) || !(tMax >= 0.0f)) {
                goto next_shape;
            }
            if (hit != NULL) {
                if (tMin < 0.0f) {
                    tMin = 0.0f;
                    hal_VecNormalizeTo(&hit->normal, dir);
                    hit->hitPos = *origin;
                    hit->dist = 0.0f;
                    hit->t = 0.0f;
                } else {
                    if (face >= 3) {
                        face -= 3;
                        az = -1.0f / sqrtf(mtx->m[0][face] * mtx->m[0][face] + mtx->m[1][face] * mtx->m[1][face] + mtx->m[2][face] * mtx->m[2][face]);
                    } else {
                        az = 1.0f / sqrtf(mtx->m[0][face] * mtx->m[0][face] + mtx->m[1][face] * mtx->m[1][face] + mtx->m[2][face] * mtx->m[2][face]);
                    }
                    hit->normal.x = mtx->m[0][face] * az;
                    hit->normal.y = mtx->m[1][face] * az;
                    hit->normal.z = mtx->m[2][face] * az;
                    hit->t = tMin;
                    hit->hitPos.x = origin->x + dir->x * tMin;
                    hit->hitPos.y = origin->y + dir->y * tMin;
                    hit->hitPos.z = origin->z + dir->z * tMin;
                }
                hit->dist = tMin * sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
                pMin[0] = (shape->max.x - shape->min.x) * sqrtf(mtx->m[0][0] * mtx->m[0][0] + mtx->m[1][0] * mtx->m[1][0] + mtx->m[2][0] * mtx->m[2][0]);
                pMin[1] = (shape->max.y - shape->min.y) * sqrtf(mtx->m[0][1] * mtx->m[0][1] + mtx->m[1][1] * mtx->m[1][1] + mtx->m[2][1] * mtx->m[2][1]);
                pMin[2] = (shape->max.z - shape->min.z) * sqrtf(mtx->m[0][2] * mtx->m[0][2] + mtx->m[1][2] * mtx->m[1][2] + mtx->m[2][2] * mtx->m[2][2]);
                hit->volume = pMin[0] * pMin[1] * pMin[2];
find_part:
                F5_PTR_SET(hit->partName, u8, NULL);
                {
                    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->parts, u8);
                    if (p != NULL) {
                        while (*p != 0) {
                            if (p[9] == curNode) {
                                F5_PTR_SET(hit->partName, u8, p);
                                break;
                            }
                            p += 0xA;
                        }
                    }
                }
                return 1;
            }
            return 1;
        } else if (shape->type == 1) {
            hal_MtxTransformPoint(mtx, &shape->min, (Vec3 *)pMax);
            pMin[0] = pMax[0] - origin->x;
            pMin[1] = pMax[1] - origin->y;
            pMin[2] = pMax[2] - origin->z;
            az = shape->max.y * (mtx->m[0][0] * mtx->m[0][0] + mtx->m[1][0] * mtx->m[1][0] + mtx->m[2][0] * mtx->m[2][0]);
            ay = sqrtf(mtx->m[0][1] * mtx->m[0][1] + mtx->m[1][1] * mtx->m[1][1] + mtx->m[2][1] * mtx->m[2][1]);
            ay = pMin[1] + shape->max.x * ay;
            if (dir->y != 0.0f) {
                v = pMin[1] / dir->y;
                d = ay / dir->y;
                if (v < d) {
                    tMin = v;
                    tMax = d;
                } else {
                    tMin = d;
                    tMax = v;
                }
                if (tMin > 0.0f && tMin < 1.0f) {
                    f32 dx2;
                    ax = pMin[0] - dir->x * tMin;
                    dx2 = ax * ax;
                    ay = pMin[2] - dir->z * tMin;
                    ax = dx2 + ay * ay;
                    if (ax < az) {
                        if (hit != NULL) {
                            hit->t = tMin;
                            hit->hitPos.x = origin->x + dir->x * tMin;
                            hit->hitPos.y = origin->y + dir->y * tMin;
                            hit->hitPos.z = origin->z + dir->z * tMin;
                            hit->normal.x = 0.0f;
                            hit->normal.z = 0.0f;
                            hit->normal.y = (dir->y < 0.0f) ? -1.0f : 1.0f;
                            hit->dist = tMin * sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
                            goto cyl_vol;
                        }
                        return 1;
                    }
                }
            } else {
                if (pMin[1] > 0.0f || ay < 0.0f) {
                    goto next_shape;
                }
                tMin = -1000.0f;
                tMax = 1000.0f;
            }
            v = pMin[0] * dir->x + pMin[2] * dir->z;
            d = pMin[0] * pMin[0] + pMin[2] * pMin[2];
            if (d < az && pMin[1] < 0.0f && ay >= 0.0f) {
                if (hit != NULL) {
                    hit->dist = 0.0f;
                    hit->t = 0.0f;
                    hit->hitPos = *origin;
                    hit->normal.x = pMin[0];
                    hit->normal.z = pMin[2];
                    hit->normal.y = 0.0f;
                    hal_VecNormalize(&hit->normal);
                    hit->volume = az * 3.1415927f * (ay - pMin[1]);
                    goto find_part;
                }
                return 1;
            }
            if (az < d && v < 0.0f) {
                goto next_shape;
            }
            ax = dir->x * dir->x + dir->z * dir->z;
            if (ax == 0.0f) {
                goto next_shape;
            }
            d = (az - d) + (v * v) / ax;
            if (!(d > 0.0f)) {
                goto next_shape;
            }
            {
                ax = sqrtf(ax);
                ay = sqrtf(d);
                v = ((v / ax) - ay) / ax;
                if (!(v >= 0.0f) || !(v < 1.0f) || !(tMin < v) || !(v < tMax)) {
                    goto next_shape;
                }
                if (hit != NULL) {
                    hit->t = v;
                    hit->hitPos.x = origin->x + dir->x * v;
                    hit->hitPos.y = origin->y + dir->y * v;
                    hit->hitPos.z = origin->z + dir->z * v;
                    hit->normal.x = pMax[0] - hit->hitPos.x;
                    hit->normal.y = 0.0f;
                    hit->normal.z = pMax[2] - hit->hitPos.z;
                    hal_VecNormalize(&hit->normal);
                    hit->dist = v * sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
cyl_vol:
                    hit->volume = az * 3.1415927f * shape->max.x * sqrtf(mtx->m[0][1] * mtx->m[0][1] + mtx->m[1][1] * mtx->m[1][1] + mtx->m[2][1] * mtx->m[2][1]);
                    goto find_part;
                }
                return 1;
            }
        } else {
            break;
        }
next_shape:
        shape++;
    }
    return 0;
}

s32 coll_ray_vs_model(ColObj *arg0, Vec3 *arg1, Vec3 *arg2, RayHit *arg3) {
    Sphere *s;
    f32 dx, dy, dz;
    f32 dot, dd, aa;
    f32 len;

    s = coll_SphereRayAsm(arg0, F5_PTR_GET(arg0->def, ColDef)->boundSphere, arg1, arg2);
    if (s != NULL) {
        if (F5_PTR_GET(F5_PTR_GET(arg0->def, ColDef)->shapes, void) == NULL) {
            if (arg3 != NULL) {
                dx = s->center.x - arg1->x;
                dy = s->center.y - arg1->y;
                dz = s->center.z - arg1->z;
                dot = dx * arg2->x + dy * arg2->y + dz * arg2->z;
                dd = dx * dx + dy * dy + dz * dz;
                aa = arg2->x * arg2->x + arg2->y * arg2->y + arg2->z * arg2->z;
                len = sqrtf(aa);
                dd = s->r2 - dd + (dot * dot) / aa;
                dot = dot / len - sqrtf(dd);
                len = dot / len;
                arg3->t = len;
                arg3->hitPos.x = arg1->x + arg2->x * arg3->t;
                arg3->hitPos.y = arg1->y + arg2->y * arg3->t;
                arg3->hitPos.z = arg1->z + arg2->z * arg3->t;

                arg3->normal.x = s->center.x - arg3->hitPos.x;
                arg3->normal.y = s->center.y - arg3->hitPos.y;
                arg3->normal.z = s->center.z - arg3->hitPos.z;
                hal_VecNormalize(&arg3->normal);

                arg3->dist = sqrtf((arg2->x * arg2->x + arg2->y * arg2->y + arg2->z * arg2->z) * arg3->t * arg3->t);
                arg3->volume = s->r2 * 4.1887903f * sqrtf(s->r2);
                F5_PTR_SET(arg3->partName, u8, NULL);
            }
            return 1;
        } else {
            if (coll_ray_vs_model_prims(arg0, arg1, arg2, arg3) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

f32 coll_ray_vs_model_sphere_t(ColInstRaw *arg0, Vec3 *arg1, Vec3 *arg2) {
    ColSphere *s = coll_SphereRayAsm(arg0, F5_PTR_GET(arg0->def, u8) + 0x48, arg1, arg2);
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

void coll_model_world_center_get(ModelInst *arg0, Vec3 *arg1) {
    hal_MtxTransformPoint(&arg0->nodes[0].local, ((ColDef *)F5_PTR_GET(arg0->def, ModelDef))->boundSphere + 4, arg1);
}
