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
} Vec3_800e3ee4;

typedef struct {
    Vec3_800e3ee4 pos;
    Vec3_800e3ee4 dir;
} Ray_800e3ee4;

extern void func_80013f98(Vec3_800e3ee4 *, Vec3_800e3ee4 *, Vec3_800e3ee4 *);
extern f32 func_80017de4(f32);
extern f32 func_800188a4(Vec3_800e3ee4 *);
extern f32 func_800188d0(Vec3_800e3ee4 *);
extern f32 func_80018960(Vec3_800e3ee4 *, Vec3_800e3ee4 *);

s32 ovl0_func_800e3ee4(Ray_800e3ee4 *arg0, f32 arg1, f32 arg2, Vec3_800e3ee4 *arg3, s32 arg4, Vec3_800e3ee4 *arg5) {
    Vec3_800e3ee4 sp10;
    Vec3_800e3ee4 sp20;
    f32 dot;
    f32 len;
    f32 cosA;

    sp10.x = arg3->x - arg0->pos.x;
    sp10.y = arg3->y - arg0->pos.y;
    sp10.z = arg3->z - arg0->pos.z;
    if ((arg1 * arg1) < ((sp10.x * sp10.x) + (sp10.z * sp10.z))) {
        return 0;
    }
    func_800188d0(&sp10);
    dot = func_80018960(&arg0->dir, &sp10);
    len = func_800188a4(&arg0->dir);
    cosA = dot / (len * func_800188a4(&sp10));
    if (cosA < arg2) {
        return 0;
    }
    func_80017de4(cosA);
    func_80013f98(&sp20, &arg0->dir, &sp10);
    if (func_800188a4(&sp20) != 0.0f) {
        func_800188d0(&sp20);
    }
    *arg5 = sp20;
    return 1;
}
