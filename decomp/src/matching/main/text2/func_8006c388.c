/* @rodata_f32 0x3f800000=D_800340e4 0x3f400000=D_800340e8 0x3ecccccd=D_800340ec 0x3e99999a=D_800340f0 0x3f19999a=D_800340f4 0x3d4ccccd=D_800340f8 0x400ccccd=D_800340fc */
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

typedef struct { f32 x, y, z; } Vec3_8006c388;
typedef struct {
    Vec3_8006c388 *f0;
    Vec3_8006c388 *f4;
    u32 f8;
    f32 fC;
    f32 f10;
    u32 f14;
    f32 f18;
    u16 f1C;
    u16 f1E;
} Param_8006c388;
extern u16 func_800373bc(void *, void *, s32, u8);
extern void func_80067050(Vec3_8006c388 *, void *, s32, f32, f32, f32);
extern void func_800679c4(void);
extern void func_800684a4(Vec3_8006c388 *, f32, f32);
extern f32 D_80127b78;
extern u8 D_8012b4e4;
void func_8006c388(Vec3_8006c388 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (D_8012b4e4 != 0) {
        Param_8006c388 p;
        Vec3_8006c388 v;
        p.f1C = 0xFFFF;
        v.y = arg3;
        p.f1E = 2;
        p.f4 = arg0;
        v.x = arg1;
        v.z = arg1;
        p.f0 = &v;
        p.f18 = arg4;
        p.f10 = 1.0f / arg5;
        p.fC = arg2 - arg1;
        func_800373bc(&func_800679c4, &p, 1, 15);
        func_800684a4(arg0, arg2 * 0.75f, arg4 * 0.4f);
        v.x = arg0->x;
        v.y = (arg0->y - D_80127b78) - 0.05f;
        v.z = arg0->z;
        func_80067050(&v, NULL, 0, arg1 * 0.3f, arg2 * 0.6f, arg5 * 2.2f);
    }
}
