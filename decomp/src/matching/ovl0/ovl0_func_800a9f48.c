/* @rodata_f32 0x41480000=ovl0_D_80096c34 */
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

typedef struct { s32 f_0x0; s32 f_0x4; s32 f_0x8; } Vec3;
typedef struct { s32 f_0x0; u8 pad_0[0xB2]; u16 f_0xB6; u8 pad_1[0xB4]; f32 f_0x16C; } S1_A9;
typedef struct { u8 pad_0[0x4]; void *f_0x4; u8 pad_end[0x13C]; } ElemA9;

extern s32 func_8004fbc4(s32, const char *, s32, Vec3 *, s32, s32);
extern s32 func_80055c10(s32, u16, void *, void *, u16, f32, f32);
extern u8 ovl0_func_800b8a04();
extern const char ovl0_D_80096bbc[];
extern s32 ovl0_D_800fb4a0;
extern Vec3 ovl0_D_800fb4d4[];
extern s32 D_8012898c;
extern ElemA9 D_801298e8[];
void ovl0_func_800a9f48(s32 *arg0, s32 arg1, Vec3 *arg2) {
    Vec3 sp20;
    f32 unused[8];
    S1_A9 *temp_s1;
    temp_s1 = (S1_A9 *)((unsigned char *)&D_8012898c + (*arg0 * 0x2A0));
    func_8004fbc4(temp_s1->f_0x0, ovl0_D_80096bbc, arg1 & 1, &sp20, 0, 0);
    if ((*(u16 *)((s8 *)(D_801298e8[*arg0].f_0x4) + 4)) == 3) {
        ovl0_func_800b8a04(&sp20, &ovl0_D_800fb4d4[arg1 & 1], temp_s1);
    }
    func_80055c10(0, temp_s1->f_0xB6, &sp20, &ovl0_D_800fb4a0, 1, 12.5f, temp_s1->f_0x16C);
    *arg2 = sp20;
}
