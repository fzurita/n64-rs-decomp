/* @rodata_f32 0x42652ee1=ovl0_D_80099c84 */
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
} Vec3_800e4134;

typedef struct {
    Vec3_800e4134 pos;
    Vec3_800e4134 dir;
} Ray_800e4134;

extern void func_80013f98(Vec3_800e4134 *, Vec3_800e4134 *, Vec3_800e4134 *);
extern f32 func_80017de4(f32);
extern f32 func_800188a4(Vec3_800e4134 *);
extern f32 func_800188d0(Vec3_800e4134 *);
extern f32 func_80018960(Vec3_800e4134 *, Vec3_800e4134 *);

f32 ovl0_func_800e4134(Ray_800e4134 *arg0, Vec3_800e4134 *arg1, Vec3_800e4134 *arg2, f32 *arg3) {
    Vec3_800e4134 sp10;
    Vec3_800e4134 sp20;
    f32 dot;
    f32 len;
    f32 angle;

    sp10.x = arg1->x - arg0->pos.x;
    sp10.y = arg1->y - arg0->pos.y;
    sp10.z = arg1->z - arg0->pos.z;
    *arg3 = func_800188a4(&sp10);
    dot = func_80018960(&arg0->dir, &sp10);
    len = func_800188a4(&arg0->dir);
    angle = func_80017de4(dot / (len * func_800188a4(&sp10))) * 57.29578f;
    func_80013f98(&sp20, &arg0->dir, &sp10);
    if (func_800188a4(&sp20) != 0.0f) {
        func_800188d0(&sp20);
    }
    *arg2 = sp20;
    return angle;
}
