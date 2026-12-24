/* @rodata_f32 0x3f7fe5c9=D_800345dc 0x3727c5ac=D_800345e0 0x42652ee1=D_800345e4 0x40400000=D_800345e8 0x3ea8f5c3=D_800345ec */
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
    u8 pad_0[0xC];
    Vec3f f_0xC;
    Vec3f f_0x18;
    u8 pad_24[0x1C];
    f32 f_0x40;
    f32 f_0x44;
    f32 f_0x48;
    u8 pad_4C[0x24];
    u8 f_0x70[0x20];
    Vec3f f_0x90;
} UnkObj;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(void *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800183d4(void *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80051770(UnkObj *);

void func_80072eb0(UnkObj *arg0, f32 arg1) {
    Vec3f sp10;
    Vec3f sp20 = { 0.0f, 1.0f, 0.0f };
    f32 ang;
    ang = func_80018960(&sp20, &arg0->f_0x18);
    if (ang < 0.9996f) {
        func_80013f98(&arg0->f_0x90, &arg0->f_0x18, &sp20);
        if (func_800188a4(&arg0->f_0x90) > 0.00001f) {
            ang = func_80017de4(ang) * 57.29578f;
            if (ang > arg1 * 3.0f) {
                ang = arg1 * 3.0f;
            }
            func_800183d4(arg0->f_0x70, &arg0->f_0x90, ang);
            func_8001721c(arg0->f_0x70, &arg0->f_0xC, &sp10);
            arg0->f_0xC = sp10;
            func_8001721c(arg0->f_0x70, &arg0->f_0x18, &sp10);
            arg0->f_0x18 = sp10;
            func_80051770(arg0);
            arg0->f_0x44 -= (arg0->f_0x40 - arg0->f_0x48) * arg1 * 0.33f;
            if (arg0->f_0x44 < arg0->f_0x48) {
                arg0->f_0x44 = arg0->f_0x48;
            }
        }
    }
}
