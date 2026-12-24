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
    f32 min_p;
    f32 max_p;
} PitchLimits;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    u8 pad18[0xC];
    Vec3f vel;
    u8 pad30[8];
    s32 ai;
    u8 pad3C[0x18];
    f32 scale;
    u8 pad58[4];
    f32 yaw;
    f32 pitch;
    u8 pad64[0xC];
    s16 kind;
    u8 pad72[6];
    f32 turn_rate;
    u8 pad7C[0x10];
    s32 snd_handle;
    u8 pad90[0xD0 - 0x90];
    s16 snd_fD0;
    u8 snd_active;
} GunTurret;

extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001700c(Mat3x4 *, Mat3x4 *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018128(Mat3x4 *, f32);
extern void func_800181b4(Mat3x4 *, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern void func_80018918(Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_800513b0(Mat3x4 *, GunTurret *, f32);
extern void func_800866c0(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern Vec3f *ovl0_func_800e4474(s32, Mat3x4 *);
extern void ovl0_func_800e45b0(GunTurret *, Vec3f *, f32, Vec3f *);

extern Vec3f ovl0_D_800fc190;
extern f32 ovl0_D_800fc1a8[];
extern PitchLimits ovl0_D_800fc1bc[];

static __inline__ f32 signed_angle(Vec3f *u, Vec3f *v) {
    f32 d = func_80018960(u, v);
    f32 l1 = func_800188a4(u);
    f32 l2 = func_800188a4(v);
    f32 ang = func_80017de4(d / (l1 * l2)) * 57.29578f;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    a = *u;
    a.y = 0.0f;
    b = *v;
    b.y = 0.0f;
    func_80013f98(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        ang = -ang;
    }
    return ang;
}

void ovl0_func_800ba238(GunTurret *arg0, f32 arg1) {
    Vec3f saved_fwd;
    Mat3x4 rot;
    u8 active;
    Vec3f dir;
    Vec3f cur;
    Vec3f lead;
    Mat3x4 dummy_m;
    Mat3x4 mat;
    Mat3x4 inv;

    saved_fwd = arg0->fwd;
    func_80018128(&rot, arg0->pitch);
    func_80017f78(&rot, arg0->yaw + 180.0f);
    func_80013e38(&rot, &saved_fwd, &arg0->fwd);
    active = 0;
    if (ovl0_func_800e217c(arg0->ai) == 1 && ovl0_func_800e2468(arg0->ai) == 1) {
        active = 1;
    }
    arg0->fwd = saved_fwd;
    if (active == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;
        u8 play_snd;

        target = ovl0_func_800e4474(arg0->ai, &dummy_m);
        if (arg0->kind != 1) {
            ovl0_func_800e45b0(arg0, target, 10.0f, &lead);
        } else {
            ovl0_func_800e45b0(arg0, target, 5.0f, &lead);
        }
        func_800513b0(&mat, arg0, 1.0f);
        func_8001700c(&inv, &mat);
        func_80013e38(&inv, &lead, &cur);
        cur.y += ovl0_D_800fc1a8[arg0->kind] * arg0->scale;
        func_80018918(&dir, &cur);
        func_80018128(&mat, arg0->pitch + 180.0f);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fc190, &cur);
        ang = func_80017de4(func_80018960(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp;
            Quat q;
            play_snd = 0;
            if (ang > 10.0f) {
                play_snd = 1;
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
            yaw = signed_angle(&ovl0_D_800fc190, &tmp);
            func_800181b4(&mat, -yaw + 180.0f);
            func_80013e38(&mat, &dir, &tmp);
            tmp.x = 0.0f;
            arg0->yaw = yaw + 180.0f;
            pitch = func_80017de4(func_80018960(&ovl0_D_800fc190, &tmp) / (func_800188a4(&ovl0_D_800fc190) * func_800188a4(&tmp))) * 57.29578f;
            if (!(tmp.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch + 180.0f;
            if (arg0->pitch > 180.0f) {
                if (360.0f - arg0->pitch > ovl0_D_800fc1bc[arg0->kind].min_p) {
                    arg0->pitch = 360.0f - ovl0_D_800fc1bc[arg0->kind].min_p;
                }
            } else {
                if (-arg0->pitch < ovl0_D_800fc1bc[arg0->kind].max_p) {
                    arg0->pitch = -ovl0_D_800fc1bc[arg0->kind].max_p;
                }
            }
            if (play_snd != 0) {
                if (arg0->snd_active == 0) {
                    arg0->snd_active = 1;
                    arg0->snd_fD0 = 0x2000;
                    func_800866c0(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.1f, 7, 0x26, 1, 0x64, 0x28);
                }
            } else {
                goto stop_snd;
            }
        } else {
        stop_snd:
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
        }
    }
}
