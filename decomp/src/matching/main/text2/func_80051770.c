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

typedef struct { f32 x, y, z; } Vec3_80051770;
typedef struct { Vec3_80051770 right; Vec3_80051770 up; Vec3_80051770 fwd; } Frame_80051770;
extern void func_80013f98(Vec3_80051770 *, Vec3_80051770 *, Vec3_80051770 *);
extern f32 func_800188d0(Vec3_80051770 *);
void func_80051770(Frame_80051770 *arg0) {
    Vec3_80051770 sp10;
    func_800188d0(&arg0->up);
    func_80013f98(&sp10, &arg0->fwd, &arg0->up);
    func_800188d0(&sp10);
    func_80013f98(&arg0->fwd, &arg0->up, &sp10);
}
