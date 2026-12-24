/* @rodata_f32 0x447a0000=ovl0_D_80099b90,ovl0_D_80099b98,ovl0_D_80099ba4,ovl0_D_80099bac 0x4f000000=ovl0_D_80099b94,ovl0_D_80099b9c,ovl0_D_80099ba8,ovl0_D_80099bb0 0x3f000000=ovl0_D_80099ba0 */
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
    f32 x, y, z;
} Vec3_800de1b0;

typedef struct {
    Vec3_800de1b0 pos;
    Vec3_800de1b0 fwd;
    Vec3_800de1b0 up;
    Vec3_800de1b0 vel;
} ObjBody_800de1b0;

typedef struct {
    u8 pad0[4];
    u16 f04;
    u8 pad6[0x22];
    f32 sizeX;
    f32 sizeY;
    f32 sizeZ;
    u8 pad34[8];
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    f32 innerScale;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
    s32 f68;
    s32 count;
    f32 cooldown;
    s32 f74;
    f32 f78;
    u8 pad7C[0x18];
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
} TrigActor_800de1b0;

typedef struct {
    u8 pad0[4];
    TrigActor_800de1b0 *actor;
    Vec3_800de1b0 pos;
    u8 pad14[0x24];
    f32 innerMinX;
    f32 innerMinZ;
    f32 innerMaxX;
    f32 innerMaxZ;
    f32 timer;
    u8 cooling;
    u8 inside;
    u8 cached;
} TrigVars_800de1b0;

typedef struct {
    f32 f00;
    f32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2A;
    u16 f2C;
    u8 f2E;
    u8 f2F;
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    s32 f38;
} SongReq_800de1b0;

typedef struct {
    s32 a, b;
} Iter_800de1b0;

extern u16 func_80036ff8(u16, Iter_800de1b0 *);
extern ObjBody_800de1b0 *func_8003752c(u16);
extern u8 ovl0_func_800e0fd0(SongReq_800de1b0 *);
extern u16 D_8012a130[];

s32 ovl0_func_800de1b0(TrigVars_800de1b0 *arg0, f32 arg1) {
    Iter_800de1b0 iter;
    Vec3_800de1b0 maxPt;
    Vec3_800de1b0 nextPos;
    SongReq_800de1b0 req;
    Vec3_800de1b0 minPt;
    u8 ret = 0;
    u16 id;
    Vec3_800de1b0 *pos;

    if (arg0->cooling != 0) {
        arg0->timer += arg1;
        if (arg0->timer >= arg0->actor->cooldown) {
            arg0->timer = 0.0f;
            arg0->cooling = 0;
        } else {
            return 0;
        }
    }

    pos = &arg0->pos;
    maxPt.x = pos->x + arg0->actor->sizeX;
    maxPt.z = pos->z + arg0->actor->sizeZ;
    id = func_80036ff8(D_8012a130[1], &iter);
    if (id != 0xFFFF) {
        ObjBody_800de1b0 *body = func_8003752c(id);
        nextPos.x = body->pos.x + body->vel.x * arg1;
        nextPos.y = body->pos.y + body->vel.y * arg1;
        nextPos.z = body->pos.z + body->vel.z * arg1;
        if (body->pos.x < pos->x || body->pos.x > maxPt.x || body->pos.z < pos->z || body->pos.z > maxPt.z) {
            if (arg0->inside == 1) {
                TrigActor_800de1b0 *a;
                arg0->inside = 0;
                if (arg0->actor->cooldown != 0.0f) {
                    arg0->cooling = 1;
                    arg0->timer = 0.0f;
                }
                a = arg0->actor;
                req.f20 = a->f48;
                req.f24 = a->f40;
                req.f26 = 1;
                req.f22 = a->f44;
                req.f28 = (u16)(a->f58 * 1000.0f);
                req.f2A = (u16)(a->f5C * 1000.0f);
                req.f00 = 0.0f;
                req.f08 = 1;
                req.f0C = 1;
                req.f31 = 0;
                req.f32 = 0;
                req.f2F = 0;
                req.f2E = 0;
                req.f2C = a->f04;
                req.f10 = 0x7FFFFFFF;
                req.f14 = 0x7FFFFFFF;
                req.f18 = 0x7FFFFFFF;
                req.f1C = 0x7FFFFFFF;
                req.f04 = a->f78;
                req.f33 = a->f94;
                req.f34 = a->f98;
                req.f35 = a->f9C;
                req.f38 = a->fA0;
                req.f30 = 0;
                if (arg0->actor->count != 0) {
                    if (--arg0->actor->count == 0) {
                        ret = 1;
                        req.f2F = 1;
                    }
                }
                if (ovl0_func_800e0fd0(&req) == 1) {
                    ret = 1;
                }
            }
        } else {
            if (arg0->cached == 0) {
                f32 s = arg0->actor->innerScale;
                minPt.x = pos->x + (arg0->actor->sizeX - arg0->actor->sizeX * s) * 0.5f;
                minPt.z = pos->z + (arg0->actor->sizeX - arg0->actor->sizeX * s) * 0.5f;
                maxPt.x = pos->x + arg0->actor->sizeX * s;
                maxPt.z = pos->z + arg0->actor->sizeZ * s;
            } else {
                minPt.x = arg0->innerMinX;
                minPt.z = arg0->innerMinZ;
                maxPt.x = arg0->innerMaxX;
                maxPt.z = arg0->innerMaxZ;
            }
            if (body->pos.x >= minPt.x && body->pos.x <= maxPt.x && body->pos.z >= minPt.z && body->pos.z <= maxPt.z) {
                if (arg0->inside == 0) {
                    TrigActor_800de1b0 *a = arg0->actor;
                    arg0->inside = 1;
                    req.f20 = a->f3C;
                    req.f24 = a->f40;
                    req.f26 = 1;
                    req.f22 = a->f44;
                    req.f28 = (u16)(a->f50 * 1000.0f);
                    req.f2A = (u16)(a->f54 * 1000.0f);
                    req.f00 = a->f60;
                    req.f08 = a->f64;
                    req.f0C = a->f68;
                    req.f31 = a->f74;
                    req.f32 = 0;
                    req.f2F = 0;
                    req.f2E = 1;
                    req.f2C = a->f04;
                    req.f04 = a->f78;
                    req.f33 = a->f94;
                    req.f34 = a->f98;
                    req.f35 = a->f9C;
                    req.f38 = a->fA0;
                    req.f30 = 1;
                    if (ovl0_func_800e0fd0(&req) == 1) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
