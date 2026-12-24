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
} Vec3_800e2de0;

typedef struct {
    Vec3_800e2de0 pos;
    Vec3_800e2de0 dir;
} Frame_800e2de0;

typedef struct {
    u8 pad0[0xC];
    void *inst;
} GameObj_800e2de0;

typedef struct {
    Vec3_800e2de0 hitPos;
    u8 padC[0xC];
    f32 hitT;
    f32 hitDist;
    u8 pad20[8];
} RayHit_800e2de0;

typedef struct {
    s16 count;
    u16 ids[8];
    u16 pad12;
    f32 range;
    s16 done;
    u16 pad1A;
    f32 curHit;
    f32 dists[8];
    s32 iter[2];
    Vec3_800e2de0 rayDir;
    Vec3_800e2de0 rayPos;
} RayQuery_800e2de0;

extern u16 func_800362c4(void *);
extern u16 func_80036ff8(u16, void *);
extern GameObj_800e2de0 *func_8003750c(u16);
extern s32 func_8005d7a0(Vec3_800e2de0 *, Vec3_800e2de0 *, void *, RayHit_800e2de0 *);
extern s32 func_8005f388(void *, Vec3_800e2de0 *, Vec3_800e2de0 *, RayHit_800e2de0 *);
extern void ovl0_func_800e2c68(f32 *, u16 *, s32, s32);
extern s32 D_80128c28;

s16 ovl0_func_800e2de0(Frame_800e2de0 *arg0, u16 arg1, RayQuery_800e2de0 *arg2) {
    RayHit_800e2de0 hit;
    s32 id;
    u16 cur;

    arg2->done = 0;
    arg2->rayPos = arg0->pos;
    arg2->curHit = 0.0f;
    arg2->count = 0;
    arg2->rayDir.x = arg0->dir.x * arg2->range;
    arg2->rayDir.y = arg0->dir.y * arg2->range;
    arg2->rayDir.z = arg0->dir.z * arg2->range;
    if (func_8005d7a0(&arg2->rayPos, &arg2->rayDir, &D_80128c28, &hit) != 0) {
        arg2->rayDir.x = hit.hitPos.x - arg2->rayPos.x;
        arg2->rayDir.y = hit.hitPos.y - arg2->rayPos.y;
        arg2->rayDir.z = hit.hitPos.z - arg2->rayPos.z;
        arg2->range = hit.hitDist;
    }

    cur = func_80036ff8(arg1, arg2->iter);
    while (cur != 0xFFFF) {
        if (func_8005f388(func_8003750c(cur)->inst, &arg2->rayPos, &arg2->rayDir, &hit) != 0) {
            arg2->curHit = hit.hitT;
            id = cur;
            goto loop_start;
        }
        cur = func_800362c4(arg2->iter);
    }
    arg2->done = 1;
    id = 0xFFFF;

loop_start:
    while (arg2->count < 8 && id != 0xFFFF) {
        arg2->dists[arg2->count] = arg2->curHit;
        arg2->ids[arg2->count] = id;
        arg2->count++;

        if (arg2->done == 0) {
            cur = func_800362c4(arg2->iter);
            while (cur != 0xFFFF) {
                if (func_8005f388(func_8003750c(cur)->inst, &arg2->rayPos, &arg2->rayDir, &hit) != 0) {
                    arg2->curHit = hit.hitT;
                    id = cur;
                    goto next_iter;
                }
                cur = func_800362c4(arg2->iter);
            }
            arg2->done = 1;
        }
        do { do { do { do { do { do { do { id = 0xFFFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
next_iter:
        ;
    }

    if (arg2->count > 2) {
        ovl0_func_800e2c68(arg2->dists, arg2->ids, 0, arg2->count - 1);
    } else if (arg2->count == 2 && arg2->dists[0] > arg2->dists[1]) {
        f32 d = arg2->dists[0];
        u16 t = arg2->ids[0];
        arg2->dists[0] = arg2->dists[1];
        arg2->dists[1] = d;
        arg2->ids[0] = arg2->ids[1];
        arg2->ids[1] = t;
    }
    return arg2->count;
}
