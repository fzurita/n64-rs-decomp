/* @rodata_f32 0x41bdaf93=ovl0_D_80097ec4,ovl0_D_80097f44 0x41200000=ovl0_D_80097ec8 0x41f00000=ovl0_D_80097ecc,ovl0_D_80097f38,ovl0_D_80097f98 0x3f000000=ovl0_D_80097ed0,ovl0_D_80097f00,ovl0_D_80097f4c 0x40800000=ovl0_D_80097ed4 0x3f19999a=ovl0_D_80097ed8,ovl0_D_80097f40 0x400ccccd=ovl0_D_80097edc 0x40600000=ovl0_D_80097ee0 0x3f800000=ovl0_D_80097ee4,ovl0_D_80097f5c 0x40533333=ovl0_D_80097ee8 0x3f666666=ovl0_D_80097eec 0x409ccccd=ovl0_D_80097ef0 0x3fc00000=ovl0_D_80097ef4 0x40000000=ovl0_D_80097ef8 0x42800000=ovl0_D_80097efc,ovl0_D_80097f34,ovl0_D_80097f54 0x3e000000=ovl0_D_80097f04,ovl0_D_80097f64 0x41cccccd=ovl0_D_80097f10 0x43555555=ovl0_D_80097f20 0x4219999a=ovl0_D_80097f30 0x420c0000=ovl0_D_80097f3c,ovl0_D_80097f9c 0x40400000=ovl0_D_80097f48 0x3ecccccd=ovl0_D_80097f50 0x3f333333=ovl0_D_80097f58 0x3f4ccccd=ovl0_D_80097f60 0x414ccccd=ovl0_D_80097f68 0x422aaaab=ovl0_D_80097f78 0x43a00000=ovl0_D_80097f88 */
/* @rodata_f64 0x402e000000000000=ovl0_D_80097f08 0x4000000000000000=ovl0_D_80097f18 0x3fd3333340000000=ovl0_D_80097f28,ovl0_D_80097f90 0x4028000000000000=ovl0_D_80097f70 0x3ff0000000000000=ovl0_D_80097f80 */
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

extern f64 fabs(f64);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct {
    u8 pad0[0x4C];
    u32 flags;
} ObjCfg;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    ObjCfg *cfg;
    u8 pad38[0x50 - 0x38];
    f32 radius;
    f32 scale;
} BigObj;

extern s32 func_80003b60(void);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void func_80056438(BigObj *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_80061124(Mat3x4 *, f32, f32, s32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern u16 func_80068250(Mat3x4 *, u16, f32, f32, f32, f32);
extern void func_8006c17c(Vec3f *, u16, f32, f32, f32);
extern void func_800864bc(void *, BigObj *, Vec3f *, f32, f32, s32, s32, s32, s32);

extern s32 ovl0_D_80097eac;
extern s32 ovl0_D_80097eb0;
extern Color4 ovl0_D_80097ec0;
extern u8 D_80121733;
extern s32 D_80121740;

void ovl0_func_800be5b8(BigObj *arg0, s32 arg1) {
    Vec3f p;
    Vec3f v;
    Vec3f center;
    Color4 color = ovl0_D_80097ec0;
    Mat3x4 mat;
    f32 sz;
    s32 i;
    s32 count;

    switch (arg1) {
    case 0:
        func_8004fbc4(arg0->model, &ovl0_D_80097eac, 0, &mat, 0, 0);
        center = mat.pos;
        sz = arg0->scale * 23.71073f;
        func_8006c17c(&center, 0xFFFF, sz * 10.0f, sz * 30.0f, 0.5f);
        func_80058ba0(&center, arg0->radius * 4.0f);
        func_80056438(arg0);
        func_800864bc(NULL, arg0, &arg0->vel, 24.0f, 0.6f, 0, 0x20, 0x7D, 0x50);
        if (D_80121733 != 0) {
            count = 0x50;
        do_fx:
            func_80067184(0x8002, &center, NULL, NULL, sz * 2.2f, sz * 3.5f, 1.0f, 1.0f);
            func_80067184(0x8003, &center, NULL, NULL, sz * 2.0f, sz * 3.3f, 1.0f, 0.9f);
            func_80067184(1, &center, NULL, &color, sz, sz * 4.9f, 1.5f, 2.0f);
        } else {
            switch (D_80121740) {
            case 3:
            case 6:
            case 9:
            case 13:
                count = 15;
                break;
            default:
                count = 0x28;
                goto do_fx;
            }
        }
        for (i = 0; i < count; i++) {
            f32 a;
            f32 b;
            f32 c;
            func_80066b2c(&p, &v, arg0->radius * 0.5f, 0xA0, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            func_80066e00(&v, 1.5f, 3.0f);
            a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 8.0f)) + 15.0);
            b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
            c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
            func_80066e84(&p, &v, a, b, c);
        }
        func_80061124(&mat, arg0->scale * 38.4f, arg0->scale * 64.0f, 0xC);
        func_8004fbc4(arg0->model, &ovl0_D_80097eb0, 0, &mat, 0, 0);
        func_80061124(&mat, arg0->scale * 30.0f, arg0->scale * 35.0f, 0xC);
        break;
    case 1:
        func_8004fbc4(arg0->model, &ovl0_D_80097eb0, 0, &mat, 0, 0);
        center = mat.pos;
        sz = arg0->scale * 23.71073f;
        func_800864bc(NULL, arg0, &arg0->vel, 24.0f, 0.6f, 0, 0x20, 0x7D, 0x50);
        center.y -= 0.5f;
        func_80058ba0(&center, sz * 3.0f);
        func_80067184(2, &center, NULL, NULL, sz * 0.4f, sz * 0.7f, 1.0f, 1.0f);
        func_80068250(&mat, 0xFFFF, 2.0f, sz, 0.8f, 0.6f);
        for (i = 0; i < 12; i++) {
            f32 a;
            f32 b;
            f32 c;
            func_80066b2c(&p, &v, arg0->radius * 0.125f, 0xA0, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            func_80066e00(&v, 1.5f, 3.0f);
            a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
            b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f)) + 1.0);
            c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.3f);
            func_80066e84(&p, &v, a, b, c);
        }
        func_80056438(arg0);
        func_80061124(&mat, arg0->scale * 30.0f, arg0->scale * 35.0f, 0xC);
        arg0->cfg->flags |= 0x40000000;
        break;
    }
}
