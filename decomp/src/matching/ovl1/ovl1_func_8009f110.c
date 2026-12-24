/* @rodata_f32 0x3f000000=ovl1_D_800967f4 */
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct QuadFace {
    u8 pad00[0x08];
    u32 mat;
    u8 pad0C[0x08];
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 u3;
    s16 v3;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} QuadFace;

typedef struct ShadowObj {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    void *f10;
    u32 f14;
    u8 pad18[0x34];
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5C;
    u32 f60;
    u32 f64;
    u32 f68;
    void *f6C;
    Vec3 *f70;
    u32 f74;
    u8 pad78[0x30];
    u32 fA8;
    u32 fAC;
    void *fB0;
    u32 fB4;
    Vec3 verts[9];
    QuadFace faces[4];
} ShadowObj;

typedef struct MatTbl {
    u8 pad00[0x0A];
    u16 f0A;
    u8 pad0C[0x0C];
    u16 f18;
} MatTbl;

extern void func_80012900(void *);
extern void c_memcpy(void *, void *, s32);
extern QuadFace ovl1_D_800bd988[4];
extern MatTbl D_8012b0c8;

void ovl1_func_8009f110(ShadowObj *obj, u16 matId, u8 *rgba) {
    s32 i;
    s32 j;
    QuadFace *f;
    Vec3 *v;

    obj->f0C = 0;
    obj->f08 = 0;
    obj->f04 = 0;
    obj->f00 = 0;
    obj->f10 = &obj->f4C;
    obj->f14 = 0;

    obj->f50 = 0;
    obj->f4C = 0;
    obj->f54 = 0;
    obj->f58 = 0x02860021;
    obj->f60 = 9;
    obj->f68 = 0;
    obj->f5C = 0;
    obj->f64 = 0;
    obj->f6C = &obj->fA8;
    obj->f70 = obj->verts;
    obj->f74 = 0;
    func_80012900(&obj->f4C);

    obj->fAC = 0;
    obj->fA8 = 0;
    obj->fB0 = obj->faces;
    obj->fB4 = 4;
    c_memcpy(obj->faces, ovl1_D_800bd988, 0xA0);

    obj->faces[0].mat = obj->faces[1].mat = obj->faces[2].mat = obj->faces[3].mat = (u32)matId << 16;

    if (matId == D_8012b0c8.f0A || matId == D_8012b0c8.f18) {
        obj->faces[0].u2 = obj->faces[0].u3 =
        obj->faces[1].u0 = obj->faces[1].u1 =
        obj->faces[2].u2 = obj->faces[2].u3 =
        obj->faces[3].u0 = obj->faces[3].u1 = 0x800;
        obj->faces[1].u2 = obj->faces[1].u3 =
        obj->faces[3].u2 = obj->faces[3].u3 = 0x1000;
    }

    f = obj->faces;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            f->r = 0;
            f->g = 0;
            f->b = 0;
            f->a = rgba[3];
            f++;
        }
    }

    v = obj->f70;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            v->x = (f32)(i - 1) * 0.5f;
            v->y = 0.0f;
            v->z = (f32)(j - 1) * 0.5f;
            v++;
        }
    }
}
