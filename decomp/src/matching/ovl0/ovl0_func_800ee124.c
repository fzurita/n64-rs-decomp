/* @rodata_f32 0x40800000=ovl0_D_8009a434 0x40000000=ovl0_D_8009a438 0x3dcccccd=ovl0_D_8009a43c 0x3f99999a=ovl0_D_8009a440 0x40a00000=ovl0_D_8009a444 */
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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 pos; Vec3 fwd; Vec3 up; Vec3 vel; } Body30;
typedef struct { f32 m[3][4]; } Mat34;
typedef struct { Vec3 hit; u8 pad[0x1C]; } HitInfo;
extern void func_8004fbc4(s32, const char *, s32, Body30 *, Mat34 *, s32);
extern s32 func_8005d7a0(Vec3 *, Vec3 *, void *, HitInfo *);
extern const char ovl0_D_8009a430[];
extern s32 D_80128c28;
s32 ovl0_func_800ee124(Vec3 *arg0, Body30 *arg1, s32 arg2) {
    HitInfo hit;
    Vec3 p0, p1, vel, dir;
    Mat34 mat;
    Body30 launch;
    f32 t;
    func_8004fbc4(arg2, ovl0_D_8009a430, 0, &launch, &mat, 0);
    p0 = launch.pos;
    vel.x = arg1->fwd.x * 4.0f + arg1->vel.x;
    vel.y = arg1->fwd.y * 4.0f + arg1->vel.y + 2.0f;
    vel.z = arg1->fwd.z * 4.0f + arg1->vel.z;
    for (t = 0.0f; t < 5.0f; t += 0.1f) {
        p1.x = p0.x + vel.x * 0.1f;
        p1.y = p0.y + vel.y * 0.1f;
        p1.z = p0.z + vel.z * 0.1f;
        vel.y += 1.2f;
        dir.x = p1.x - p0.x;
        dir.y = p1.y - p0.y;
        dir.z = p1.z - p0.z;
        if (func_8005d7a0(&p0, &dir, &D_80128c28, &hit) != 0) {
            *arg0 = hit.hit;
            return 1;
        }
        p0 = p1;
    }
    return 0;
}
