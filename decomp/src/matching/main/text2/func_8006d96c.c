#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 c[4];
} Col4;

typedef struct {
    u8 pad_0x00[0x104];
    u16 f_0x104[2];
    u16 f_0x108[2];
    Vec3 pts[2];
    u8 f_0x124;
} Obj6d96c;

extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern s32 func_80003b60(void);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_80058ba0(Vec3 *, f32);
extern void func_80067184(s32, Vec3 *, Vec3 *, Col4 *, f32, f32, f32, f32);
extern void func_80036144(u16);

extern double fabs(double);

void func_8006d96c(Obj6d96c *obj, u8 idx) {
    Vec3 v0;
    Vec3 v1;
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Col4 col = {{0xFF, 0xFF, 0xFF, 0x80}};
    u8 i;

    for (i = 0; i < 12; i++) {
        f32 a, b, c;
        func_80066b2c(&v0, &v1, 1.5f, 120, 0, 0);
        v0.x = (&obj->pts[idx])->x + v0.x;
        v0.y = (&obj->pts[idx])->y + v0.y;
        v0.z = (&obj->pts[idx])->z + v0.z;
        func_80066e00(&v1, 2.0f, 4.0f);
        a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
        b = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.0078125f)) + 1.0) * 3.0 + 6.0);
        c = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.6f) * 1.5);
        func_80066e84(&v0, &v1, a, b, c);
        if (i & 1) {
            func_80066b2c(&v0, &v1, 5.0f, 120, 0, 0);
            func_80066e00(&v0, 0.25f, 1.5f);
            v0.x = (&obj->pts[idx])->x + v0.x;
            v0.y = (&obj->pts[idx])->y + v0.y;
            v0.z = (&obj->pts[idx])->z + v0.z;
            func_80058ba0(&v0, ((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.0625f + 10.0f);
        }
    }

    func_80067184(0, &obj->pts[idx], &up, &col, 0.5f, 15.0f, 1.5f, 0.5f);
    func_80067184(0, &obj->pts[idx], &up, &col, 0.5f, 14.0f, 1.5f, 1.0f);
    func_80067184(0, &obj->pts[idx], &up, &col, 0.5f, 13.0f, 1.5f, 1.5f);
    func_80067184(2, &obj->pts[idx], &up, &col, 0.5f, 12.0f, 0.75f, 0.25f);
    func_80036144(obj->f_0x108[idx]);
    obj->f_0x108[idx] = 0xFFFF;
    obj->f_0x104[idx] = 0xFFFF;
    obj->f_0x124++;
}
