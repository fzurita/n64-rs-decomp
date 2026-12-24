/* @rodata_f32 0x42652ee1=ovl0_D_80099c80 */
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
typedef struct { Vec3 pos; Vec3 fwd; } Frame18;
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern f32 func_80017de4(f32);
extern f32 func_800188a4(Vec3 *);
extern void func_800188d0(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
f32 ovl0_func_800e402c(Frame18 *arg0, Vec3 *arg1, Vec3 *arg2) {
    Vec3 diff;
    Vec3 axis;
    f32 dot, len, ang;
    diff.x = arg1->x - arg0->pos.x;
    diff.y = arg1->y - arg0->pos.y;
    diff.z = arg1->z - arg0->pos.z;
    dot = func_80018960(&arg0->fwd, &diff);
    len = func_800188a4(&arg0->fwd);
    ang = func_80017de4(dot / (len * func_800188a4(&diff))) * 57.29578f;
    func_80013f98(&axis, &arg0->fwd, &diff);
    if (func_800188a4(&axis) != 0.0f) {
        func_800188d0(&axis);
    }
    *arg2 = axis;
    return ang;
}
