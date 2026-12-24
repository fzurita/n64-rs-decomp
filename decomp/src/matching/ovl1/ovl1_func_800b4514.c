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

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct Quad38 {
    u32 f00;
    u32 f04;
    u32 f08;
    u16 idx[4];
    u8 pad14[4];
    u16 u0;
    u16 v0;
    u16 u1;
    u16 v1;
    u16 u2;
    u16 v2;
    Rgba c0;
    Rgba c1;
    Rgba c2;
    Rgba c3;
    s16 f34;
    u16 pad36;
} Quad38;

typedef struct Obj1504 {
    u8 pad00[0x10];
    void *f10;
    u8 pad14[0x8];
    u8 mtxA[0x40];
    void *f5C;
    u8 pad60[0x8];
    u8 mtxB[0x30];
    u8 f98[0xC];
    u32 fA4;
    u8 padA8[4];
    u32 fAC;
    u32 fB0;
    u8 padB4[4];
    void *fB8;
    void *fBC;
    void *fC0;
    u8 padC4[0x30];
    u8 fF4[0xC];
    u32 f100;
    u8 pad104[4];
    u32 f108;
    u32 f10C;
    u8 pad110[4];
    void *f114;
    void *f118;
    void *f11C;
    u8 pad120[0x30];
    u8 f150[8];
    void *f158;
    u32 f15C;
    u8 f160[8];
    void *f168;
    u32 f16C;
    Quad38 qA[29];
    Quad38 qB[29];
    u8 fE20[0x570];
    u8 f1390[0x174];
} Obj1504;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern void func_80017e0c(void *);
extern s32 func_80079d9c(s32, u8);
extern void ovl1_func_800b47d4(Obj1504 *, u8, f32);
extern void ovl1_func_800bbbd4(Obj1504 *, f32, f32);

extern Rgba ovl1_D_800bdc60;
extern Rgba ovl1_D_800bdc74;
extern Rgba ovl1_D_800bdc78;
extern u8 *ovl1_D_800bdfe4;

Obj1504 *ovl1_func_800b4514(void) {
    Obj1504 *obj;
    s32 i;

    obj = func_800020c0(0x1504, 0);
    func_80007ff0(obj, 0, 0x1504);
    func_80017e0c(obj->mtxA);
    func_80017e0c(obj->mtxB);

    obj->f10 = obj->f98;
    obj->f5C = obj->fF4;
    obj->fB8 = obj->f150;
    obj->fBC = obj->fE20;
    obj->fAC = 0x74;
    obj->fC0 = obj->f1390;
    obj->fB0 = 0x1D;
    obj->fA4 = 0x06C6000B;
    obj->f114 = obj->f160;
    obj->f118 = obj->fE20;
    obj->f108 = 0x74;
    obj->f11C = obj->f1390;
    obj->f10C = 0x1D;
    obj->f100 = 0x06D6000B;
    obj->f158 = obj->qA;
    obj->f15C = 0x1D;
    obj->f168 = obj->qB;
    obj->f16C = 0x1D;

    for (i = 0; i < 29; i++) {
        Quad38 *qa = &obj->qA[i];
        Quad38 *qb = &obj->qB[i];
        u32 tex;

        qa->f00 = 0x5E;
        qa->f04 = 0x0E0C9345;
        qa->f08 = 0;
        qb->f00 = 0x5E;
        qb->f04 = 0x0E0C9345;
        qb->f08 = 0;

        tex = func_80079d9c(5, ovl1_D_800bdfe4[i]) << 16;
        qa->f08 = tex;
        qb->f08 = tex;

        qa->idx[0] = i * 4;
        qa->idx[1] = i * 4 + 2;
        qa->idx[2] = i * 4 + 3;
        qa->idx[3] = i * 4 + 1;

        qb->idx[0] = i * 4;
        qb->idx[1] = i * 4 + 1;
        qb->idx[2] = i * 4 + 3;
        qb->idx[3] = i * 4 + 2;

        qb->f34 = i;
        qa->f34 = i;

        qa->u2 = 0x1000;
        qa->v1 = 0x1000;
        qa->u1 = 0x1000;
        qa->v0 = 0x1000;
        qb->u0 = 0x1000;
        qb->v1 = 0x1000;
        qb->u1 = 0x1000;
        qb->v2 = 0x1000;

        qa->c0 = qa->c3 = ovl1_D_800bdc74;
        qa->c1 = qa->c2 = ovl1_D_800bdc78;
        qb->c0 = qb->c1 = qb->c2 = qb->c3 = ovl1_D_800bdc60;

        ovl1_func_800b47d4(obj, (u8)i, 1.0f);
    }

    ovl1_func_800bbbd4(obj, 0.65f, -14.0f);
    return obj;
}
