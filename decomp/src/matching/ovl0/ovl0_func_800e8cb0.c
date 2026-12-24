/* @rodata_f32 0x437f0000=ovl0_D_8009a0c0,ovl0_D_8009a0cc,ovl0_D_8009a0d8,ovl0_D_8009a0e0,ovl0_D_8009a0e8,ovl0_D_8009a0f0,ovl0_D_8009a0f8,ovl0_D_8009a104,ovl0_D_8009a110 0x4f000000=ovl0_D_8009a0c4,ovl0_D_8009a0d0,ovl0_D_8009a0dc,ovl0_D_8009a0e4,ovl0_D_8009a0ec,ovl0_D_8009a0f4,ovl0_D_8009a0fc,ovl0_D_8009a108,ovl0_D_8009a114 0xbf2aaaab=ovl0_D_8009a0c8 0x3f2aaaab=ovl0_D_8009a0d4 0xbeaaaaab=ovl0_D_8009a100 0x3eaaaaab=ovl0_D_8009a10c */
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
} Vec3_800e8cb0;

typedef struct {
    f32 x, y, z, w;
} Quat_800e8cb0;

typedef struct {
    f32 m[12];
} Mat_800e8cb0;

typedef struct {
    Vec3_800e8cb0 pos;
    Vec3_800e8cb0 fwd;
    Vec3_800e8cb0 up;
    Vec3_800e8cb0 vel;
} ObjBody_800e8cb0;

typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e8cb0;

typedef struct {
    u8 pad0[0x48];
    AiSense_800e8cb0 sense;
    u8 pad6D[0x80];
    u16 blockerId;
} AiChase_800e8cb0;

typedef struct {
    u8 pad0[8];
    AiChase_800e8cb0 chase;
    u8 padFA[0x14];
    u16 moveFlags;
    u8 pad112[0x86];
    u16 myId;
} AiRec_800e8cb0;

extern void func_80007ff0(void *, s32, s32);
extern void func_80013ef4(Mat_800e8cb0 *, Vec3_800e8cb0 *, Vec3_800e8cb0 *);
extern void func_80013f98(Vec3_800e8cb0 *, Vec3_800e8cb0 *, Vec3_800e8cb0 *);
extern void func_8001700c(Mat_800e8cb0 *, Mat_800e8cb0 *);
extern void func_8001721c(Quat_800e8cb0 *, Vec3_800e8cb0 *, Vec3_800e8cb0 *);
extern void func_800184c0(Quat_800e8cb0 *, Vec3_800e8cb0 *, f32);
extern void func_8001853c(Quat_800e8cb0 *, Quat_800e8cb0 *, Quat_800e8cb0 *);
extern ObjBody_800e8cb0 *func_8003752c(u16);
extern void func_800513b0(Mat_800e8cb0 *, ObjBody_800e8cb0 *, f32);
extern f32 ovl0_func_800e3610(Vec3_800e8cb0 *, Vec3_800e8cb0 *, u16, u16 *, f32, f32, f32 *, Vec3_800e8cb0 *, u8, u8 *);
extern void ovl0_func_800e78b4(s32, Vec3_800e8cb0 *, f32, AiSense_800e8cb0 *);
extern void ovl0_func_800e84d4(s32, Vec3_800e8cb0 *, f32, AiSense_800e8cb0 *);

