typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    f32 pad[9];
} Mtx3x4;

typedef struct {
    f32 x, y, z, w;
} Quat;

typedef struct {
    u8 pad0[0x8];
    Mtx3x4 *mtx;
    s32 fC;
} TargetObj;

typedef struct {
    u8 pad0[0xB4];
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f vel;
    u8 padE4[0x1C];
    Vec3f initDir;
    f32 speed;
    f32 maxDot;
    f32 turnRate;
    u16 targetId;
    u16 pad11A;
    u8 homing;
} LaserObj;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern u16 func_80036ff8(u16, s32);
extern TargetObj *func_8003750c(u16);
extern void func_80051770(Vec3f *);
extern void func_8005f6bc(s32, Mtx3x4 *);

void func_80053e80(LaserObj *arg0, f32 arg1) {
    Mtx3x4 mtx;
    Vec3f toTarget;
    Vec3f axis;
    Quat rot;

    if (arg0->homing == 1) {
        u16 handle = func_80036ff8(arg0->targetId, 0);

        if (handle != 0xFFFF) {
            TargetObj *tgt = func_8003750c(handle);
            mtx = *tgt->mtx;
            if (tgt->fC != 0) {
                func_8005f6bc(tgt->fC, &mtx);
            }

            toTarget.x = mtx.pos.x - arg0->pos.x;
            toTarget.y = mtx.pos.y - arg0->pos.y;
            toTarget.z = mtx.pos.z - arg0->pos.z;
            func_80013f98(&axis, &arg0->dir, &toTarget);
            if (func_800188a4(&axis) > 0.00001f) {
                f32 maxAngle = arg0->turnRate * 30.0f * arg1;
                f32 angle;

                func_800188d0(&toTarget);
                angle = func_80017de4(func_80018960(&toTarget, &arg0->dir)) * 57.29578f;
                if (angle > maxAngle) {
                    angle = maxAngle;
                } else if (angle < -maxAngle) {
                    angle = -maxAngle;
                }
                func_800183d4(&rot, &axis, angle);
                func_8001721c(&rot, &arg0->dir, &toTarget);
                arg0->dir = toTarget;
                func_8001721c(&rot, &arg0->up, &toTarget);
                arg0->up = toTarget;
                func_80051770(&arg0->pos);
                if (func_80018960(&arg0->initDir, &arg0->dir) <= arg0->maxDot) {
                    arg0->homing = 0;
                }
            }
            arg0->vel.x = arg0->dir.x * arg0->speed;
            arg0->vel.y = arg0->dir.y * arg0->speed;
            arg0->vel.z = arg0->dir.z * arg0->speed;
        } else {
            arg0->homing = 0;
        }
    }
}
