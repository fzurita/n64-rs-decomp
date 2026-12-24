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
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
} ObjFrame;

typedef struct {
    f32 m[12];
} Mat3x4;

typedef struct {
    u16 ofs;
    u8 saved[4];
} RadarBlip;

typedef struct {
    u8 image[0x800];
    u8 matTmpl[0x24];
    u8 tex[0x34];
    u16 material;
    u16 pad85A;
    s16 cellX;
    s16 cellZ;
    Mat3x4 screenMtx;
    u8 pad890[0x1C];
    Mat3x4 localMtx;
    u8 pad8DC[0x24];
    void *verts_ptr;
    u8 pad904[0x44];
    u8 verts[0x58];
    u8 ckpVerts[0x298];
    RadarBlip blips[0x40];
    u16 numBlips;
    u8 padDBA[0x16];
    u8 hasCockpitRim;
} Radar;

typedef struct {
    u8 pad0[4];
    u16 mode;
} Camera;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
} CtrlInfo;

extern ObjFrame *func_80061348(s32);
extern void func_8001cc38(u16, void *, void *, s32);
extern void ovl0_func_800b5a60(Radar *, s32);
extern void ovl0_func_800b5c0c(Radar *, s32);
extern void ovl0_func_800b663c(Radar *, ObjFrame *, f32, f32, f32);
extern void ovl0_func_800b6a90(Radar *, ObjFrame *);
extern void ovl0_func_800b6e30(Radar *, Vec3f *, Vec3f *, f32);
extern void ovl0_func_800b71c8(Radar *, ObjFrame *, f32, f32);
extern f32 ovl0_func_800b8af4(void);
extern void ovl0_func_800b8b30(Mat3x4 *);
extern u8 ovl0_func_800f0a98(void);
extern u8 ovl0_func_800f0ac0(void);

extern Camera *D_801298ec;
extern CtrlInfo D_80121710;
extern u16 D_80128b0c;
extern f32 ovl0_D_800fdbcc;

void ovl0_func_800b7840(Radar *r, f32 dt) {
    ObjFrame *f = func_80061348(0);
    s32 i;
    s32 cx;
    s32 cz;
    f32 len;
    f32 alpha;

    for (i = r->numBlips - 1; i >= 0; i--) {
        u16 ofs = r->blips[i].ofs;
        r->image[ofs] = r->blips[i].saved[0];
        r->image[(ofs + 1) & 0x7FF] = r->blips[i].saved[1];
        r->image[(ofs + 0x20) & 0x7FF] = r->blips[i].saved[2];
        r->image[(ofs + 0x21) & 0x7FF] = r->blips[i].saved[3];
    }
    r->numBlips = 0;

    cx = (s32)(f->pos.x / 2.0f);
    cz = (s32)(f->pos.z / 2.0f);
    if (cx != r->cellX || cz != r->cellZ) {
        if (cz < r->cellZ) {
            ovl0_func_800b5c0c(r, r->cellZ - 0x10);
            r->cellZ--;
        } else if (cz > r->cellZ) {
            ovl0_func_800b5c0c(r, r->cellZ + 0x10);
            r->cellZ++;
        }
        if (cx < r->cellX) {
            ovl0_func_800b5a60(r, r->cellX - 0x10);
            r->cellX--;
        } else if (cx > r->cellX) {
            ovl0_func_800b5a60(r, r->cellX + 0x10);
            r->cellX++;
        }
    }

    len = sqrtf(f->fwd.x * f->fwd.x + f->fwd.z * f->fwd.z);
    if (D_801298ec->mode != 3 || !(D_80121710.flags & 0x10) || !r->hasCockpitRim) {
        r->verts_ptr = r->verts;
        r->localMtx = r->screenMtx;
        alpha = ovl0_D_800fdbcc;
    } else {
        ovl0_func_800b8b30(&r->localMtx);
        r->verts_ptr = r->ckpVerts;
        if ((D_80121710.flags & 0x10) && !(D_80128b0c & 0x100) &&
            ovl0_func_800b8af4() == 0.0f &&
            (!ovl0_func_800f0a98() || !ovl0_func_800f0ac0())) {
            alpha = 1.0f;
        } else {
            alpha = 0.0f;
        }
    }

    ovl0_func_800b663c(r, f, f->fwd.x / len, f->fwd.z / len, alpha);
    ovl0_func_800b6e30(r, &f->pos, &f->fwd, alpha);
    ovl0_func_800b71c8(r, f, f->fwd.x / len, f->fwd.z / len);
    ovl0_func_800b6a90(r, f);
    func_8001cc38(r->material, r->matTmpl, r->tex, 0);
}
