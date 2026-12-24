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
typedef struct { Vec3 pos; u8 pad[0x18]; Vec3 vel; } Body30;
extern f32 func_800188a4(Vec3 *);
void ovl0_func_800e45b0(Body30 *arg0, Body30 *arg1, f32 arg2, Vec3 *arg3) {
    Vec3 diff;
    f32 dist;
    f32 t;
    diff.x = arg1->pos.x - arg0->pos.x;
    diff.y = arg1->pos.y - arg0->pos.y;
    diff.z = arg1->pos.z - arg0->pos.z;
    dist = func_800188a4(&diff);
    if (arg2 > 0.0f) {
        t = dist / arg2;
    } else {
        t = 0.0f;
    }
    arg3->x = arg1->pos.x + arg1->vel.x * t;
    arg3->y = arg1->pos.y + arg1->vel.y * t;
    arg3->z = arg1->pos.z + arg1->vel.z * t;
}
