/* @rodata_f32 0x3f7fbe77=D_80032fb0 0x3a83126f=D_80032fb4 0x3a6bedfa=D_80032fb8 0x42652ee1=D_80032fbc,D_80032fc8,D_80032fd8,D_80032fdc,D_80032fe0,D_80032ff0,D_80033000,D_80033010 0x43340000=D_80033020 0x43b40000=D_80033024,D_8003302c 0xc3340000=D_80033028 0x3f700000=D_80033030 */
/* @rodata_f64 0x4066800000000000=D_80032fc0,D_80032fd0 0x4070e00000000000=D_80032fe8,D_80033008 0x4056800000000000=D_80032ff8,D_80033018 */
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
    f32 m[3][4];
} HalMatrix;

extern f64 fabs(f64);
extern void func_800139e8(void *, f32, Vec3f *);
extern void func_80013e38(HalMatrix *, Vec3f *, Vec3f *);
extern f32 func_80016ce0(f32);
extern void func_800181b4(HalMatrix *, f32);
extern f32 func_800188d0(Vec3f *);

void func_8005a480(void *spline, Vec3f *offset, Vec3f *outPos, Vec3f *angles, f32 smooth, f32 unused, f32 t) {
    Vec3f p0;
    Vec3f p1;
    Vec3f dir;
    Vec3f v;
    HalMatrix rot;
    f32 prevYaw;
    f32 turn;

    prevYaw = angles->y;
    t = t * 0.999f + 0.001f;
    func_800139e8(spline, t - 0.0009f, &p0);
    p0.x += offset->x;
    p0.y += offset->y;
    p0.z += offset->z;
    func_800139e8(spline, t, &p1);
    p1.x += offset->x;
    p1.y += offset->y;
    p1.z += offset->z;
    dir.x = p1.x - p0.x;
    dir.y = p1.y - p0.y;
    dir.z = p1.z - p0.z;
    *outPos = p1;
    v = dir;
    v.y = 0.0f;
    func_800188d0(&v);
    if (v.x < 0.0f && v.z < 0.0f) {
        angles->y = (f32)(fabs(func_80016ce0(-v.x) * 57.29578f) - 180.0);
    } else if (v.x >= 0.0f && v.z < 0.0f) {
        angles->y = (f32)(-fabs(func_80016ce0(v.x) * 57.29578f) - 180.0);
    } else if (v.x < 0.0f && v.z >= 0.0f) {
        angles->y = (f32)-fabs(func_80016ce0(-v.x) * 57.29578f);
    } else {
        angles->y = (f32)fabs(func_80016ce0(v.x) * 57.29578f);
    }
    func_800181b4(&rot, -angles->y);
    func_80013e38(&rot, &dir, &v);
    v.x = 0.0f;
    func_800188d0(&v);
    if (v.y < 0.0f && v.z < 0.0f) {
        angles->x = (f32)(fabs(func_80016ce0(-v.z) * 57.29578f) - 270.0);
    } else if (v.y >= 0.0f && v.z < 0.0f) {
        angles->x = (f32)(-fabs(func_80016ce0(-v.z) * 57.29578f) - 90.0);
    } else if (v.y < 0.0f && v.z >= 0.0f) {
        angles->x = (f32)(-fabs(func_80016ce0(v.z) * 57.29578f) - 270.0);
    } else {
        angles->x = (f32)(fabs(func_80016ce0(v.z) * 57.29578f) - 90.0);
    }
    turn = angles->y - prevYaw;
    if (turn > 180.0f) {
        turn -= 360.0f;
    }
    if (turn < -180.0f) {
        turn += 360.0f;
    }
    turn = angles->z + turn * smooth; angles->z = turn * 0.9375f;
}
