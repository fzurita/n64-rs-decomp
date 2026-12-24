/* @rodata_f32 0x41900000=ovl0_D_80096ac0 0xc1900000=ovl0_D_80096ac4 0x3f4ccccd=ovl0_D_80096ac8 0x41700000=ovl0_D_80096acc */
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
typedef struct { Vec3 p0; Vec3 p1; Vec3 p2; f32 pad[3]; } Mat30;
typedef struct { s32 f_0x0; u8 pad_0[0x3C]; f32 f_0x40; f32 f_0x44; } ArgA7;
typedef struct { s32 f_0x0; u8 pad_0[0xB2]; u16 f_0xB6; u8 pad_1[0xB4]; f32 f_0x16C; } S1_A7;
typedef struct { u8 pad_0[0x4]; void *f_0x4; u8 pad_end[0x13C]; } ElemA7;

extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern void func_800184c0(Quat *, Vec3 *, f32);
extern s32 func_8004fbc4(s32, const char *, s32, Mat30 *, s32, s32);
extern s32 func_80055c10(s32, u16, Mat30 *, void *, u16, f32, f32);
extern u8 ovl0_func_800b8a04(Mat30 *, Vec3 *, S1_A7 *);
extern const char ovl0_D_80096ab8[];
extern const char ovl0_D_80096abc[];
extern s32 ovl0_D_800fb3f0;
extern Vec3 ovl0_D_800fb470[];
extern s32 D_8012898c;
extern ElemA7 D_801298e8[];
void ovl0_func_800a7e30(ArgA7 *arg0, s32 arg1, Vec3 *arg2) {
    Mat30 sp20;
    Vec3 sp50;
    Quat sp60;
    f32 var_f4;
    S1_A7 *temp_s1;
    s32 side;

    temp_s1 = (S1_A7 *)((u8 *)&D_8012898c + (arg0->f_0x0 * 0x2A0));
    if (arg1 & 1) {
        func_8004fbc4(temp_s1->f_0x0, ovl0_D_80096ab8, 0, &sp20, 0, 0);
    } else {
        func_8004fbc4(temp_s1->f_0x0, ovl0_D_80096abc, 0, &sp20, 0, 0);
    }
    if (*(u16 *)((s8 *)D_801298e8[arg0->f_0x0].f_0x4 + 4) == 3) {
        side = arg1 & 1;
        ovl0_func_800b8a04(&sp20, &ovl0_D_800fb470[side], temp_s1);
        if (side != 0) {
            var_f4 = arg0->f_0x44;
            if (var_f4 > 0.0f && var_f4 < 18.0f) {
                func_800184c0(&sp60, &sp20.p2, -var_f4 * 0.8f);
                sp50 = sp20.p1;
                func_8001721c(&sp60, &sp50, &sp20.p1);
            }
        } else {
            var_f4 = arg0->f_0x40;
            if (var_f4 < 0.0f && var_f4 > -18.0f) {
                func_800184c0(&sp60, &sp20.p2, -var_f4 * 0.8f);
                sp50 = sp20.p1;
                func_8001721c(&sp60, &sp50, &sp20.p1);
            }
        }
    }
    func_80055c10(0, temp_s1->f_0xB6, &sp20, &ovl0_D_800fb3f0, 1, 15.0f, temp_s1->f_0x16C);
    *arg2 = sp20.p0;
}
