/* @rodata_f32 0x3f99999a=ovl0_D_80098b08 0x42652ee1=ovl0_D_80098b0c,ovl0_D_80098b34 0x42870000=ovl0_D_80098b10 0x38d1b717=ovl0_D_80098b14,ovl0_D_80098b3c 0x3f19999a=ovl0_D_80098b18 0x3e4ccccd=ovl0_D_80098b1c,ovl0_D_80098b48 0x3f000000=ovl0_D_80098b20,ovl0_D_80098b44,ovl0_D_80098b4c 0x40400000=ovl0_D_80098b24 0x40000000=ovl0_D_80098b28,ovl0_D_80098b38 0x3f666666=ovl0_D_80098b2c 0x3f75c28f=ovl0_D_80098b30 0x40a00000=ovl0_D_80098b40 */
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
} Vec3f;

typedef struct {
    f32 q[4];
} Quat;

typedef struct {
    Vec3f pos;
    Vec3f normal;
    u8 pad18[0x28 - 0x18];
} GroundInfo;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    s32 model;
    s32 unk34;
    s32 ai;
    s32 unk3C;
    s32 unk40;
    f32 scale;
    u8 pad48[8];
    u16 unk50;
    u16 pad52;
    f32 timer;
    f32 height_off;
    u8 state;
    u8 pad5D[3];
    f32 snd_timer;
    f32 ground_y;
} CrashObj;

extern void func_8000227c(s32);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800182cc(Quat *, u8, f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern f32 func_800188a4(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80036144(u16);
extern void func_800513b0(s32, CrashObj *, f32);
extern void func_80051770(CrashObj *);
extern f32 func_8005c7e0(f32, f32, s32 *, GroundInfo *);
extern void func_800864bc(void *, CrashObj *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800e3ae0(s32, s32);
extern u8 ovl0_func_800eb8f0(s32, f32, s32);
extern Vec3f ovl0_D_80098afc;
extern s32 D_80128c28;

s32 ovl0_func_800ca694(CrashObj *arg0, f32 arg1) {
    Vec3f down = ovl0_D_80098afc;
    GroundInfo ground;
    Quat q0;
    Vec3f axis;
    Quat q1;
    Quat q2;

    CrashObj *p = arg0;
    if (arg0->state == 2) {
        f32 ang;
        arg0->vel.y += arg1 * 1.2f;
        ang = func_80017de4(func_80018960(&down, &arg0->fwd)) * 57.29578f;
        if (ang > 67.5f) {
            func_80013f98(&axis, &arg0->fwd, &down);
            if (func_800188a4(&axis) > 0.0001f) {
                func_800182cc(&q1, 2, 2.0f);
                func_800183d4(&q2, &axis, (ang > 0.6f) ? 0.6f : ang);
                func_8001853c(&q2, &q1, &q0);
                func_8001721c(&q0, &arg0->fwd, &arg0->fwd);
                func_8001721c(&q0, &arg0->up, &arg0->up);
            }
        }
        p->pos.x += p->vel.x * arg1;
        p->pos.y += p->vel.y * arg1;
        p->pos.z += p->vel.z * arg1;
        ovl0_func_800eb8f0(arg0->ai, arg1, 10);
        func_80051770(arg0);
        ang = func_8005c7e0(p->pos.x, p->pos.z, &D_80128c28, &ground);
        if (ang <= p->pos.y - arg0->height_off) {
            arg0->ground_y = ang;
            p->pos.y = ang - arg0->height_off;
            arg0->state = 3;
            arg0->timer = 0.0f;
            func_800864bc(NULL, arg0, &arg0->vel, 14.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            arg0->snd_timer = 0.5f;
            if (arg0->unk50 != 0xFFFF) {
                func_80036144(arg0->unk50);
                arg0->unk50 = 0xFFFF;
            }
            if (arg0->unk3C != 0) {
                func_8000227c(arg0->unk3C);
                arg0->unk3C = 0;
            }
        }
    } else {
        arg0->timer += arg1;
        if (arg0->timer < 3.0f) {
            f32 ang;
            arg0->pos.x += arg0->vel.x * arg1;
            arg0->pos.z += arg0->vel.z * arg1;
            arg0->pos.y = func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, &ground) - arg0->height_off;
            if (arg0->pos.y < arg0->ground_y) {
                if (arg0->timer < 2.0f) {
                    func_800184c0(&q0, &arg0->up, 2.0f);
                    func_8001721c(&q0, &arg0->fwd, &arg0->fwd);
                    func_8001721c(&q0, &arg0->up, &arg0->up);
                    func_80051770(arg0);
                }
                arg0->ground_y = arg0->pos.y;
                arg0->vel.x *= 0.9f;
                arg0->vel.z *= 0.9f;
            } else {
                arg0->vel.x *= 0.96f;
                arg0->vel.z *= 0.96f;
            }
            ang = func_80017de4(func_80018960(&ground.normal, &arg0->up)) * 57.29578f;
            if (ang > 2.0f) {
                func_80013f98((Vec3f *)&q1, &arg0->up, &ground.normal);
                if (func_800188a4((Vec3f *)&q1) > 0.0001f) {
                    func_800183d4(&q0, (Vec3f *)&q1, (ang > 5.0f) ? 5.0f : ang);
                    func_8001721c(&q0, &arg0->fwd, &arg0->fwd);
                    func_8001721c(&q0, &arg0->up, &arg0->up);
                    func_80051770(arg0);
                }
            }
            arg0->snd_timer -= arg1;
            if (arg0->snd_timer <= 0.0f) {
                arg0->snd_timer = 0.5f;
                func_800864bc(NULL, arg0, &arg0->vel, 14.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            }
            if (ovl0_func_800eb8f0(arg0->ai, arg1, 10) == 1) {
                arg0->timer = 0.0f;
            }
        } else {
            ovl0_func_800e3ae0(arg0->ai, arg0->unk34);
            arg0->state = 4;
            func_800864bc(NULL, arg0, &arg0->vel, 24.0f, 0.5f, 0, 0x21, 0x7E, 0x32);
        }
    }
    func_800513b0(arg0->model + 0x28, arg0, arg0->scale);
    return 0;
}