void ovl0_func_800e8cb0(AiRec_800e8cb0 *ai, f32 dt) {
    Mat_800e8cb0 m;
    Mat_800e8cb0 inv;
    Quat_800e8cb0 qLeft;
    Quat_800e8cb0 qRight;
    Quat_800e8cb0 qDown;
    Quat_800e8cb0 q;
    Vec3_800e8cb0 normals[3];
    Vec3_800e8cb0 dir;
    Vec3_800e8cb0 side;
    ObjBody_800e8cb0 b;
    ObjBody_800e8cb0 *bp;
    f32 dists[3];
    u8 hits[3];
    u16 hitId;
    AiChase_800e8cb0 *c = &ai->chase;
    AiSense_800e8cb0 *s = &c->sense;
    u8 haveSide = 0;
    s32 i;
    u8 ptype;

    { ObjBody_800e8cb0 *src = func_8003752c(ai->myId); bp = &b; *bp = *src; }
    func_800513b0(&m, bp, 1.0f);
    func_8001700c(&inv, &m);
    func_80007ff0(s->grid, 0xFF, 0x15);

    if (!(ai->moveFlags & 0x40)) {
        ptype = 1;
        s->grid[3][1] = (u8)(ovl0_func_800e3610(&bp->pos, &bp->fwd, ai->myId, &hitId, s->range, 0.0f, &dists[0], &normals[0], ptype, &hits[0]) * (255.0f / s->range));
        func_800184c0(&qLeft, &bp->up, s->yawSpread * -0.6666667f);
        func_8001721c(&qLeft, &bp->fwd, &dir);
        s->grid[1][1] = (u8)(ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[1], &normals[1], ptype, &hits[1]) * (255.0f / s->range));
        func_800184c0(&qRight, &bp->up, s->yawSpread * 0.6666667f);
        func_8001721c(&qRight, &bp->fwd, &dir);
        s->grid[5][1] = (u8)(ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[2], &normals[2], ptype, &hits[2]) * (255.0f / s->range));

        for (i = 0; i < 3; i++) {
            { u8 _h; do { do { _h = hits[i]; } while (0); } while (0); if (_h & 1) {
                { Vec3_800e8cb0 *_np1 = &normals[i]; do { func_80013ef4(&inv, _np1, _np1); } while (0); { f32 _d1; do { do { _d1 = dists[i]; } while (0); } while (0); ovl0_func_800e78b4(i, _np1, _d1, s); } }
            } else {
                switch (i) {
                case 0:
                    if (!haveSide) {
                        haveSide = 1;
                        func_80013f98(&side, &bp->up, &bp->fwd);
                        func_800184c0(&qDown, &side, -s->pitchSpread);
                    }
                    func_8001721c(&qDown, &bp->fwd, &dir);
                    s->grid[3][2] = (u8)(ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[0], &normals[0], ptype, &hits[0]) * (255.0f / s->range));
                    break;
                case 1:
                    if (!haveSide) {
                        haveSide = 1;
                        func_80013f98(&side, &bp->up, &bp->fwd);
                        func_800184c0(&qDown, &side, -s->pitchSpread);
                    }
                    func_8001853c(&qLeft, &qDown, &q);
                    func_8001721c(&q, &bp->fwd, &dir);
                    s->grid[1][2] = (u8)(ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[1], &normals[1], ptype, &hits[1]) * (255.0f / s->range));
                    break;
                case 2:
                    if (!haveSide) {
                        haveSide = 1;
                        func_80013f98(&side, &bp->up, &bp->fwd);
                        func_800184c0(&qDown, &side, -s->pitchSpread);
                    }
                    func_8001853c(&qRight, &qDown, &q);
                    func_8001721c(&q, &bp->fwd, &dir);
                    s->grid[5][2] = (u8)(ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[2], &normals[2], ptype, &hits[2]) * (255.0f / s->range));
                    break;
                default:
                    continue;
                }
                { u8 _h; do { do { _h = hits[i]; } while (0); } while (0); if (_h & 1) {
                    { Vec3_800e8cb0 *_np2 = &normals[i]; do { func_80013ef4(&inv, _np2, _np2); } while (0); { f32 _d2; do { do { _d2 = dists[i]; } while (0); } while (0); ovl0_func_800e84d4(i, _np2, _d2, s); } }
                } }
            } }
        }
    }

    if (!(ai->moveFlags & 0x80)) {
        f32 d;
        if (!haveSide) {
            func_80013f98(&side, &bp->up, &bp->fwd);
        }
        d = ovl0_func_800e3610(&bp->pos, &bp->fwd, ai->myId, &hitId, (f32)s->grid[3][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][1] = (u8)(d * (255.0f / s->range));
            c->blockerId = hitId;
        } else {
            c->blockerId = 0xFFFF;
        }
        func_800184c0(&q, &side, s->pitchSpread);
        func_8001721c(&q, &bp->fwd, &dir);
        d = ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[3][0] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][0] = (u8)(d * (255.0f / s->range));
        }
        func_800184c0(&q, &side, -s->pitchSpread);
        func_8001721c(&q, &bp->fwd, &dir);
        d = ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[3][2] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][2] = (u8)(d * (255.0f / s->range));
        }
        func_800184c0(&q, &bp->up, s->yawSpread * -0.33333334f);
        func_8001721c(&q, &bp->fwd, &dir);
        d = ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[2][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[2][1] = (u8)(d * (255.0f / s->range));
        }
        func_800184c0(&q, &bp->up, s->yawSpread * 0.33333334f);
        func_8001721c(&q, &bp->fwd, &dir);
        d = ovl0_func_800e3610(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[4][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[4][1] = (u8)(d * (255.0f / s->range));
        }
    }
}
