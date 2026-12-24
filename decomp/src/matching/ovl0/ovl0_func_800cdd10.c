/* @rodata_f32 0x42652ee1=ovl0_D_80098ef0,ovl0_D_80098f04 0x3a83126f=ovl0_D_80098ef4 0x41200000=ovl0_D_80098ef8 0x3dcccccd=ovl0_D_80098efc 0x41f00000=ovl0_D_80098f00,ovl0_D_80098f10 0x41c00000=ovl0_D_80098f08 0xc2480000=ovl0_D_80098f0c 0x43b40000=ovl0_D_80098f14 */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    f32 q[4];
} Quat;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    s32 ai;
    u8 pad3C[0x18];
    f32 yaw;
    f32 pitch;
    f32 pivot_y;
    f32 turn_rate;
    u8 pad64[8];
    s32 snd_handle;
    u8 pad70[0x40];
    u8 snd_active;
} TurretObj;

extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001700c(Mat3x4 *, Mat3x4 *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017dc0(f32, f32);
extern f32 func_80017de4(f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018128(Mat3x4 *, f32);
extern void func_800181b4(Mat3x4 *, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern void func_80018918(Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_800513b0(Mat3x4 *, TurretObj *, f32);
extern void func_800866c0(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern Vec3f *ovl0_func_800e4474(s32, s32);
extern Vec3f ovl0_D_800fc540;

void ovl0_func_800cdd10(TurretObj *arg0, f32 arg1) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Vec3f tmp;
    Quat q;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    Vec3f *target;
    f32 ang;
    f32 max_ang;
    f32 yaw;
    f32 pitch;

    if (ovl0_func_800e217c(arg0->ai) == 1 && ovl0_func_800e2468(arg0->ai) == 1) {
        target = ovl0_func_800e4474(arg0->ai, 0);
        func_800513b0(&mat, arg0, 1.0f);
        func_8001700c(&inv, &mat);
        func_80013e38(&inv, target, &cur);
        cur.y -= arg0->pivot_y;
        func_80018918(&dir, &cur);
        func_80018128(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fc540, &cur);
        ang = func_80017de4(func_80018960(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            if (ang > 10.0f && arg0->snd_active == 0) {
                arg0->snd_active = 1;
                func_800866c0(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x64, 0x28);
            }
            max_ang = arg0->turn_rate * (arg1 * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            func_80013f98(&tmp, &cur, &dir);
            func_800188d0(&tmp);
            func_800184c0(&q, &tmp, ang);
            func_8001721c(&q, &cur, &dir);
            tmp.x = dir.x;
            tmp.y = 0.0f;
            tmp.z = dir.z;
            yaw = func_80017de4(func_80018960(&ovl0_D_800fc540, &tmp) / (func_800188a4(&ovl0_D_800fc540) * func_800188a4(&tmp))) * 57.29578f;
            a = ovl0_D_800fc540;
            a.y = 0.0f;
            b = tmp;
            b.y = 0.0f;
            func_80013f98(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            func_800181b4(&mat, -yaw);
            func_80013e38(&mat, &dir, &tmp);
            tmp.x = 0.0f;
            arg0->yaw = yaw;
            pitch = func_80017de4(func_80018960(&ovl0_D_800fc540, &tmp) / (func_800188a4(&ovl0_D_800fc540) * func_800188a4(&tmp))) * 57.29578f;
            if (!(tmp.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = -pitch;
            if (arg0->pitch > 24.0f) {
                arg0->pitch = 24.0f;
            } else if (arg0->pitch < -50.0f) {
                arg0->pitch = -50.0f;
            }
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
        }
    } else {
        arg0->yaw = func_80017dc0(arg0->yaw + arg0->turn_rate * (arg1 * 30.0f), 360.0f);
    }
}
