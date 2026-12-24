typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    s32 f0;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0x1F];
    u8 avoidGround;
    u8 pad54[4];
    f32 speed;
    f32 accel;
    f32 steerTimer;
    f32 steerInterval;
    f32 turnRate;
    f32 maxSpeed;
    u8 pad70[4];
    f32 soundTimer;
    u8 pad78[2];
    u8 hasSound;
    u8 soundLooping;
    s32 soundHandle;
} MissileVars;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018918(Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80051770(Vec3f *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern void func_800868bc(s32 *);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);

extern s32 D_80128c28;

void func_800566d0(MissileVars *arg0, Vec3f *arg1, f32 arg2) {
    Vec3f toTarget;
    Vec3f dir;
    Vec3f axis;
    Quat q;
    Vec3f probe;
    Quat q2;
    Vec3f flatFwd;
    Vec3f downAxis;
    Vec3f pitchAxis;

    arg0->steerTimer -= arg2;
    if (arg0->steerTimer <= 0.0f) {
        arg0->steerTimer = arg0->steerInterval;
        toTarget.x = arg1->x - arg0->pos.x;
        toTarget.y = arg1->y - arg0->pos.y;
        toTarget.z = arg1->z - arg0->pos.z;

        if (arg0->hasSound != 0) {
            f32 dist;
            f32 t = func_800188a4(&toTarget);
            dist = t;
            arg0->soundTimer -= arg2;
            if (t > 6.0f) {
                if (arg0->soundTimer <= 0.0f) {
                    if (arg0->soundLooping == 1) {
                        arg0->soundLooping = 0;
                        func_800868bc(&arg0->soundHandle);
                    }
                    arg0->soundTimer = dist / 25.0f;
                    func_800864bc(0, &arg0->pos, &arg0->vel, 24.0f, 0.1f, 0, 0x3F, 0x7F, 0x28);
                }
            } else {
                arg0->soundTimer = 0.0f;
                if (arg0->soundLooping == 0) {
                    arg0->soundLooping = 1;
                    func_800866c0(&arg0->soundHandle, &arg0->pos, &arg0->vel, 24.0f, 0.1f, 7, 0x40, 1, 0x7F, 0x28);
                }
            }
        }

        if (func_800188a4(&toTarget) < 4.0f) {
            arg0->avoidGround = 0;
        }

        func_80018918(&dir, &toTarget);
        func_80013f98(&axis, &arg0->fwd, &dir);
        if (func_800188a4(&axis) > 0.00001f) {
            f32 maxTurn = arg0->turnRate * 30.0f * arg2;
            f32 ang = func_80017de4(func_80018960(&dir, &arg0->fwd)) * 57.29578f;
            if (ang > maxTurn) {
                ang = maxTurn;
            } else if (ang < -maxTurn) {
                ang = -maxTurn;
            }
            func_800183d4(&q, &axis, ang);
            func_8001721c(&q, &arg0->fwd, &dir);
            arg0->fwd = dir;
            func_8001721c(&q, &arg0->up, &dir);
            arg0->up = dir;
            func_80051770(&arg0->pos);
        }

        if (arg0->avoidGround == 1) {
            probe.x = arg0->pos.x + ((arg0->vel.x != 0.0f) ? (1.0f / arg0->vel.x) * 4.0f : 0.0f) * (arg2 * 30.0f);
            probe.y = arg0->pos.y + ((arg0->vel.y != 0.0f) ? (1.0f / arg0->vel.y) * 4.0f : 0.0f) * (arg2 * 30.0f);
            probe.z = arg0->pos.z + ((arg0->vel.z != 0.0f) ? (1.0f / arg0->vel.z) * 4.0f : 0.0f) * (arg2 * 30.0f);
            if (func_8005c7e0(probe.x, probe.z, &D_80128c28, NULL) - arg0->pos.y < 0.1f) {
                f32 pull = (arg0->turnRate + 2.0f) * arg0->speed * (arg2 * 30.0f);
                flatFwd.x = arg0->fwd.x;
                flatFwd.y = 0.0f;
                flatFwd.z = arg0->fwd.z;
                downAxis.x = 0.0f;
                downAxis.y = 1.0f;
                downAxis.z = 0.0f;
                func_800188d0(&flatFwd);
                func_80013f98(&pitchAxis, &downAxis, &flatFwd);
                if (func_800188a4(&pitchAxis) > 0.000001f) {
                    f32 ang;
                    if (pull < 0.0f) {
                        Quat *pq = &q2;
                        ang = pull;
                        if (ang < -15.0f) {
                            ang = -15.0f;
                        }
                        func_800183d4(pq, &pitchAxis, ang);
                        func_8001721c(pq, &arg0->fwd, &dir);
                        arg0->fwd = dir;
                        func_8001721c(pq, &arg0->up, &dir);
                        arg0->up = dir;
                        func_80051770(&arg0->pos);
                    } else if (pull > 0.0f) {
                        Quat *pq = &q2;
                        ang = pull;
                        if (ang > 15.0f) {
                            ang = 15.0f;
                        }
                        func_800183d4(pq, &pitchAxis, ang);
                        func_8001721c(pq, &arg0->fwd, &dir);
                        arg0->fwd = dir;
                        func_8001721c(pq, &arg0->up, &dir);
                        arg0->up = dir;
                        func_80051770(&arg0->pos);
                    }
                }
            }
        }
    }

    arg0->accel += 0.4f;
    arg0->speed += arg0->accel;
    if (arg0->speed > arg0->maxSpeed) {
        arg0->speed = arg0->maxSpeed;
    }
    arg0->vel.x = arg0->fwd.x * arg0->speed;
    arg0->vel.y = arg0->fwd.y * arg0->speed;
    arg0->vel.z = arg0->fwd.z * arg0->speed;
    arg0->pos.x += arg0->vel.x * arg2;
    arg0->pos.y += arg0->vel.y * arg2;
    arg0->pos.z += arg0->vel.z * arg2;
}
