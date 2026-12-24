/* @rodata_f32 0x3f800000=ovl1_D_80096804,ovl1_D_8009680c,ovl1_D_80096814 0x40f00000=ovl1_D_80096808 0x40a00000=ovl1_D_80096810 */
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

extern f32 func_8005ad34(f32);
extern s32 func_8005ada4(f32 *, s32 *, s32, f32);
extern f32 ovl1_D_800bea64;
extern f32 ovl1_D_800bea68;
extern f32 ovl1_D_800beb60;
extern f32 ovl1_D_800beb70;
extern s32 ovl1_D_800bedc0;
extern s32 ovl1_D_800bedd0;
s32 ovl1_func_8009f474(s32 arg0, s32 arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    s32 var_v0;

    if (ovl1_D_800bea68 < 1.0f) {
        temp_f0 = ovl1_D_800bea68 + (arg2 / 7.5f);
        ovl1_D_800bea68 = temp_f0;
        if (temp_f0 > 1.0f) {
            ovl1_D_800bea68 = 1.0f;
        }
    }
    if (ovl1_D_800bea64 < 1.0f) {
        temp_f0_2 = ovl1_D_800bea64 + (arg2 / 5.0f);
        ovl1_D_800bea64 = temp_f0_2;
        if (temp_f0_2 >= 1.0f) {
            ovl1_D_800bea64 = 1.0f;
        }
    }
    func_8005ada4(&ovl1_D_800beb70, &ovl1_D_800bedc0, arg0, func_8005ad34(ovl1_D_800bea68));
    func_8005ada4(&ovl1_D_800beb60, &ovl1_D_800bedd0, arg1, func_8005ad34(ovl1_D_800bea64));
    var_v0 = 0;
    if ((ovl1_D_800bea64 >= 1.0f) && (ovl1_D_800bea68 >= 1.0f)) {
        var_v0 = 1;
    }
    return var_v0;
}
