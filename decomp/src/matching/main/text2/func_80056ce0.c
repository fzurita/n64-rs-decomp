/* @rodata_f32 0x42652ee1=D_800323a0 0x3727c5ac=D_800323b0 0xc1700000=D_800323b4 0x41700000=D_800323b8 0x3ecccccd=D_800323bc */
/* @rodata_f64 0x3ff0000000000000=D_800323a8 */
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
    f32 x, y, z;
} Vec3f;

typedef struct {
    f32 w, x, y, z;
} Quat;

typedef struct {
    s32 unk0;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0x24];
    f32 speed;
    f32 fallVel;
} FallObj;

extern double fabs(double);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80051770(Vec3f *);
extern Vec3f D_80032394;

void func_80056ce0(FallObj *arg0, f32 arg1) {
    Vec3f down;
    Quat q;
    Vec3f axis;
    f32 ang;

    down = D_80032394;
    ang = func_80017de4(func_80018960(&down, &arg0->fwd)) * 57.29578f;
    if (fabs((f64)ang) > 1.0) {
        func_80013f98(&axis, &arg0->fwd, &down);
        if (func_800188a4(&axis) > 0.00001f) {
            if (ang < 0.0f) {
                func_800184c0(&q, &axis, (ang < -15.0f) ? -15.0f : ang);
            } else if (ang > 0.0f) {
                func_800184c0(&q, &axis, (ang > 15.0f) ? 15.0f : ang);
            }
            func_8001721c(&q, &arg0->fwd, &axis);
            arg0->fwd = axis;
            func_8001721c(&q, &arg0->up, &axis);
            arg0->up = axis;
            func_80051770(&arg0->pos);
        }
    }
    {
        f32 vx = arg0->fwd.x * arg0->speed;
        f32 vy = arg0->fwd.y * arg0->speed;
        f32 vz;
        arg0->fallVel += 0.4f;
        vz = arg0->fwd.z * arg0->speed;
        arg0->vel.x = vx;
        arg0->vel.y = vy + arg0->fallVel;
        arg0->vel.z = vz;
        arg0->pos.x += arg0->vel.x * arg1;
        arg0->pos.y += arg0->vel.y * arg1;
        arg0->pos.z += arg0->vel.z * arg1;
    }
}
