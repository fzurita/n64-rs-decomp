#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 w, x, y, z;
} Quat;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 right;
} ObjFrame;

typedef struct {
    u8 pad_0x00[0x28];
    u8 view[0x30];
} CameraObj;

extern CameraObj *D_801298ec;

extern void func_80051578(ObjFrame *, void *);
extern void func_800184c0(Quat *, Vec3 *, f32);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern f32 func_800188a4(Vec3 *);
extern void func_800188d0(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern f32 func_80016ce0(f32);
extern s32 func_80003b60(void);

void func_80069d30(Vec3 *outScaled, Vec3 *dir, f32 scale, s32 spread, s32 base, u8 mode) {
    ObjFrame cam;
    Quat q;
    Quat q1;
    Quat q2;

    func_80051578(&cam, D_801298ec->view);
    if (mode == 0) {
        if (spread == 0) {
            func_800184c0(&q, &cam.up, (f32)base);
        } else {
            s32 r = (s16)func_80003b60() % spread;
            func_800184c0(&q1, &cam.up, (f32)(base + r));
            func_800184c0(&q2, &cam.fwd, (f32)(s16)func_80003b60());
            func_8001853c(&q2, &q1, &q);
        }
        func_8001721c(&q, &cam.fwd, dir);
    } else if (spread == 0) {
        Vec3 right;
        Vec3 worldUp = {0.0f, 1.0f, 0.0f};
        Vec3 side;
        f32 len;

        func_80013f98(&right, &cam.up, &cam.fwd);
        func_80013f98(&side, &worldUp, &cam.fwd);
        len = func_800188a4(&side);
        if (len > 1e-5f) {
            side.x /= len;
            side.y /= len;
            side.z /= len;
            func_80013f98(&worldUp, &cam.fwd, &side);
            func_800188d0(&worldUp);
            len = -func_80016ce0(func_80018960(&right, &worldUp)) * 57.295780181884766f;
            func_800184c0(&q, &cam.fwd, len);
            func_8001721c(&q, &cam.up, &side);
        }
        func_80013f98(&right, &side, &cam.fwd);
        if (func_800188a4(&right) > 1e-5f) {
            func_800183d4(&q, &right, (f32)base);
            func_8001721c(&q, &side, dir);
        }
    } else {
        s32 r = (s16)func_80003b60() % spread;
        func_800184c0(&q1, &cam.fwd, (f32)(base + r));
        func_800184c0(&q2, &cam.up, (f32)(s16)func_80003b60());
        func_8001853c(&q2, &q1, &q);
        func_8001721c(&q, &cam.up, dir);
    }

    if (outScaled != NULL) {
        outScaled->x = dir->x * scale;
        outScaled->y = dir->y * scale;
        outScaled->z = dir->z * scale;
    }
}
