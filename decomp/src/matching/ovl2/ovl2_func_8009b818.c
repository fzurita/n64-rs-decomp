/* @rodata_f32 0x3e99999a=ovl2_D_8009651c 0x3f800000=ovl2_D_80096520 0x3e4ccccd=ovl2_D_80096524 */
#include "types.h"

extern u16 ovl2_D_800a1b04;
extern u8 ovl2_D_800a1aff;
extern u8 D_80121710;

extern const char ovl2_D_8009647c[]; /* "i_gtu_hi" */
extern const char ovl2_D_80096488[]; /* "i_gtu_hi_dst" */
extern const char ovl2_D_80096498[]; /* "i_mtu_hi" */
extern const char ovl2_D_800964a4[]; /* "megaturret" */
extern const char ovl2_D_800964b0[]; /* "megaturdst" */
extern const char ovl2_D_800964bc[]; /* "r_tur_hi" */
extern const char ovl2_D_800964c8[]; /* "r_tur_dst" */
extern const char ovl2_D_800964d4[]; /* "b_ttu_hi" */
extern const char ovl2_D_800964e0[]; /* "b_ttu_dst" */
extern const char ovl2_D_800964ec[]; /* "bld_a_dst" */
extern const char ovl2_D_800964f8[]; /* "bld_b_dst" */
extern const char ovl2_D_80096504[]; /* "bld_c_dst" */
extern const char ovl2_D_80096510[]; /* "fueltnk_dst" */

extern s32 func_80007e08(const char *a, const char *b);
extern void func_80066e00(f32 *v, f32 lo, f32 hi);
extern void ovl2_func_8009d73c(s32 a0, s32 a1, void *obj, f32 *v);

u8 ovl2_func_8009b818(const char *name, char *dst, void *obj, u8 c) {
    u8 isTurret;
    u8 isBuilding;
    u8 play;

    isTurret = 0;
    isBuilding = 0;
    if (ovl2_D_800a1b04 != 0) {
        if (func_80007e08(ovl2_D_8009647c, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, ovl2_D_80096488, 13);
            }
            isTurret = 1;
        }
        if (func_80007e08(ovl2_D_80096498, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, ovl2_D_80096488, 13);
            }
            isTurret = 1;
        }
        if (func_80007e08(ovl2_D_800964a4, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, ovl2_D_800964b0, 11);
            }
            isTurret = 1;
        }
        if (func_80007e08(ovl2_D_800964bc, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, ovl2_D_800964c8, 10);
            }
            isTurret = 1;
        }
        if (func_80007e08(ovl2_D_800964d4, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, ovl2_D_800964e0, 10);
            }
            isTurret = 1;
        }
        if (D_80121710 == 7 && !isTurret) {
            switch (c) {
                case 1:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, ovl2_D_800964ec, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case 2:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, ovl2_D_800964f8, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case 3:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, ovl2_D_80096504, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case 4:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, ovl2_D_80096510, 12);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
            }
        }
    }
    play = 1;
    if (isBuilding) {
        ovl2_D_800a1aff++;
        if (ovl2_D_800a1aff & 1) {
            play = 0;
        }
    }
    if (isTurret && obj != NULL && play) {
        f32 v[3];
        v[0] = 0.3f;
        v[1] = 1.0f;
        v[2] = 0.2f;
        func_80066e00(v, 0.8f, 1.5f);
        ovl2_func_8009d73c(0, 5, obj, v);
    }
    return isTurret;
}
