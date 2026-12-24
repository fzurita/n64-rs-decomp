/* @rodata_f64 0x3e7ad7f2a0000000=D_80031f18 */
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
} Vec3f;

typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} BasisObj;

extern double fabs(double);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern f32 func_800188d0(Vec3f *);

void func_800517d0(BasisObj *arg0) {
    Vec3f right;

    func_800188d0(&arg0->fwd);
    func_80013f98(&right, &arg0->up, &arg0->fwd);
    func_800188d0(&right);
    func_80013f98(&arg0->up, &arg0->fwd, &right);
    if (fabs((f64)arg0->fwd.x) < 1.0000000116860974e-07) {
        arg0->fwd.x = 0.0f;
    }
    if (fabs((f64)arg0->fwd.y) < 1.0000000116860974e-07) {
        arg0->fwd.y = 0.0f;
    }
    if (fabs((f64)arg0->fwd.z) < 1.0000000116860974e-07) {
        arg0->fwd.z = 0.0f;
    }
    if (fabs((f64)arg0->up.x) < 1.0000000116860974e-07) {
        arg0->up.x = 0.0f;
    }
    if (fabs((f64)arg0->up.y) < 1.0000000116860974e-07) {
        arg0->up.y = 0.0f;
    }
    if (fabs((f64)arg0->up.z) < 1.0000000116860974e-07) {
        arg0->up.z = 0.0f;
    }
}
