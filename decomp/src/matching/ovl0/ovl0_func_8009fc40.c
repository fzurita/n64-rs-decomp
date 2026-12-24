/* @rodata_f32 0x3c800000=ovl0_D_80096420,ovl0_D_8009642c,ovl0_D_80096438 0x3f000000=ovl0_D_80096424 0x412aaaab=ovl0_D_80096428 0x3e4ccccd=ovl0_D_80096430 0x3e800000=ovl0_D_80096434 0x3dcccccd=ovl0_D_8009643c 0x3d000000=ovl0_D_80096440,ovl0_D_80096450 0x43848000=ovl0_D_80096444 0x44230000=ovl0_D_80096448,ovl0_D_80096454 0x40a00000=ovl0_D_8009644c,ovl0_D_8009645c 0x441b0000=ovl0_D_80096458 */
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

extern s32 func_80003b60(void);
extern void func_8005b934(s32, u8, f32, u16);
extern s32 ovl0_D_800fb270[];
extern s32 ovl0_D_800fb288[];
extern f32 ovl0_D_800fb2a0;
extern s32 ovl0_D_800fb2a4;
extern u8 ovl0_D_800fb2a8;
extern u8 D_80121710;
void ovl0_func_8009fc40(void *arg0) {
    f32 temp_f0;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    s32 var_s0;

    var_s0 = ovl0_D_800fb2a4;
    if (!(ovl0_D_800fb2a0 > 0.0f) && !(((f32) (func_80003b60() & 0x3F) * 0.015625f) >= 0.5f)) {
        while (var_s0 == ovl0_D_800fb2a4) {
            if (D_80121710 != 0xF) {
                var_s0 = ovl0_D_800fb270[(s32) ((f32) (func_80003b60() & 0x3F) / 10.666667f)];
            } else {
                var_s0 = ovl0_D_800fb288[(s32) ((f32) (func_80003b60() & 0x3F) / 10.666667f)];
            }
        }
        switch (*(u16 *)((s8 *)(arg0) + (0xB4))) {
        case 0:
        case 1:
        case 8:
            if (ovl0_D_800fb2a8 == 1) {
                if ((((f32) (func_80003b60() & 0x3F) * 0.015625f) < 0.2f) && (ovl0_D_800fb2a4 != 0x112) && (((*(f32 *)((s8 *)(arg0) + (0xC0))) / (*(f32 *)((s8 *)(arg0) + (0xC4)))) > 0.25f)) {
                    var_s0 = 0x112;
                    ovl0_D_800fb2a4 = 0x112;
                    break;
                }
                if (((f32) (func_80003b60() & 0x3F) * 0.015625f) < 0.1f) {
                    do {
                        temp_f0 = (f32) (func_80003b60() & 0x3F) * 0.03125f;
                        var_s0 = (s32)((D_80121710 != 0xF) ? (temp_f0 + 265.0f) : (temp_f0 + 652.0f));
                    } while (var_s0 == ovl0_D_800fb2a4);
                    if ((var_s0 != ovl0_D_800fb2a4) && (var_s0 != 0x28C)) {
                        func_8005b934(var_s0, 0x73, 0.0f, 0);
                        ovl0_D_800fb2a4 = var_s0;
                        ovl0_D_800fb2a0 = 5.0f;
                    }
                    ovl0_D_800fb2a4 = var_s0;
                    temp_f2 = (f32) (func_80003b60() & 0x3F) * 0.03125f;
                    if (D_80121710 != 0xF) {
                        var_f0_2 = temp_f2 + 620.0f;
                    } else {
                        var_f0_2 = temp_f2 + 652.0f;
                    }
                    var_s0 = (s32) var_f0_2;
                    break;
                } else if (((f32) (func_80003b60() & 0x3F) * 0.015625f) < 0.1f) {
                    var_s0 = 0x28C;
                    if (D_80121710 != 0xF) {
                        var_s0 = 0x102;
                    }
                    ovl0_D_800fb2a4 = var_s0;
                    break;
                }
                break;
            }
        default:
            ovl0_D_800fb2a4 = var_s0;
            break;
        }
        func_8005b934(var_s0, 0x73, 0.0f, 1);
        ovl0_D_800fb2a0 = 5.0f;
    }
}
