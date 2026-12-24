/* @rodata_f32 0x3f333333=ovl0_D_80097fd0 0x3f000000=ovl0_D_80097fd4 */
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

typedef struct { u8 pad_0[0x30]; s32 f_0x30; u8 pad_1[0x4]; void *f_0x38; } ArgBE;
extern s32 func_8004fbc4();
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern void func_8006ab44(u16, void *, void *, void *, f32);
extern f32 ovl0_func_800becd4();
extern s32 ovl0_D_80097eac;
extern s32 D_80128c28;
void ovl0_func_800beea0(ArgBE *arg0) {
    f32 sp18[3];
    f32 sp28[3];
    f32 sp38[3];
    f32 sp48[3];
    f32 sp58[3];
    f32 unused[8];
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f20;
    s32 var_s0;
    func_8004fbc4(arg0->f_0x30, &ovl0_D_80097eac, 0, sp58, 0, 0);
    func_8006ab44((*(u16 *)((s8 *)(arg0->f_0x38) + (0x198))), sp18, sp28, sp38, 0.7f);
    var_s0 = 0;
    sp18[0] = (sp58[0] - (sp28[0] * 0.5f)) - (sp38[0] * 0.5f);
    sp18[1] = (sp58[1] - (sp28[1] * 0.5f)) - (sp38[1] * 0.5f);
    sp18[2] = (sp58[2] - (sp28[2] * 0.5f)) - (sp38[2] * 0.5f);
    do {
        temp_f20 = (f32) var_s0;
        temp_f12 = sp18[0] + (sp38[0] * 0.5f * temp_f20);
        temp_f14 = sp18[2] + (sp38[2] * 0.5f * temp_f20);
        sp48[0] = temp_f12;
        sp48[2] = temp_f14;
        sp48[1] = func_8005c7e0(temp_f12, temp_f14, &D_80128c28, 0);
        ovl0_func_800becd4(sp48);
        temp_f12_2 = sp18[0] + sp28[0] + (sp38[0] * 0.5f * temp_f20);
        var_s0 += 1;
        temp_f14_2 = sp18[2] + sp28[2] + (sp38[2] * 0.5f * temp_f20);
        sp48[0] = temp_f12_2;
        sp48[2] = temp_f14_2;
        sp48[1] = func_8005c7e0(temp_f12_2, temp_f14_2, &D_80128c28, 0);
        ovl0_func_800becd4(sp48);
    } while (var_s0 < 3);
}
