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
    u8 pad0[0x44];
    s16 snd_id;
    u8 snd_active;
} SndObj;

typedef struct {
    u8 pad0[0x1A8];
    SndObj *snd;
} AiObj;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    AiObj *ai;
    u8 pad3C[0x24];
    f32 scale;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad74[0xCF - 0x74];
    u8 kind;
    u8 padD0[4];
    f32 turn_rate;
} TurretObj;

typedef struct {
    u8 pad0[0x10];
    Vec3f off[2];
    f32 yaw_max[2];
    f32 yaw_min[2];
    f32 pitch_max[2];
    f32 pitch_min[2];
    u8 pad48[8];
} TurretDef;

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
extern void func_800513b0(Mat3x4 *, TurretObj *, f32);
extern void func_800866c0(SndObj *, TurretObj *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(SndObj *);
extern u8 ovl0_func_800e217c(AiObj *);
extern u8 ovl0_func_800e2468(AiObj *);
extern Vec3f *ovl0_func_800e4474(AiObj *, Mat3x4 *);

extern Vec3f ovl0_D_800fc554;
extern TurretDef ovl0_D_800fc5f4[];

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

static __inline__ void start_turret_snd(TurretObj *arg0) {
    SndObj *snd = arg0->ai->snd;
    if (snd->snd_active == 0) {
        snd->snd_active = 1;
        snd->snd_id = 0x2000;
        switch (arg0->kind) {
        case 0:
            do { func_800866c0(snd, arg0, &arg0->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x7F, 0x28); } while (0);
            break;
        case 1:
            func_800866c0(snd, arg0, &arg0->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x7F, 0x28);
            break;
        case 2:
            func_800866c0(snd, arg0, &arg0->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x7F, 0x28);
            break;
        }
    }
}

void ovl0_func_800cf610(TurretObj *arg0, f32 arg1) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Mat3x4 dummy_m;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ovl0_func_800e217c(arg0->ai) == 1 && ovl0_func_800e2468(arg0->ai) == 1) {
            Vec3f *target = ovl0_func_800e4474(arg0->ai, &dummy_m);
            f32 ang;

            func_800513b0(&mat, arg0, 1.0f);
            func_8001700c(&inv, &mat);
            func_80013e38(&inv, target, &cur);
            cur.x += ovl0_D_800fc5f4[arg0->kind].off[i].x * arg0->scale;
            cur.y += ovl0_D_800fc5f4[arg0->kind].off[i].y * arg0->scale;
            cur.z += ovl0_D_800fc5f4[arg0->kind].off[i].z * arg0->scale;
            func_80018918(&dir, &cur);
            func_80018128(&mat, arg0->pitch[i]);
            func_80017f78(&mat, arg0->yaw[i]);
            func_80013e38(&mat, &ovl0_D_800fc554, &cur);
            ang = func_80017de4(func_80018960(&cur, &dir)) * 57.29578f;
            if (ang > 0.001f) {
                u8 play = 0;
                f32 max_ang;
                Vec3f tmp;
                Quat q;
                f32 yaw;
                f32 pitch;

                if (ang > 10.0f) {
                    play = 1;
                }
                max_ang = arg0->turn_rate * (arg1 * 30.0f);
                if (ang > max_ang) {
                    ang = max_ang;
                }
                func_80013f98(&tmp, &cur, &dir);
                func_800188d0(&tmp);
                func_800184c0(&q, &tmp, ang);
                do {
                func_8001721c(&q, &cur, &dir);
                tmp.x = dir.x;
                tmp.y = 0.0f;
                tmp.z = dir.z;
                yaw = signed_angle(&ovl0_D_800fc554, &tmp);
                } while (0);
                func_800181b4(&mat, -yaw);
                func_80013e38(&mat, &dir, &tmp);
                tmp.x = 0.0f;
                arg0->yaw[i] = yaw;
                pitch = func_80017de4(func_80018960(&ovl0_D_800fc554, &tmp) / (func_800188a4(&ovl0_D_800fc554) * func_800188a4(&tmp))) * 57.29578f;
                if (!(tmp.y <= 0.0f)) {
                    pitch = -pitch;
                }
                arg0->pitch[i] = pitch;

                if (arg0->yaw[i] > ovl0_D_800fc5f4[arg0->kind].yaw_max[i]) {
                    arg0->yaw[i] = ovl0_D_800fc5f4[arg0->kind].yaw_max[i];
                    play = 0;
                } else if (arg0->yaw[i] < ovl0_D_800fc5f4[arg0->kind].yaw_min[i]) {
                    arg0->yaw[i] = ovl0_D_800fc5f4[arg0->kind].yaw_min[i];
                    play = 0;
                }
                if (arg0->pitch[i] > ovl0_D_800fc5f4[arg0->kind].pitch_max[i]) {
                    arg0->pitch[i] = ovl0_D_800fc5f4[arg0->kind].pitch_max[i];
                    play = 0;
                } else if (arg0->pitch[i] < ovl0_D_800fc5f4[arg0->kind].pitch_min[i]) {
                    arg0->pitch[i] = ovl0_D_800fc5f4[arg0->kind].pitch_min[i];
                    play = 0;
                }
                if (play) {
                    start_turret_snd(arg0);
                }
            } else {
                SndObj *snd = arg0->ai->snd;
                if (snd->snd_active == 1) {
                    snd->snd_active = 0;
                    func_800868bc(snd);
                }
            }
        } else {
            Mat3x4 mat2;
            Vec3f dir2;
            Vec3f cur2;
            f32 ang;

            func_80018128(&mat2, arg0->pitch[i]);
            func_80017f78(&mat2, arg0->yaw[i]);
            func_80013e38(&mat2, &ovl0_D_800fc554, &cur2);
            ang = func_80017de4(func_80018960(&ovl0_D_800fc554, &cur2)) * 57.29578f;
            if (ang > 0.001f) {
                f32 max_ang;
                Vec3f tmp;
                Quat q;
                f32 yaw;
                f32 pitch;

                if (ang > 10.0f) {
                    start_turret_snd(arg0);
                }
                max_ang = arg0->turn_rate * (arg1 * 30.0f);
                if (ang > max_ang) {
                    ang = max_ang;
                }
                func_80013f98(&tmp, &cur2, &ovl0_D_800fc554);
                func_800188d0(&tmp);
                func_800184c0(&q, &tmp, ang);
                do {
                func_8001721c(&q, &cur2, &dir2);
                tmp.x = dir2.x;
                tmp.y = 0.0f;
                tmp.z = dir2.z;
                yaw = signed_angle(&ovl0_D_800fc554, &tmp);
                } while (0);
                func_800181b4(&mat2, -yaw);
                func_80013e38(&mat2, &dir2, &tmp);
                tmp.x = 0.0f;
                arg0->yaw[i] = yaw;
                pitch = func_80017de4(func_80018960(&ovl0_D_800fc554, &tmp) / (func_800188a4(&ovl0_D_800fc554) * func_800188a4(&tmp))) * 57.29578f;
                if (!(tmp.y <= 0.0f)) {
                    pitch = -pitch;
                }
                arg0->pitch[i] = pitch;
            } else {
                SndObj *snd = arg0->ai->snd;
                if (snd->snd_active == 1) {
                    snd->snd_active = 0;
                    func_800868bc(snd);
                }
            }
        }
    }
}
