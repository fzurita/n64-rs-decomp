/* @rodata_f32 0x42652ee1=D_80031f10 0x43340000=D_80031f14 */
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

typedef struct { f32 x, y, z; } Vec3_80051660;
typedef struct { f32 m[12]; } Mtx_80051660;
typedef struct { Vec3_80051660 right, up, fwd, pos; } Frame_80051660;
extern void func_80013e38(Mtx_80051660 *, Vec3_80051660 *, Vec3_80051660 *);
extern f32 func_80016e8c(f32, f32);
extern void func_80018128(Mtx_80051660 *, f32);
extern void func_800181b4(Mtx_80051660 *, f32);
void func_80051660(Frame_80051660 *arg0, Vec3_80051660 *arg1) {
    Vec3_80051660 v1, v2;
    Mtx_80051660 m;
    arg1->y = func_80016e8c(arg0->up.x, arg0->up.z) * 57.29578f;
    func_800181b4(&m, -arg1->y);
    func_80013e38(&m, &arg0->up, &v1);
    func_80013e38(&m, &arg0->fwd, &v2);
    v1.x = 0.0f;
    arg1->x = -func_80016e8c(v1.y, v1.z) * 57.29578f;
    func_80018128(&m, -arg1->x);
    func_80013e38(&m, &v2, &v1);
    if (v1.y >= 0.0f) {
        arg1->z = 0.0f;
    } else {
        arg1->z = 180.0f;
        arg1->x = -arg1->x;
        arg1->y = -arg1->y;
    }
}
