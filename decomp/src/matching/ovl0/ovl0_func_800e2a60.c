/* @rodata_f32 0x42652ee1=ovl0_D_80099c50 */
/* @rodata_f64 0x3fb99999a0000000=ovl0_D_80099c58 */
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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 pos; Vec3 fwd; Vec3 up; Vec3 vel; } Body30;
typedef struct { f32 x, y, z, w; } Quat;
typedef struct { u8 pad[8]; Body30 *frame; void *inst; } GameObj;
extern void func_80013944(void *, void *, s32);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern f32 func_800188a4(Vec3 *);
extern void func_800188d0(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern u16 func_80036ff8(u16, s32);
extern GameObj *func_8003750c(u16);
extern void func_8005f6bc(void *, Body30 *);
extern void ovl0_func_800e45b0(Body30 *, Body30 *, f32, Vec3 *);
static inline f32 calc_ang(Body30 *arg1, Vec3 *target, Vec3 *outAxis) {
    Vec3 diff;
    Vec3 axis;
    f32 dot, len, ang;
    diff.x = target->x - arg1->pos.x;
    diff.y = target->y - arg1->pos.y;
    diff.z = target->z - arg1->pos.z;
    dot = func_80018960(&arg1->fwd, &diff);
    len = func_800188a4(&arg1->fwd);
    ang = func_80017de4(dot / (len * func_800188a4(&diff))) * 57.29578f;
    func_80013f98(&axis, &arg1->fwd, &diff);
    if (func_800188a4(&axis) != 0.0f) {
        func_800188d0(&axis);
    }
    *outAxis = axis;
    return ang;
}
static inline Body30 *get_target_frame(u8 *arg0, Body30 *buf) {
    GameObj *obj = func_8003750c(func_80036ff8(*(u16 *)(arg0 + 0x130), 0));
    if (obj->inst == NULL) {
        return obj->frame;
    }
    func_80013944(buf, obj->frame, 0x30);
    func_8005f6bc(obj->inst, buf);
    return buf;
}
void ovl0_func_800e2a60(u8 *arg0, Body30 *arg1, f32 arg2, f32 arg3) {
    Body30 tmpBody;
    Vec3 target;
    Body30 *src;
    f32 ang;
    src = get_target_frame(arg0, &tmpBody);
    ovl0_func_800e45b0(arg1, src, arg2, &target);
    tmpBody.pos = target;
    ang = calc_ang(arg1, &tmpBody.pos, &target);
    if (__builtin_fabs((f64)ang) > (f64)0.1f) {
        Quat rot;
        if (ang > arg3) {
            ang = arg3;
        } else if (ang < -arg3) {
            ang = -arg3;
        }
        func_800183d4(&rot, &target, ang);
        func_8001721c(&rot, &arg1->fwd, &arg1->fwd);
        func_8001721c(&rot, &arg1->up, &arg1->up);
    }
}
