/* @rodata_f32 0x3f19999a=ovl0_D_800967e4,ovl0_D_8009681c 0x3e4ccccd=ovl0_D_8009680c 0x3e99999a=ovl0_D_80096810 0x3f0ccccd=ovl0_D_80096814 0x3f4ccccd=ovl0_D_80096818 0x3f000000=ovl0_D_80096820 0x3d23d70a=ovl0_D_80096824 0x41a00000=ovl0_D_80096828 0x3f800000=ovl0_D_8009682c */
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
typedef struct { u8 pad[0x18]; s8 f18; u8 pad2[7]; } Msg20;
typedef struct { u8 pad_0[0x4]; u16 f_0x4; u16 f_0x6; Vec3 *f_0x8; } ArgA5;
typedef struct { u8 pad_0[0x184]; u16 f_0x184; u8 pad_end[0x11A]; } ElemA5;
typedef struct { u8 pad[0xC]; s32 fC[4]; } S_121710;

extern s32 pad_press_record_author(u8, void *);
extern s32 func_800032d8(s32);
extern u8 get_pad_record_active_flag(u8);
extern f32 func_80018960(Vec3 *, void *);
extern s32 func_80035cac(u16, s32, Msg20 *);
extern s32 func_80058ba0(Vec3 *, f32);
extern s32 func_8006894c(Vec3 *, f32, f32);
extern s32 func_8006c0a0(Vec3 *, u16, f32, s32);
extern s32 func_8006c2b4(Vec3 *, s32, Vec3 *, f32);
extern void ovl0_func_8009b62c(Vec3 *);
extern void ovl0_func_800a29d8(void *, f32);
extern void ovl0_func_800b88c4(void *, Vec3 *, f32);
extern void ovl0_func_800e1824(s32, s32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800fd7c0;
extern s32 ovl0_D_800fe610;
extern S_121710 D_80121710;
extern s32 D_80121720;
extern ElemA5 D_80128988[];
extern u8 D_80129408;
extern u8 D_801294f6;
extern u16 D_8012a14e;
void ovl0_func_800a5098(void *arg0, ArgA5 *arg1) {
    Vec3 sp28;
    Msg20 sp38;
    Vec3 sp58;
    f32 temp_f4;
    f32 var_f20;
    f32 var_f20_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    Vec3 *temp_s2;

    temp_s2 = arg1->f_0x8;
    if (D_80129408 == 0 && D_801294f6 == 0) {
        temp_a0 = *(s32 *)((s8 *)arg0 + 0xB8);
        if (!(D_80121710.fC[temp_a0] & 0x800000) && !(D_80128988[temp_a0].f_0x184 & 0x78)) {
            if (temp_s2 != NULL) {
                func_800864bc(0, (u8 *)arg0 + 4, (u8 *)arg0 + 0x28, 24.0f, 0.6f, 0, 0x1A, 0x7F, 0x5A);
                switch (*(u16 *)((s8 *)arg0 + 0xB4)) {
                case 0:
                case 2:
                case 8:
                    var_f20 = 0.2f;
                    break;
                case 3:
                case 4:
                case 6:
                    var_f20 = 0.3f;
                    break;
                case 1:
                case 7:
                    var_f20 = 0.55f;
                    break;
                case 5:
                    var_f20 = 0.8f;
                    break;
                }
                switch (arg1->f_0x4) {
                case 0xA:
                case 0xB:
                case 0xD:
                    func_8006c2b4(temp_s2, 0, &sp58, -0.1f);
                    func_80058ba0(&sp58, var_f20 * 0.6f);
                    break;
                case 0xC:
                    func_8006c2b4(temp_s2, 0, &sp58, -0.1f);
                    func_8006c0a0(&sp58, 0xFFFF, var_f20 * 0.5f, 0);
                    break;
                default:
                    func_8006c2b4(temp_s2, 0, &sp58, -0.1f);
                    func_8006894c(&sp58, var_f20 * 0.04f, 0.02f);
                    break;
                }
            }
            ovl0_func_800a29d8(arg0, (f32)(s32)arg1->f_0x6);
            var_f20_2 = (f32)(s32)arg1->f_0x6 / 20.0f;
            if (var_f20_2 > 1.0f) {
                var_f20_2 = 1.0f;
            }
            if (var_f20_2 < 0.0f) {
                var_f20_2 = 0.0f;
            }
            if (!(D_80121720 & 0x60) && ovl0_D_800fe610 == 0 && (ovl0_D_800fe610 >= *(s32 *)((s8 *)arg0 + 0x1C4) || !get_pad_record_active_flag(*(u8 *)((s8 *)arg0 + 0xBB)))) {
                temp_a0_2 = *(s32 *)((s8 *)arg0 + 0x1C0);
                if (temp_a0_2 != -1) {
                    func_800032d8(temp_a0_2);
                }
                temp_v0 = pad_press_record_author(*(u8 *)((s8 *)arg0 + 0xBB), &ovl0_D_800fd7c0);
                *(s32 *)((s8 *)arg0 + 0x1C0) = temp_v0;
                if (temp_v0 != -1) {
                    *(s32 *)((s8 *)arg0 + 0x1C4) = 0;
                }
            }
            if (temp_s2 != NULL) {
                sp28.x = *(f32 *)((s8 *)arg0 + 4) - temp_s2->x;
                temp_f4 = *(f32 *)((s8 *)arg0 + 8) - temp_s2->y;
                sp28.y = temp_f4;
                sp28.z = *(f32 *)((s8 *)arg0 + 0xC) - temp_s2->z;
                if ((temp_f4 > 0.0f && *(f32 *)((s8 *)arg0 + 0x20) > 0.0f) || (temp_f4 < 0.0f && *(f32 *)((s8 *)arg0 + 0x20) < 0.0f)) {
                    *(f32 *)((s8 *)arg0 + 0x14C) += *(f32 *)((s8 *)arg0 + 0x148) * var_f20_2;
                } else {
                    *(f32 *)((s8 *)arg0 + 0x14C) -= *(f32 *)((s8 *)arg0 + 0x148) * var_f20_2;
                }
                ovl0_func_8009b62c(&sp28);
                if (func_80018960(&sp28, (u8 *)arg0 + 0x10) > 0.0f) {
                    *(f32 *)((s8 *)arg0 + 0x13C) += *(f32 *)((s8 *)arg0 + 0x138) * var_f20_2;
                } else {
                    *(f32 *)((s8 *)arg0 + 0x13C) -= *(f32 *)((s8 *)arg0 + 0x138) * var_f20_2;
                }
                ovl0_func_800b88c4(arg0, &sp28, var_f20_2);
            }
            ovl0_func_800e1824(0, 0);
            sp38.f18 = 0xB;
            func_80035cac(D_8012a14e, 9, &sp38);
        }
    }
}
