/* @rodata_f32 0x3c8efa35=ovl0_D_80099c60 0x3f800000=ovl0_D_80099c64 0x42c80000=ovl0_D_80099c68 */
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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800e3088;

typedef struct {
    u8 pad0[8];
    Vec3_800e3088 *frame;
    void *inst;
    u8 pad10[4];
    u16 flags;
} GameObj_800e3088;

typedef struct {
    Vec3_800e3088 pos;
    Vec3_800e3088 dir;
    f32 coneDeg;
    f32 maxRange;
    f32 minRange;
    u8 *lists;
    u16 ignoreId;
    u8 skipFlag100;
    u8 pad2B;
    u16 ids[32];
} AiConeQuery_800e3088;

extern f32 __cosf(f32);
extern f32 func_800188a4(Vec3_800e3088 *);
extern f32 func_80018960(Vec3_800e3088 *, Vec3_800e3088 *);
extern u16 func_800362c4(void *);
extern u16 func_80036ff8(u16, void *);
extern GameObj_800e3088 *func_8003750c(u16);
extern void func_8005f6bc(void *, Vec3_800e3088 *);
extern void ovl0_func_800e2c68(f32 *, u16 *, s32, s32);
extern u16 D_8012a130[];

s32 ovl0_func_800e3088(AiConeQuery_800e3088 *q) {
    s32 it[2];
    Vec3_800e3088 d;
    f32 keys[32];
    s32 n;
    f32 cosLimit;
    s32 i;

    n = 0;
    cosLimit = __cosf(q->coneDeg * 0.017453292f);
    q->ids[0] = 0xFFFF;
    for (i = 0; q->lists[i] != 0xFF; i++) {
        u16 id;
        for (id = func_80036ff8(D_8012a130[q->lists[i]], it); id != 0xFFFF; id = func_800362c4(it)) {
            GameObj_800e3088 *obj;
            Vec3_800e3088 *p;
            f32 d2;
            f32 dot;
            f32 c;

            if (id == q->ignoreId) {
                continue;
            }
            obj = func_8003750c(id);
            if (q->skipFlag100 != 0 && (obj->flags & 0x100) != 0) {
                continue;
            }
            if (obj->inst != NULL) {
                func_8005f6bc(obj->inst, &d);
                p = &d;
            } else if (obj->frame != NULL) {
                p = obj->frame;
            } else {
                continue;
            }
            d.x = p->x - q->pos.x;
            d.y = p->y - q->pos.y;
            d.z = p->z - q->pos.z;
            d2 = d.x * d.x + d.y * d.y + d.z * d.z;
            if (d2 <= q->maxRange * q->maxRange && d2 >= q->minRange * q->minRange) {
                dot = func_80018960(&q->dir, &d);
                c = dot / func_800188a4(&d);
                if (c >= cosLimit) {
                    q->ids[n] = id;
                    keys[n] = (1.0f - c) * 100.0f + sqrtf(d2);
                    n++;
                    if (n == 32) {
                        goto sort;
                    }
                }
            }
        }
    }
sort:
    if (n > 2) {
        ovl0_func_800e2c68(keys, q->ids, 0, n - 1);
    } else if (n == 2 && keys[0] > keys[1]) {
        f32 k = keys[0];
        u16 id = q->ids[0];
        keys[0] = keys[1];
        q->ids[0] = q->ids[1];
        keys[1] = k;
        q->ids[1] = id;
    }
    return n;
}
