/* @rodata_f32 0x3f800000=ovl0_D_80099c38 */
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
typedef struct { Vec3 pos; Vec3 fwd; } Frame18;
typedef struct { u8 pad[0x14]; u16 flags; } GameObj;
typedef struct {
    u8 pad0[8];
    f32 cosLimit;
    f32 range;
    u8 pad10[0xA];
    u16 f1A;
    u16 f1C;
    u16 f1E;
    u8 f20;
    u8 f21;
} TargetSub;
typedef struct {
    u8 pad0[0x114];
    TargetSub target;
    u8 pad138[0x60];
    u16 myId;
} AiRec;
extern f32 func_800188a4(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern void func_80035ba0(u16, GameObj *);
extern u16 func_80036ff8(u16, s32);
extern GameObj *func_8003750c(u16);
extern Frame18 *func_8003752c(u16);
s32 ovl0_func_800e226c(AiRec *arg0) {
    TargetSub *t = &arg0->target;
    if (t->f21 == 0) {
        return 0;
    }
    if (t->f20 == 0) {
        return 0;
    }
    if (t->f1C == 0xFFFF || t->f1E == 0xFFFF || t->f1A == 0xFFFF) {
        return 0;
    }
    {
        u16 id = func_80036ff8(t->f1C, 0);
        if (id == 0xFFFF || (func_8003750c(id)->flags & 0x10)) {
            if (t->f20 == 1 && t->f1A != 0xFFFF) {
                if (func_80036ff8(t->f1C, 0) != 0xFFFF) {
                    func_80035ba0(t->f1E, func_8003750c(t->f1E));
                }
                t->f1A = 0xFFFF;
                t->f1E = 0xFFFF;
                t->f20 = 0;
            }
            return 0;
        }
        {
            Frame18 *me = func_8003752c(arg0->myId);
            Frame18 *them = func_8003752c(id);
            Vec3 d;
            f32 dist2, dot, cosVal;
            f32 range = t->range;
            f32 cosLim = t->cosLimit;
            d.x = them->pos.x - me->pos.x;
            d.y = them->pos.y - me->pos.y;
            d.z = them->pos.z - me->pos.z;
            dist2 = d.x * d.x + d.z * d.z;
            if (dist2 > range * range) {
                return 0;
            }
            dot = func_80018960(&me->fwd, &d);
            cosVal = dot / (func_800188a4(&me->fwd) * func_800188a4(&d));
            if (dist2 < 1.0f && cosVal >= 0.0f) {
                return 1;
            }
            if (!(cosVal < cosLim)) {
                return 1;
            }
        }
    }
    return 0;
}
