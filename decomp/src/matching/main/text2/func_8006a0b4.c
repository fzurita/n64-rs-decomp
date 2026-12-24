/* @rodata_f32 0x3dcccccd=D_80033f30 0x3f333333=D_80033f34 0x3ebd70a4=D_80033f38 0x3e19999a=D_80033f3c 0x3fc00000=D_80033f40 0x3f000000=D_80033f44 0x40000000=D_80033f48 0x40800000=D_80033f4c 0x41f00000=D_80033f50 */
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

typedef struct { u8 c[4]; } U4_8006a0b4;
typedef struct { f32 x, y, z; } Vec3_8006a0b4;
typedef struct {
    Vec3_8006a0b4 pos;
    f32 fC;
    u16 f10;
    u16 pad12;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 pad1A;
    f32 f1C;
} Crater_8006a0b4;
extern u16 func_800373bc(void *, void *, s32, u8);
extern void func_80043a9c(void);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern void func_80067184(s32, Vec3_8006a0b4 *, void *, U4_8006a0b4 *, f32, f32, f32, f32);
extern U4_8006a0b4 D_80033f2c;
extern s32 D_80128c28;
extern s32 D_8012a310;
void func_8006a0b4(Vec3_8006a0b4 *arg0, f32 arg1) {
    U4_8006a0b4 col = D_80033f2c;
    Crater_8006a0b4 p;
    f32 h;
    func_80067184(3, arg0, NULL, &col, arg1 * 0.1f, arg1 * 0.7f, arg1 * 0.7f, arg1 * 0.37f);
    func_80067184(1, arg0, NULL, &col, arg1 * 0.15f, arg1 * 1.5f, arg1 * 0.5f, arg1 * 0.7f);
    h = func_8005c7e0(arg0->x, arg0->z, &D_80128c28, 0) - 2.0f;
    if (h < arg0->y) {
        p.pos.x = arg0->x;
        p.pos.y = h;
        p.pos.z = arg0->z;
        p.f14 = D_8012a310;
        p.f18 = 0x30;
        p.f19 = 0x40;
        p.fC = 4.0f;
        p.f10 = 0x300;
        p.f1C = 30.0f;
        func_800373bc(&func_80043a9c, &p, 2, 15);
    }
}
