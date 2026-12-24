/* @rodata_f32 0xbd0ae74f=ovl0_D_8009997c 0x4159d5d0=ovl0_D_80099980 0xc0d6a8ac=ovl0_D_80099984 0x42652ee1=ovl0_D_80099988,ovl0_D_800999a0 0x3a83126f=ovl0_D_8009998c,ovl0_D_800999a4 0x41c80000=ovl0_D_80099990,ovl0_D_80099998 0xc1c80000=ovl0_D_80099994,ovl0_D_8009999c 0x41f00000=ovl0_D_800999a8 */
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
} Vec3_800db964;

typedef struct {
    f32 x, y, z, w;
} Quat_800db964;

typedef struct {
    f32 m[12];
} Mat_800db964;

typedef struct {
    u8 pad0[0x38];
    s32 f_0x38;
    u8 pad3C[0x18];
    f32 f_0x54;
    f32 f_0x58;
    u8 pad5C[0x08];
    f32 yaw;
    f32 pitch;
} Obj_800db964;

extern void func_80013e38(Mat_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern void func_80013f98(Vec3_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern void func_8001700c(Mat_800db964 *, Mat_800db964 *);
extern void func_8001721c(Quat_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern f32 func_80017de4(f32);
extern void func_80017f78(Mat_800db964 *, f32);
extern void func_80018128(Mat_800db964 *, f32);
extern void func_800181b4(Mat_800db964 *, f32);
extern void func_800184c0(Quat_800db964 *, Vec3_800db964 *, f32);
extern f32 func_800188a4(Vec3_800db964 *);
extern void func_800188d0(Vec3_800db964 *);
extern void func_80018918(Vec3_800db964 *, Vec3_800db964 *);
extern f32 func_80018960(Vec3_800db964 *, Vec3_800db964 *);
extern void func_800513b0(Mat_800db964 *, Obj_800db964 *, f32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern void *ovl0_func_800e4474(s32, void *);
extern void ovl0_func_800e45b0(Obj_800db964 *, void *, f32, Vec3_800db964 *);
extern Vec3_800db964 ovl0_D_800fcd5c;

void ovl0_func_800db964(Obj_800db964 *arg0, f32 arg1) {
    if (ovl0_func_800e217c(arg0->f_0x38) == 1 && ovl0_func_800e2468(arg0->f_0x38) == 1) {
        Mat_800db964 mat;
        Mat_800db964 inv;
        Vec3_800db964 target;
        Vec3_800db964 cur;
        Vec3_800db964 aim;
        u8 tmp[0x30];
        f32 ang;

        ovl0_func_800e45b0(arg0, ovl0_func_800e4474(arg0->f_0x38, tmp), 10.0f, &aim);
        func_800513b0(&mat, arg0, 1.0f);
        func_8001700c(&inv, &mat);
        func_80013e38(&inv, &aim, &cur);
        cur.x += arg0->f_0x54 * -0.033912f;
        cur.y += arg0->f_0x54 * 13.6147f;
        cur.z += arg0->f_0x54 * -6.70809f;
        func_80018918(&target, &cur);
        func_80018128(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fcd5c, &cur);
        ang = func_80017de4(func_80018960(&cur, &target)) * 57.29578f;
        if (ang > 0.001f) {
            struct { Vec3_800db964 s; f32 pad; } axis_w;
            Quat_800db964 q;
            Vec3_800db964 cross;
            struct { Vec3_800db964 s; f32 pad; } a_w;
            struct { Vec3_800db964 s; f32 pad; } b_w;
            f32 yaw;
            f32 pitch;

            if (arg0->f_0x58 * arg1 < ang) {
                ang = arg0->f_0x58 * arg1;
            }
            func_80013f98(&axis_w.s, &cur, &target);
            func_800188d0(&axis_w.s);
            func_800184c0(&q, &axis_w.s, ang);
            func_8001721c(&q, &cur, &target);
            axis_w.s.x = target.x;
            axis_w.s.y = 0.0f;
            axis_w.s.z = target.z;
            yaw = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis_w.s) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis_w.s))) * 57.29578f;
            a_w.s = ovl0_D_800fcd5c;
            a_w.s.y = 0.0f;
            b_w.s = axis_w.s;
            b_w.s.y = 0.0f;
            func_80013f98(&cross, &a_w.s, &b_w.s);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            func_800181b4(&mat, -yaw);
            func_80013e38(&mat, &target, &axis_w.s);
            axis_w.s.x = 0.0f;
            arg0->yaw = yaw;
            pitch = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis_w.s) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis_w.s))) * 57.29578f;
            if (!(axis_w.s.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
            if (arg0->yaw > 25.0f) {
                arg0->yaw = 25.0f;
            } else if (arg0->yaw < -25.0f) {
                arg0->yaw = -25.0f;
            }
            if (arg0->pitch > 25.0f) {
                arg0->pitch = 25.0f;
            } else if (arg0->pitch < -25.0f) {
                arg0->pitch = -25.0f;
            }
        }
    } else {
        Mat_800db964 mat;
        Vec3_800db964 target;
        Vec3_800db964 cur;
        f32 ang;

        func_80018128(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fcd5c, &cur);
        ang = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &cur)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3_800db964 axis;
            Quat_800db964 q;
            Vec3_800db964 cross;
            Vec3_800db964 a;
            Vec3_800db964 b;
            f32 yaw;
            f32 pitch;

            if (arg0->f_0x58 * (arg1 * 30.0f) < ang) {
                ang = arg0->f_0x58 * (arg1 * 30.0f);
            }
            func_80013f98(&axis, &cur, &ovl0_D_800fcd5c);
            func_800188d0(&axis);
            func_800184c0(&q, &axis, ang);
            func_8001721c(&q, &cur, &target);
            axis.x = target.x;
            axis.y = 0.0f;
            axis.z = target.z;
            yaw = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis))) * 57.29578f;
            a = ovl0_D_800fcd5c;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            func_80013f98(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            func_800181b4(&mat, -yaw);
            func_80013e38(&mat, &target, &axis);
            axis.x = 0.0f;
            arg0->yaw = yaw;
            pitch = func_80017de4(func_80018960(&ovl0_D_800fcd5c, &axis) / (func_800188a4(&ovl0_D_800fcd5c) * func_800188a4(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        }
    }
}
