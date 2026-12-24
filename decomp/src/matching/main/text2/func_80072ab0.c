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

typedef struct { f32 x, y, z; f32 pad; } Vec4;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad_0[0x198]; u16 f_0x198; } UnkInner;
typedef struct { u8 pad_0[0x38]; UnkInner *f_0x38; } UnkObj;

extern s32 D_80128c28;
extern void func_8006ab44(u16, Vec4 *, Vec4 *, Vec4 *, f32);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern void func_800728e4(Vec3 *);

void func_80072ab0(UnkObj *arg0) {
    Vec4 base, dx, dz;
    Vec3 pt;
    s32 i;
    func_8006ab44(arg0->f_0x38->f_0x198, &base, &dx, &dz, 1.05f);
    for (i = 0; i < 3; i++) {
        pt.x = base.x + (dx.x / 3.0f) * (f32)i;
        pt.z = base.z + (dx.z / 3.0f) * (f32)i;
        pt.y = func_8005c7e0(pt.x, pt.z, &D_80128c28, 0);
        func_800728e4(&pt);
        pt.x = base.x + dz.x + (dx.x / 3.0f) * (f32)i;
        pt.z = base.z + dz.z + (dx.z / 3.0f) * (f32)i;
        pt.y = func_8005c7e0(pt.x, pt.z, &D_80128c28, 0);
        func_800728e4(&pt);
    }
    for (i = 1; i < 4; i++) {
        pt.x = base.x + (dz.x / 5.0f) * (f32)i;
        pt.z = base.z + (dz.z / 5.0f) * (f32)i;
        pt.y = func_8005c7e0(pt.x, pt.z, &D_80128c28, 0);
        func_800728e4(&pt);
        pt.x = base.x + dx.x + (dz.x / 5.0f) * (f32)i;
        pt.z = base.z + dx.z + (dz.z / 5.0f) * (f32)i;
        pt.y = func_8005c7e0(pt.x, pt.z, &D_80128c28, 0);
        func_800728e4(&pt);
    }
}
