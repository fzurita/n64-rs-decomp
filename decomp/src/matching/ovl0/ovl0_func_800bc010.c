/* @rodata_f32 0x3f000000=ovl0_D_80097c70,ovl0_D_80097c98 0x42652ee1=ovl0_D_80097c74 0x41700000=ovl0_D_80097c78 0xc1700000=ovl0_D_80097c7c 0x42800000=ovl0_D_80097c88 0x3d000000=ovl0_D_80097c8c 0x3f7ae148=ovl0_D_80097c9c 0x3f800000=ovl0_D_80097ca0,ovl0_D_80097ca4 0x3f666666=ovl0_D_80097ca8 0x3d4ccccd=ovl0_D_80097cac 0x3f8ccccd=ovl0_D_80097cb0 0x40a00000=ovl0_D_80097cb4 0x3f99999a=ovl0_D_80097cb8 0x400ccccd=ovl0_D_80097cbc */
/* @rodata_f64 0x3f1a36e2e0000000=ovl0_D_80097c80 0x3ff0000000000000=ovl0_D_80097c90 */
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
    f32 q[4];
} Quat;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[8];
    s32 ai;
    s32 unk3C;
    u8 pad40[8];
    f32 pulse;
    f32 pulse_cur;
    f32 pulse_mul;
    s32 unk54;
    f32 timer;
    u8 pad5C[0x6C - 0x5C];
    Vec3f goal;
    f32 speed;
    Vec3f spin_axis;
    f32 spin_speed;
    u8 pad8C[0xE1 - 0x8C];
    s8 unkE1;
    s16 state;
} ProbeObj;

extern void func_8000227c(s32);
extern s32 func_80003b60(void);
extern f32 func_80016ce0(f32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern void func_80018918(Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80051770(ProbeObj *);
extern f32 func_8005c7e0(f32, f32, s32 *, void *);
extern s32 func_8005e338(f32, f32, s32 *);
extern u8 ovl0_func_800eb8f0(s32, f32, s32);

extern s32 D_80128c28;

void ovl0_func_800bc010(ProbeObj *arg0, f32 arg1) {
    Vec3f diff;
    Vec3f flat_fwd;
    Quat q;
    Quat q2;
    f32 f;

    switch (arg0->state) {
    case 1:
        diff.x = arg0->goal.x - arg0->pos.x;
        diff.y = arg0->goal.y - arg0->pos.y;
        diff.z = arg0->goal.z - arg0->pos.z;
        func_80018918(&arg0->vel, &diff);
        if (func_800188a4(&diff) > 0.5f) {
            f32 max_f;
            diff.y = 0.0f;
            func_800188d0(&diff);
            flat_fwd.x = arg0->fwd.x;
            flat_fwd.y = 0.0f;
            flat_fwd.z = arg0->fwd.z;
            func_800188d0(&flat_fwd);
            f = -func_80016ce0(func_80018960(&flat_fwd, &diff)) * 57.29578f;
            max_f = arg1 * 15.0f;
            if (fabs((f64)f) > (f64)max_f) {
                f = (f < 0.0f) ? (arg1 * -15.0f) : max_f;
            }
            if (fabs((f64)f) > (f64)0.0001f) {
                func_800184c0(&q, &arg0->up, f);
                func_8001721c(&q, &arg0->fwd, &arg0->fwd);
                func_80051770(arg0);
            }
            arg0->vel.x *= arg0->speed;
            arg0->vel.y *= arg0->speed;
            arg0->vel.z *= arg0->speed;
            arg0->pos.x += arg0->vel.x * arg1;
            arg0->pos.y += arg0->vel.y * arg1;
            arg0->pos.z += arg0->vel.z * arg1;
        } else {
            f32 t;
            arg0->state = 0;
            arg0->unk54 = 0;
            t = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f)) + 1.0);
            arg0->vel.x = 0.0f;
            arg0->vel.y = 0.0f;
            arg0->vel.z = 0.0f;
            arg0->timer = t;
        }
    case 0:
        if (arg0->pulse_cur > 0.0f) {
            if (arg0->pulse > 0.5f) {
                arg0->pulse_mul *= 0.98f;
                if (arg0->pulse_mul < 1.0f) {
                    arg0->pulse_mul = 1.0f;
                }
            }
            arg0->pulse_cur *= arg0->pulse_mul;
            arg0->pulse = arg0->pulse_cur;
            if (arg0->pulse_mul == 1.0f || arg0->pulse >= 1.0f) {
                arg0->pulse_cur = 0.0f;
            }
        } else {
            arg0->pulse *= 0.9f;
            if (arg0->pulse < 0.05f) {
                arg0->pulse_cur = 0.05f;
                arg0->pulse_mul = 1.1f;
            }
        }
        break;
    case 2:
    case 3:
        func_800184c0(&q2, &arg0->spin_axis, arg0->spin_speed * arg1 * 5.0f);
        func_8001721c(&q2, &arg0->fwd, &arg0->fwd);
        func_8001721c(&q2, &arg0->up, &arg0->up);
        if (arg0->state == 3) {
            arg0->vel.y += arg1 * 1.2f;
            arg0->timer -= arg1;
            if (arg0->timer <= 0.0f) {
                arg0->unkE1 = 1;
                goto set_state4;
            }
        } else {
            arg0->vel.y += arg1 * 2.2f;
        }
        arg0->pos.y += arg0->vel.y * arg1;
        arg0->pos.x += arg0->vel.x * arg1;
        arg0->pos.z += arg0->vel.z * arg1;
        if (ovl0_func_800eb8f0(arg0->ai, arg1, 10) == 1) {
        set_state4:
            arg0->state = 4;
            if (arg0->unk3C != 0) {
                func_8000227c(arg0->unk3C);
                arg0->unk3C = 0;
            }
        } else {
            f = func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, NULL);
            if (f < arg0->pos.y) {
                arg0->unkE1 = 2;
                arg0->pos.y = f;
                arg0->state = (func_8005e338(arg0->pos.x, arg0->pos.z, &D_80128c28) == 0) ? 4 : 5;
                if (arg0->unk3C != 0) {
                    func_8000227c(arg0->unk3C);
                    arg0->unk3C = 0;
                }
            }
        }
        break;
    }
}
