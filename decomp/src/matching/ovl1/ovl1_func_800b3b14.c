/* @rodata_f32 0x3e122d0e=ovl1_D_8009983c 0x3f800000=ovl1_D_80099840 0x3ba3d70a=ovl1_D_80099844 0x3d23d70a=ovl1_D_80099848 0x3da3d70a=ovl1_D_8009984c 0x43600000=ovl1_D_80099850 0x42800000=ovl1_D_80099854 0x3c800000=ovl1_D_80099858 0x3d000000=ovl1_D_8009985c 0x3eb69985=ovl1_D_80099860 0x403373e2=ovl1_D_80099864 0x40e02b0b=ovl1_D_80099868 */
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

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct CtrlDef {
    f32 x0, y0;
    f32 x1, y1;
    f32 x2, y2;
} CtrlDef;

typedef struct Quad34 {
    u32 f00;
    u32 f04;
    u32 f08;
    u16 idx[4];
    u8 pad14[0x10];
    Rgba c0;
    Rgba c1;
    Rgba c2;
    Rgba c3;
} Quad34;

typedef struct CtrlBtn {
    u8 pad00[0x20];
    f32 f20, f24;
    f32 f28, f2C;
    f32 f30, f34;
    u8 pad38[0x10];
    void *f48;
    u8 pad4C[8];
    u8 mtx[0x30];
    u8 f84[0xC];
    u32 f90;
    u8 pad94[4];
    u32 f98;
    u8 pad9C[8];
    void *fA4;
    Vec3 *fA8;
    u8 padAC[0x34];
    u8 fE0[8];
    void *fE8;
    u32 fEC;
    Quad34 q[2];
    Vec3 boxVerts[4];
    Vec3 lineVerts[4];
} CtrlBtn;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern void func_800188d0(Vec3 *);

extern Rgba ovl1_D_800bdc64;
extern CtrlDef ovl1_D_800bde94[14];

CtrlBtn *ovl1_func_800b3b14(void) {
    Vec3 perp;
    Vec3 dir;
    Vec3 zAxis;
    Vec3 p0;
    Vec3 p1;
    CtrlBtn *btns;
    u32 i;
    u32 j;

    btns = func_800020c0(0x1810, 0);
    func_80007ff0(btns, 0, 0x1810);

    for (i = 0; i < 14; i++) {
        Vec3 *box;
        Vec3 *line;

        func_80017e0c(btns[i].mtx);
        btns[i].f48 = btns[i].f84;
        btns[i].fA4 = btns[i].fE0;
        btns[i].fA8 = btns[i].boxVerts;
        btns[i].f98 = 8;
        btns[i].f90 = 0x60009;
        btns[i].fE8 = btns[i].q;
        btns[i].fEC = 2;
        box = btns[i].boxVerts;

        btns[i].f30 = ovl1_D_800bde94[i].x0;
        btns[i].f34 = (ovl1_D_800bde94[i].y0 - 224.0f) + 64.0f;
        btns[i].f28 = ovl1_D_800bde94[i].x1;
        btns[i].f2C = ovl1_D_800bde94[i].y1;
        btns[i].f20 = ovl1_D_800bde94[i].x2;
        btns[i].f24 = ovl1_D_800bde94[i].y2;

        p0.x = btns[i].f20;
        p0.y = btns[i].f24;
        p0.z = 0.0f;
        p1.x = (btns[i].f30 / 64.0f) + btns[i].f28;
        p1.y = (btns[i].f34 / 32.0f) + btns[i].f2C;
        p1.z = 0.0f;

        dir.x = p1.x - p0.x;
        dir.y = p1.y - p0.y;
        dir.z = p1.z - p0.z;
        dir.x *= 0.35664f;
        dir.y *= 0.14275f;
        func_800188d0(&dir);

        zAxis.x = 0.0f;
        zAxis.y = 0.0f;
        zAxis.z = 1.0f;
        func_80013f98(&perp, &dir, &zAxis);

        perp.x *= 0.005f;
        perp.y *= 0.005f;
        perp.z *= 0.005f;
        perp.x *= 2.803948f;
        perp.y *= 7.0052543f;

        line = btns[i].lineVerts;
        line[0].x = p0.x - perp.x;
        line[0].y = p0.y - perp.y;
        line[1].x = p0.x + perp.x;
        line[1].y = p0.y + perp.y;
        line[2].x = p1.x - perp.x;
        line[2].y = p1.y - perp.y;
        line[3].x = p1.x + perp.x;
        line[3].y = p1.y + perp.y;

        box[0].x = btns[i].f20 - 0.04f;
        box[0].y = btns[i].f24 - 0.08f;
        box[1].x = btns[i].f20 + 0.04f;
        box[1].y = btns[i].f24 - 0.08f;
        box[2].x = btns[i].f20 - 0.04f;
        box[2].y = btns[i].f24 + 0.08f;
        box[3].x = btns[i].f20 + 0.04f;
        box[3].y = btns[i].f24 + 0.08f;

        func_800180f0(btns[i].mtx, 0.35664f, 0.14275f, 1.0f);
        func_80017e4c(btns[i].mtx, 0.0f, 0.083333336f, 2.41421f);

        for (j = 0; j < 2; j++) {
            Quad34 *q = &btns[i].q[j];
            q->f00 = 0x9E;
            q->f04 = 0x0D0C9005;
            q->f08 = 0;
            q->f00 &= ~0x14;
            q->f08 = 0;
            q->idx[0] = j * 4;
            q->idx[1] = j * 4 + 1;
            q->idx[2] = j * 4 + 3;
            q->idx[3] = j * 4 + 2;
            q->c0 = q->c1 = q->c2 = q->c3 = ovl1_D_800bdc64;
        }
    }

    return btns;
}
