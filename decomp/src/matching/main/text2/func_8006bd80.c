#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 c[4];
} Col4;

typedef struct {
    Vec3 pos;
    u8 pad_0x0c[0x18];
    Vec3 vel;
} ObjBody;

typedef struct {
    Vec3 *pos;
    Vec3 *vel;
    void *colA;
    void *colB;
    f32 halfSize;
    f32 c;
    f32 a;
    f32 b;
    f32 invLife;
    f32 scale;
    f32 k;
    u16 objId;
    u16 pad_0x2e;
} SfxWakeParams;

typedef struct {
    Vec3 *pos;
    void *colA;
    void *colB;
    f32 size;
    u16 id;
    u16 pad_0x12;
} SfxEmberParams;

typedef struct {
    f32 m[4][3];
} Mat43;

typedef struct {
    u8 pad_0x00[0x28];
    Mat43 mtx;
} CameraObj;

extern u8 D_8012b4e4;
extern f32 D_80121774;
extern f32 D_8012b458;
extern u8 D_80128c28[];
extern u8 D_8012a4f0[];
extern u8 D_80093f70[];
extern s32 D_80121740;
extern CameraObj *D_801298ec;
extern Col4 D_80033fe4;

extern f32 func_800188a4(Vec3 *);
extern s32 func_8005e338(f32, f32, void *);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_8006b714(void);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern s32 func_80003b60(void);
extern void func_80068c3c(void);
extern void func_8006894c(Vec3 *, f32, f32);

void func_8006bd80(u16 objId, ObjBody *pos, f32 size, f32 a, f32 b, f32 c, f32 d, Vec3 *vel, f32 scale) {
    SfxWakeParams p;

    if (!D_8012b4e4) {
        return;
    }
    if (D_80121774 < D_8012b458) {
        return;
    }
    D_8012b458 = D_80121774 + (4.0f / 30.0f);

    if (c > 0.0f && func_800188a4(&pos->vel) > 0.0f) {
        if (func_8005e338(pos->pos.x, pos->pos.z, D_80128c28) == 0) {
            p.colA = p.colB = D_8012a4f0;
        } else {
            p.colA = D_80093f70;
            p.colB = NULL;
        }
        p.pos = &pos->pos;
        p.halfSize = size * 0.5f;
        p.c = c;
        p.a = a;
        p.b = b;
        p.invLife = 1.0f / d;
        p.objId = objId;
        p.vel = vel;
        p.scale = scale;
        p.k = 0.3f;
        func_800373bc(func_8006b714, &p, 2, 0xF);
    }

    if (D_80121740 == 0xD) {
        SfxEmberParams prm;
        Col4 colA = {{0xC4, 0x60, 0x60, 0xFF}};
        Col4 colB = D_80033fe4;
        Vec3 p3;
        Vec3 diff;
        Mat43 *camMtx = &D_801298ec->mtx;
        f32 dist;
        f32 sz;
        s32 n;
        s32 i;

        diff.x = pos->pos.x - camMtx->m[3][0];
        diff.y = pos->pos.y - camMtx->m[3][1];
        diff.z = pos->pos.z - camMtx->m[3][2];
        dist = func_800188a4(&diff) / 2.5f;
        sz = dist * 0.05f;
        if (dist > 0.0f) {
            n = (s32)(7.0f / dist);
        } else {
            n = 1;
        }
        if (n > 7) {
            n = 7;
        }

        p3.x = pos->pos.x;
        p3.z = pos->pos.z;
        p3.y = func_8005c7e0(p3.x, p3.z, D_80128c28, 0);

        prm.pos = &p3;
        prm.id = 0xFFFF;
        prm.colA = &colA;
        prm.colB = &colB;

        for (i = 0; i < n; i++) {
            prm.size = sz + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 1280.0f;
            if (prm.size <= 0.0f) {
                prm.size = 0.001f;
            }
            func_800373bc(func_80068c3c, &prm, 1, 0xA);
        }
        func_8006894c(&p3, 0.1f, 0.5f);
    }
}
