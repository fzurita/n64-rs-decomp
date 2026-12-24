/* @rodata_f32 0x42652ee1=ovl0_D_80099258 0x3727c5ac=ovl0_D_80099268 0xc0a00000=ovl0_D_8009926c 0x40a00000=ovl0_D_80099270 0x41200000=ovl0_D_80099274 0x3f19999a=ovl0_D_80099278 */
/* @rodata_f64 0x3ff0000000000000=ovl0_D_80099260 */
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
} Vec3_800d3e1c;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800d3e1c;

typedef struct {
    Vec3_800d3e1c pos;
    Vec3_800d3e1c dir;
    Vec3_800d3e1c up;
    Vec3_800d3e1c vel;
    u8 pad30[0x88];
    f32 unkB8;
    f32 unkBC;
    u8 padC0[4];
    u8 unkC4;
} Obj_800d3e1c;

extern void func_80013f98(Vec3_800d3e1c *, Vec3_800d3e1c *, Vec3_800d3e1c *);
extern void func_8001721c(Quat_800d3e1c *, Vec3_800d3e1c *, Vec3_800d3e1c *);
extern f32 func_80017de4(f32);
extern void func_800182cc(Quat_800d3e1c *, s32, f32);
extern void func_800184c0(Quat_800d3e1c *, Vec3_800d3e1c *, f32);
extern void func_8001853c(Quat_800d3e1c *, Quat_800d3e1c *, Quat_800d3e1c *);
extern f32 func_800188a4(Vec3_800d3e1c *);
extern f32 func_80018960(Vec3_800d3e1c *, Vec3_800d3e1c *);
extern void func_80051770(Obj_800d3e1c *);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern Vec3_800d3e1c ovl0_D_8009924c;
extern s32 D_80128c28;

s32 ovl0_func_800d3e1c(Obj_800d3e1c *arg0, f32 arg1) {
    Vec3_800d3e1c down = ovl0_D_8009924c;
    Quat_800d3e1c q1;
    Vec3_800d3e1c v;
    Quat_800d3e1c q2;
    Quat_800d3e1c q3;
    f32 angle;

    angle = func_80017de4(func_80018960(&down, &arg0->dir)) * 57.29578f;
    if (fabs((f64)angle) > 1.0) {
        func_80013f98(&v, &arg0->dir, &down);
        if (func_800188a4(&v) > 0.00001f) {
            if (angle < 0.0f) {
                func_800184c0(&q1, &v, angle < -5.0f ? -5.0f : angle);
            } else if (angle > 0.0f) {
                func_800184c0(&q1, &v, angle > 5.0f ? 5.0f : angle);
            }
            func_800182cc(&q2, arg0->unkC4, arg0->unkBC);
            arg0->unkBC += arg1 * 10.0f;
            func_8001853c(&q2, &q1, &q3);
            func_8001721c(&q3, &arg0->dir, &v);
            arg0->dir = v;
            func_8001721c(&q3, &arg0->up, &v);
            arg0->up = v;
            func_80051770(arg0);
        }
    }
    arg0->unkB8 += arg1 * 0.6f;
    arg0->vel.y += arg0->unkB8;
    arg0->pos.x += arg0->vel.x * arg1;
    arg0->pos.y += arg0->vel.y * arg1;
    arg0->pos.z += arg0->vel.z * arg1;
    angle = func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, 0);
    if (angle <= arg0->pos.y) {
        arg0->pos.y = angle;
        return 1;
    }
    return 0;
}
