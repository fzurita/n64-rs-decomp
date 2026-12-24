/* @rodata_f32 0x40800000=ovl0_D_80098560 0x3f19999a=ovl0_D_80098564 0x3f99999a=ovl0_D_80098568,ovl0_D_800985b0 0x3f4ccccd=ovl0_D_8009856c 0x3f000000=ovl0_D_80098570,ovl0_D_80098578 0x42800000=ovl0_D_80098574,ovl0_D_800985c0,ovl0_D_800985c8 0x3d000000=ovl0_D_8009857c 0x40a00000=ovl0_D_80098580,ovl0_D_800985bc 0x3c000000=ovl0_D_80098590 0x43555555=ovl0_D_800985a0 0x3fc00000=ovl0_D_800985b4 0x40400000=ovl0_D_800985b8 0x3c800000=ovl0_D_800985c4 0x3d800000=ovl0_D_800985cc */
/* @rodata_f64 0x4044000000000000=ovl0_D_80098588 0x3ff0000000000000=ovl0_D_80098598 0x3fd3333340000000=ovl0_D_800985a8 0x4010000000000000=ovl0_D_800985d0 */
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
    Vec3f vel;
} ObjFrame;

typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;

typedef struct {
    Vec3f pos;
    u8 padC[0x2C];
    ObjAI *ai;
    u8 pad3C[0x10];
    f32 radius;
    u8 pad50[0xE];
    s16 state;
    u8 pad60[0x10];
    Vec3f spin_axis;
    f32 spin_speed;
    u8 pad80[0xC5 - 0x80];
    u8 unkC5;
} ShipObj;

extern s32 func_80003b60(void);
extern void c_memcpy(void *, void *, s32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern void func_80058ba0(ShipObj *, f32);
extern void func_80063f90(u16, ShipObj *, f32, f32, f32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_800672c0(s32, ObjFrame *, s32, f32, f32, f32);
extern u16 func_80068250(ShipObj *, u16, f32, f32, f32, f32);
extern void func_800686d8(ShipObj *, u16, f32, f32, s32, f32);

void ovl0_func_800c4d3c(ShipObj *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec3f v;
    Vec3f p;
    ObjFrame frame;
    s32 mode = 0;

    if (arg3 == 0xC) {
        mode = 2;
    }
    switch (mode) {
    case 0:
        func_80058ba0(arg0, arg0->radius * 4.0f);
        arg0->state = 4;
        c_memcpy(&frame, arg0, 0x30);
        if (arg0->unkC5 == 0) {
            frame.vel.x = arg0->radius;
            frame.vel.y = arg0->radius;
            frame.vel.z = arg0->radius;
        } else {
            frame.vel.x = arg0->radius * 0.6f;
            frame.vel.y = arg0->radius * 0.6f;
            frame.vel.z = arg0->radius * 0.6f;
        }
        func_800672c0(2, &frame, 0, arg0->radius * 0.8f, arg0->radius * 1.2f, 0.5f);
        func_80068250(arg0, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
        {
            s32 count = ((s16)func_80003b60() % 5) + 5;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                func_80066b2c(&p, &v, arg0->radius * 0.5f, 0x87, 0, 0);
                p.x += arg0->pos.x;
                p.y += arg0->pos.y;
                p.z += arg0->pos.z;
                func_80066e00(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f * 5.0f)) + 40.0);
                b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 1.0);
                c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                func_80066e84(&p, &v, a, b, c);
            }
        }
        break;
    case 1:
        arg0->state = 2;
        switch ((s16)func_80003b60() % 3) {
        case 0:
            func_80068250(arg0, arg0->ai->obj_id, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case 1:
            func_80063f90(arg0->ai->obj_id, arg0, 0.6f, 20.0f, 3.0f);
            break;
        case 2:
            func_800686d8(arg0, arg0->ai->obj_id, 1.0f, 0.5f, 0, 5.0f);
            break;
        }
        break;
    case 2:
    default:
        arg0->state = 2;
        break;
    }
    do {
        arg0->spin_axis.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.y = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
    } while (func_800188a4(&arg0->spin_axis) == 0.0f);
    func_800188d0(&arg0->spin_axis);
    arg0->spin_speed = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.0625f)) + 4.0);
}
