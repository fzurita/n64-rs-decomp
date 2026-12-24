typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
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
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vtx8;

typedef struct {
    u8 pad0[0x24];
    Vtx8 *verts;
} MeshObj;

typedef struct {
    u8 pad0[0x28];
    f32 m[3][3];
    Vec3f pos;
} ModelInst;

typedef struct {
    s32 f0;
    ModelInst *f4;
    void **f8;
    void **fC;
    void **f10;
    MeshObj **f14;
    MeshObj **f18;
    Vtx8 *f1C;
    Vtx8 *f20;
    u8 pad24[8];
    f32 f2C;
    f32 f30;
} WaterObj;

extern s16 func_80003b60(void);
extern void func_8004ada0(void *, void *, Vec3f *);
extern void func_8004b0f4(void *, void *, Vec3f *);

extern u8 D_8012170a;
extern s32 D_8012946c;

void func_8004b780(WaterObj *arg0, Vec3f *arg1, f32 arg2) {
    Vec3f pt;
    f32 t;
    u16 amp;

    t = ((f64)arg2 + 0.5 - (f64)arg0->f2C) / (f64)(arg0->f30 - arg0->f2C);
    if (t < 0.0f) {
        t = 0.0f;
    }
    amp = (u16)(t * 1024.0f + 1.0f);

    if (arg0->f8 != NULL) {
        func_8004ada0(*arg0->f8, arg0->f4->m, arg1);
    }

    if (arg0->fC != NULL) {
        if (D_8012170a != 0) {
            pt.x = arg1->x - arg0->f4->pos.x;
            pt.y = arg1->y - arg0->f4->pos.y;
            pt.z = arg1->z - arg0->f4->pos.z;
            pt.x = arg0->f4->pos.x + pt.x * 0.7f;
            pt.y = arg0->f4->pos.y + pt.y * 0.7f;
            pt.z = arg0->f4->pos.z + pt.z * 0.7f;
        } else {
            pt = *arg1;
        }
        func_8004b0f4(*arg0->fC, arg0->f4->m, &pt);
        if (arg0->f10 != NULL) {
            func_8004b0f4(*arg0->f10, arg0->f4->m, &pt);
        }
    }

    if (D_8012946c & 1) {
        if (arg0->f14 != NULL) {
            s32 mod = amp;
            Vtx8 *base = arg0->f1C;
            Vtx8 *src = base;
            u16 z = base->z;
            Vtx8 *dst = (*arg0->f14)->verts;

            do {
                src++;
                dst->z = z - (func_80003b60() % mod);
                z = src->z;
                dst++;
            } while (src->z - base->z < 16);
        }
    } else {
        if (arg0->f18 != NULL) {
            s32 mod = amp;
            Vtx8 *base = arg0->f20;
            Vtx8 *src = base;
            u16 z = base->z;
            Vtx8 *dst = (*arg0->f18)->verts;

            do {
                src++;
                dst->z = z - (func_80003b60() % mod);
                z = src->z;
                dst++;
            } while (src->z - base->z < 16);
        }
    }
}
