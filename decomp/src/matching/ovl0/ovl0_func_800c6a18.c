/* @rodata_f32 0x3f800000=ovl0_D_80098768 0x40000000=ovl0_D_8009876c,ovl0_D_80098770 0x3f000000=ovl0_D_80098774 0x40490fdb=ovl0_D_80098778 */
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
typedef struct { f32 x, y, z, w; } Quat;
typedef struct {
    u8 pad_0[0xC];
    Vec3 f_0xC;
    Vec3 f_0x18;
    u8 pad_1[0x34];
    f32 f_0x58;
    f32 f_0x5C;
    f32 f_0x60;
    u8 pad_2[0x4];
    f32 f_0x68;
    Vec3 f_0x6C;
    Vec3 f_0x78;
} ArgC6;

extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern void func_800182cc(Quat *, u8, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern f32 func_8002b2e0(f32);
void ovl0_func_800c6a18(ArgC6 *arg0, f32 arg1) {
    Quat sp10;
    Quat sp20;
    Quat sp30;
    Vec3 sp40;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    temp_f2 = arg0->f_0x58 + (arg1 * arg0->f_0x60);
    arg0->f_0x58 = temp_f2;
    if (temp_f2 > 1.0f) {
        arg0->f_0x58 = temp_f2 - 2.0f;
    }
    temp_f2_2 = arg0->f_0x5C + (arg1 * arg0->f_0x60);
    arg0->f_0x5C = temp_f2_2;
    if (temp_f2_2 > 1.0f) {
        arg0->f_0x5C = temp_f2_2 - 2.0f;
    }
    temp_f0 = arg0->f_0x68 + (arg1 * 0.5f);
    arg0->f_0x68 = temp_f0;
    if (temp_f0 > 1.0f) {
        arg0->f_0x68 = 1.0f;
    }
    func_800182cc(&sp10, 0, func_8002b2e0(arg0->f_0x58 * 3.1415927f) * arg0->f_0x68);
    func_800182cc(&sp20, 2, func_8002b2e0(arg0->f_0x5C * 3.1415927f) * arg0->f_0x68);
    func_8001853c(&sp20, &sp10, &sp30);
    func_8001721c(&sp30, &arg0->f_0x6C, &sp40);
    arg0->f_0xC = sp40;
    func_8001721c(&sp30, &arg0->f_0x78, &sp40);
    arg0->f_0x18 = sp40;
}
