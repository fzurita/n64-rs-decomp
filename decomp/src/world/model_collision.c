/* Merged Pure-C TU: main/engine/sys/collision_2 (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"

#include "rs_types.h"

typedef struct {
    u8 type;
    u8 nodeIdx;
    Vec3f min; /* +0x04 */
    Vec3f max; /* +0x10 (for cyl: max.x=height, max.y=radSq) */
} ColShape;
typedef struct {
    Vec3f center;
    f32 r2;
} Sphere;

extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern void *coll_SphereRayAsm(void *, void *, Vec3f *, Vec3f *);

static __inline__ Mat3x4 *Object_GetWorldMatrix(ModelNode *n, Mat3x4 *scratch) {
    u32 depth = 0;
    Mat3x4 *acc;
    Mat3x4 *out;
    if (F5_PTR_GET(n->parent, ModelNode) == NULL) {
        return (Mat3x4 *)n->local;
    }
    acc = (Mat3x4 *)n->local;
    while ((n = F5_PTR_GET(n->parent, ModelNode)) != NULL) {
        depth++;
        out = scratch + (depth & 1);
        hal_MtxMul((Mat3x4 *)n->local, acc, out);
        acc = out;
    }
    return out;
}

s32 coll_ray_vs_model_prims(ModelInst *inst, Vec3f *origin, Vec3f *dir, WorldHit *hit) {
    Mat3x4 mtxBuf[2];
    f32 pMin[4];
    f32 pMax[4];
    s32 curNode = 0;
    ColShape *shape = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->shapes, ColShape);
    Mat3x4 *mtx = (Mat3x4 *)inst->local;
    f32 ax, ay, az;
    f32 d, tMin, tMax, v;
    s32 face;

    while (shape->nodeIdx != 0xFF) {
        if (shape->nodeIdx != curNode) {
            curNode = shape->nodeIdx;
            mtx = Object_GetWorldMatrix(&((ModelNode *)&inst->drawNext)[curNode], mtxBuf);
        }
        if (shape->type == 0) {
            hal_MtxTransformPoint(mtx, &shape->min, (Vec3f *)pMin);
            pMin[0] -= origin->x;
            pMin[1] -= origin->y;
            pMin[2] -= origin->z;
            hal_MtxTransformPoint(mtx, &shape->max, (Vec3f *)pMax);
            pMax[0] -= origin->x;
            pMax[1] -= origin->y;
            pMax[2] -= origin->z;

            az = 1.0f / sqrtf(mtx->m[0] * mtx->m[0] + mtx->m[3] * mtx->m[3] + mtx->m[6] * mtx->m[6]);
            ax = mtx->m[0] * az;
            ay = mtx->m[3] * az;
            az = az * mtx->m[6];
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

            az = 1.0f / sqrtf(mtx->m[1] * mtx->m[1] + mtx->m[4] * mtx->m[4] + mtx->m[7] * mtx->m[7]);
            ax = mtx->m[1] * az;
            ay = mtx->m[4] * az;
            az = az * mtx->m[7];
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

            az = 1.0f / sqrtf(mtx->m[2] * mtx->m[2] + mtx->m[5] * mtx->m[5] + mtx->m[8] * mtx->m[8]);
            ax = mtx->m[2] * az;
            ay = mtx->m[5] * az;
            az = az * mtx->m[8];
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
                    hit->pos = *origin;
                    hit->dist = 0.0f;
                    hit->frac = 0.0f;
                } else {
                    if (face >= 3) {
                        face -= 3;
                        az = -1.0f / sqrtf(mtx->m[face] * mtx->m[face] + (&mtx->m[3])[face] * (&mtx->m[3])[face] + (&mtx->m[6])[face] * (&mtx->m[6])[face]);
                    } else {
                        az = 1.0f / sqrtf(mtx->m[face] * mtx->m[face] + (&mtx->m[3])[face] * (&mtx->m[3])[face] + (&mtx->m[6])[face] * (&mtx->m[6])[face]);
                    }
                    hit->normal.x = mtx->m[face] * az;
                    hit->normal.y = (&mtx->m[3])[face] * az;
                    hit->normal.z = (&mtx->m[6])[face] * az;
                    hit->frac = tMin;
                    hit->pos.x = origin->x + dir->x * tMin;
                    hit->pos.y = origin->y + dir->y * tMin;
                    hit->pos.z = origin->z + dir->z * tMin;
                }
                hit->dist = tMin * sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
                pMin[0] = (shape->max.x - shape->min.x) * sqrtf(mtx->m[0] * mtx->m[0] + mtx->m[3] * mtx->m[3] + mtx->m[6] * mtx->m[6]);
                pMin[1] = (shape->max.y - shape->min.y) * sqrtf(mtx->m[1] * mtx->m[1] + mtx->m[4] * mtx->m[4] + mtx->m[7] * mtx->m[7]);
                pMin[2] = (shape->max.z - shape->min.z) * sqrtf(mtx->m[2] * mtx->m[2] + mtx->m[5] * mtx->m[5] + mtx->m[8] * mtx->m[8]);
                hit->impact = pMin[0] * pMin[1] * pMin[2];
find_part:
                F5_PTR_SET(hit->partName, const char, NULL);
                {
                    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->nodeNames, u8);
                    if (p != NULL) {
                        while (*p != 0) {
                            if (p[9] == curNode) {
                                F5_PTR_SET(hit->partName, const char, (const char *)p);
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
            hal_MtxTransformPoint(mtx, &shape->min, (Vec3f *)pMax);
            pMin[0] = pMax[0] - origin->x;
            pMin[1] = pMax[1] - origin->y;
            pMin[2] = pMax[2] - origin->z;
            az = shape->max.y * (mtx->m[0] * mtx->m[0] + mtx->m[3] * mtx->m[3] + mtx->m[6] * mtx->m[6]);
            ay = sqrtf(mtx->m[1] * mtx->m[1] + mtx->m[4] * mtx->m[4] + mtx->m[7] * mtx->m[7]);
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
                            hit->frac = tMin;
                            hit->pos.x = origin->x + dir->x * tMin;
                            hit->pos.y = origin->y + dir->y * tMin;
                            hit->pos.z = origin->z + dir->z * tMin;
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
                    hit->frac = 0.0f;
                    hit->pos = *origin;
                    hit->normal.x = pMin[0];
                    hit->normal.z = pMin[2];
                    hit->normal.y = 0.0f;
                    hal_VecNormalize(&hit->normal);
                    hit->impact = az * 3.1415927f * (ay - pMin[1]);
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
                    hit->frac = v;
                    hit->pos.x = origin->x + dir->x * v;
                    hit->pos.y = origin->y + dir->y * v;
                    hit->pos.z = origin->z + dir->z * v;
                    hit->normal.x = pMax[0] - hit->pos.x;
                    hit->normal.y = 0.0f;
                    hit->normal.z = pMax[2] - hit->pos.z;
                    hal_VecNormalize(&hit->normal);
                    hit->dist = v * sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
cyl_vol:
                    hit->impact = az * 3.1415927f * shape->max.x * sqrtf(mtx->m[1] * mtx->m[1] + mtx->m[4] * mtx->m[4] + mtx->m[7] * mtx->m[7]);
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

s32 coll_ray_vs_model(ModelInst *obj, Vec3f *origin, Vec3f *dir, WorldHit *hit) {
    Sphere *s;
    f32 dx, dy, dz;
    f32 dot, dd, aa;
    f32 len;

    s = coll_SphereRayAsm(obj, &F5_PTR_GET(obj->def, ModelDef)->radiusSq, origin, dir);
    if (s != NULL) {
        if (F5_PTR_GET(F5_PTR_GET(obj->def, ModelDef)->shapes, void) == NULL) {
            if (hit != NULL) {
                dx = s->center.x - origin->x;
                dy = s->center.y - origin->y;
                dz = s->center.z - origin->z;
                dot = dx * dir->x + dy * dir->y + dz * dir->z;
                dd = dx * dx + dy * dy + dz * dz;
                aa = dir->x * dir->x + dir->y * dir->y + dir->z * dir->z;
                len = sqrtf(aa);
                dd = s->r2 - dd + (dot * dot) / aa;
                dot = dot / len - sqrtf(dd);
                len = dot / len;
                hit->frac = len;
                hit->pos.x = origin->x + dir->x * hit->frac;
                hit->pos.y = origin->y + dir->y * hit->frac;
                hit->pos.z = origin->z + dir->z * hit->frac;

                hit->normal.x = s->center.x - hit->pos.x;
                hit->normal.y = s->center.y - hit->pos.y;
                hit->normal.z = s->center.z - hit->pos.z;
                hal_VecNormalize(&hit->normal);

                hit->dist = sqrtf((dir->x * dir->x + dir->y * dir->y + dir->z * dir->z) * hit->frac * hit->frac);
                hit->impact = s->r2 * 4.1887903f * sqrtf(s->r2);
                F5_PTR_SET(hit->partName, const char, NULL);
            }
            return 1;
        } else {
            if (coll_ray_vs_model_prims(obj, origin, dir, hit) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

f32 coll_ray_vs_model_sphere_t(ModelInst *inst, Vec3f *origin, Vec3f *dir) {
    Sphere *s = coll_SphereRayAsm(inst, &F5_PTR_GET(inst->def, ModelDef)->radiusSq, origin, dir);
    f32 dx, dy, dz;
    f32 dotx, doty, dotz, dot;
    f32 dx2, dy2, dz2, d2;
    f32 lx2, ly2, lz2, l2;
    f32 disc, len, ret;
    if (s == NULL) {
        ret = -1.0f;
    } else {
        dx = s->center.x - origin->x;
        dotx = dx * dir->x;
        dx2 = dx * dx;
        lx2 = dir->x * dir->x;
        dy = s->center.y - origin->y;
        doty = dy * dir->y;
        dy2 = dy * dy;
        ly2 = dir->y * dir->y;
        do { dz = s->center.z - origin->z; } while (0);
        dotz = dz * dir->z;
        dz2 = dz * dz;
        lz2 = dir->z * dir->z;
        dot = (dotx + doty) + dotz;
        d2 = dx2 + dy2 + dz2;
        l2 = lx2 + ly2 + lz2;
        disc = (s->r2 - d2) + (dot * dot) / l2;
        do { len = sqrtf(l2); } while (0);
        dot = dot / len - sqrtf(disc);
        ret = dot / len;
        if ((F5_PTR_ADDR(origin) << 1) & 1U) { origin->x = disc; dotz = origin->y; origin->y = dotz; do { origin->z = doty; } while (0); }
    }
    return ret;
}

void coll_model_world_center_get(ModelInst *inst, Vec3f *outCenter) {
    hal_MtxTransformPoint(inst->local, &F5_PTR_GET(inst->def, ModelDef)->center, outCenter);
}
