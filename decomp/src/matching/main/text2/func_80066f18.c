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
typedef struct { Vec3 pos; Vec3 min; Vec3 max; Vec3 scale; } Box;
typedef struct {
    Box *f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
} UnkArgs;

extern u8 D_80121733;
extern void func_80051770(Box *);
extern u32 func_80002a48(void);
extern s32 func_80012b88(void);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80064770(void);

void func_80066f18(Vec3 *arg0, Vec3 *arg1, s32 arg2, f32 arg3, f32 arg4) {
    Box box;
    UnkArgs args;
    Box *p;
    f32 c;
    box.pos = *arg0;
    if (arg1 != NULL) {
        box.max = *arg1;
    } else {
        box.max.x = 0.0f;
        box.max.z = 0.0f;
        box.max.y = 1.0f;
    }
    box.min.x = 1.0f - box.max.x;
    box.min.y = 1.0f - box.max.y;
    box.min.z = 1.0f - box.max.z;
    box.scale.x = box.scale.y = box.scale.z = 1.0f;
    c = 0.0001f;
    func_80051770(&box);
    p = &box;
    if (D_80121733 != 0 || (func_80002a48() >= 15000U && func_80012b88() >= 20000)) {
        args.f_0xc = c;
        args.f_0x0 = p;
        args.f_0x4 = arg2;
        args.f_0x8 = 0;
        args.f_0x14 = arg4;
        args.f_0x10 = arg3;
        func_800373bc(func_80064770, &args, 1, 15);
    }
}
