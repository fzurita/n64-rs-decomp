/* @rodata_f32 0x41a00000=ovl0_D_8009a424 0x3f7c28f6=ovl0_D_8009a428 0x40000000=ovl0_D_8009a42c */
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
} Vec3_800ede20;

typedef struct {
    Vec3_800ede20 pos;
    Vec3_800ede20 dir;
} Frame_800ede20;

typedef struct {
    u8 pad0[8];
    Vec3_800ede20 *frame;
    void *inst;
    u8 pad10[4];
    u16 flags;
} GameObj_800ede20;

typedef struct {
    u8 pad0[0x214];
    f32 lockSwitchTime;
} SecondarySlot_800ede20;

extern f32 func_800188a4(Vec3_800ede20 *);
extern f32 func_80018960(Vec3_800ede20 *, Vec3_800ede20 *);
extern u16 func_800362c4(void *);
extern u16 func_80036ff8(u16, void *);
extern GameObj_800ede20 *func_8003750c(u16);
extern void func_8005f6bc(void *, Vec3_800ede20 *);
extern u16 ovl0_D_800fd0a4[];
extern u16 D_8012a130[];

u16 ovl0_func_800ede20(Frame_800ede20 *body, u16 curTarget, Vec3_800ede20 *outPos, SecondarySlot_800ede20 *slot, u8 *outClass, f32 dt) {
    Vec3_800ede20 d;
    Vec3_800ede20 c;
    Vec3_800ede20 curPos;
    Vec3_800ede20 bestPos;
    s32 it[2];
    u8 bestClass;
    u8 curClass;
    u16 best = 0xFFFF;
    u8 curSeen = 0;
    f32 bestDist;
    s32 cls;

    for (cls = 0; ovl0_D_800fd0a4[cls] != 0xFFFF; cls++) {
        u16 id;
        for (id = func_80036ff8(D_8012a130[ovl0_D_800fd0a4[cls]], it); id != 0xFFFF; id = func_800362c4(it)) {
            GameObj_800ede20 *obj = func_8003750c(id);
            f32 dist;

            if ((obj->flags & 0x100) != 0) {
                continue;
            }
            if (obj->inst != NULL) {
                func_8005f6bc(obj->inst, &c);
            } else {
                c = *obj->frame;
            }
            d.x = c.x - body->pos.x;
            d.y = c.y - body->pos.y;
            d.z = c.z - body->pos.z;
            dist = func_800188a4(&d);
            if (dist > 0.0f && dist < 20.0f) {
                d.x /= dist;
                d.y /= dist;
                d.z /= dist;
                if (func_80018960(&d, &body->dir) > 0.985f) {
                    if (id == curTarget) {
                        curSeen = 1;
                        curPos = c;
                        curClass = cls;
                    }
                    if (best == 0xFFFF || !(bestDist < dist)) {
                        best = id;
                        bestDist = dist;
                        bestPos = c;
                        bestClass = cls;
                    }
                }
            }
        }
    }

    if (curSeen && best != curTarget) {
        slot->lockSwitchTime += dt;
        if (slot->lockSwitchTime < 2.0f) {
            *outPos = curPos;
            *outClass = curClass;
            return curTarget;
        }
    }
    slot->lockSwitchTime = 0.0f;
    if (best != 0xFFFF) {
        *outPos = bestPos;
        *outClass = bestClass;
    }
    return best;
}
