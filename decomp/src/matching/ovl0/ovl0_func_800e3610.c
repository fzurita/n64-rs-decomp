/* @rodata_f32 0x38d1b717=ovl0_D_80099c70 */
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
} Vec3_800e3610;

typedef struct {
    Vec3_800e3610 pos;
    Vec3_800e3610 normal;
    f32 frac;
    f32 dist;
    u8 pad20[8];
} WorldHit_800e3610;

typedef struct {
    u8 pad0[0xC];
    void *inst;
} GameObj_800e3610;

typedef struct {
    u8 listIdx;
    u8 sphere;
} ProbeList_800e3610;

extern u16 func_800362c4(void *);
extern u16 func_80036ff8(u16, void *);
extern GameObj_800e3610 *func_8003750c(u16);
extern s32 func_8005cbd0(f32, f32, void *, WorldHit_800e3610 *);
extern s32 func_8005d7a0(Vec3_800e3610 *, Vec3_800e3610 *, void *, WorldHit_800e3610 *);
extern s32 func_8005f388(void *, Vec3_800e3610 *, Vec3_800e3610 *, WorldHit_800e3610 *);
extern f32 func_8005f5b8(void *, Vec3_800e3610 *, Vec3_800e3610 *);
extern ProbeList_800e3610 ovl0_D_800fcf30[];
extern s32 D_80128c28;
extern u16 D_8012a130[];

f32 ovl0_func_800e3610(Vec3_800e3610 *origin, Vec3_800e3610 *dir, u16 selfId, u16 *outId, f32 range, f32 stopDist,
                       f32 *outDist, Vec3_800e3610 *outNormal, u8 flags, u8 *outHits) {
    WorldHit_800e3610 hit;
    s32 it[2];
    Vec3_800e3610 delta;
    f32 best = range;
    s32 i;

    *outId = selfId;
    *outHits = 0;
    if (best == 0.0f) {
        return 0.0f;
    }
    delta.x = dir->x * best;
    delta.y = dir->y * best;
    delta.z = dir->z * best;
    if ((flags & 1) != 0 && func_8005d7a0(origin, &delta, &D_80128c28, &hit) != 0) {
        delta.x = hit.pos.x - origin->x;
        delta.y = hit.pos.y - origin->y;
        delta.z = hit.pos.z - origin->z;
        *outId = 0xFFFF;
        func_8005cbd0(hit.pos.x, hit.pos.z, &D_80128c28, &hit);
        if (hit.dist <= 0.0001f) {
            hit.dist = 0.0001f;
        }
        *outNormal = hit.normal;
        *outHits |= 1;
        if (outDist != NULL) {
            *outDist = hit.dist;
        }
        best = hit.dist;
        if (best <= stopDist) {
            return best;
        }
    }
    if ((flags & 2) != 0) {
        for (i = 0; ovl0_D_800fcf30[i].listIdx != 0xFF; i++) {
            u16 id;
            if (ovl0_D_800fcf30[i].sphere == 0) {
                for (id = func_80036ff8(D_8012a130[ovl0_D_800fcf30[i].listIdx], it); id != 0xFFFF && id != selfId; id = func_800362c4(it)) {
                    void *inst = func_8003750c(id)->inst;
                    if (inst != NULL && func_8005f388(inst, origin, &delta, &hit) != 0 && hit.dist < best) {
                        best = hit.dist;
                        *outId = id;
                        *outHits |= 2;
                        if (best <= stopDist) {
                            return best;
                        }
                    }
                }
            } else {
                for (id = func_80036ff8(D_8012a130[ovl0_D_800fcf30[i].listIdx], it); id != 0xFFFF && id != selfId; id = func_800362c4(it)) {
                    void *inst = func_8003750c(id)->inst;
                    if (inst != NULL) {
                        f32 t = func_8005f5b8(inst, origin, &delta);
                        if (t > 0.0f && t < best) {
                            best = t;
                            *outId = id;
                            *outHits |= 2;
                            if (best <= stopDist) {
                                return best;
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}
