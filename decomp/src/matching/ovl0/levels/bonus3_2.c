/* Merged Pure-C TU: ovl0/levels/bonus3_2 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern const char ovl0_D_8009ae00[];
extern s32 ovl0_D_800fede0;

extern u8 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern u8 ovl0_func_800b9130(void *, f32);
extern void ovl0_func_800b962c(const char *, s32);
extern void ovl0_func_800b9664(s32);
extern s32 ovl0_func_800b9038();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b90fc();
void ovl0_func_800fb148(void);
void ovl0_func_800fb164(void);
void ovl0_func_800fb1cc(void);

s32 ovl0_func_800fb020(void) {
    if (ovl0_D_800fede0 == 0) {
        if (ovl0_func_800b8ee8(1) == 0x25 && ovl0_func_800b8ee8(2) == 0xF) {
            ovl0_D_800fede0 = 1;
            ovl0_func_800b962c(ovl0_D_8009ae00, 0);
            ovl0_func_800b9664(0);
            ovl0_func_800b9130(ovl0_func_800fb148, 5.5f);
        } else if (ovl0_func_800b8ee8(1) == 0x25 && ovl0_func_800b8e68(4) == 1) {
            ovl0_D_800fede0 = 1;
            ovl0_func_800b962c(ovl0_D_8009ae00, 0);
            ovl0_func_800b9664(1);
            ovl0_func_800b9130(ovl0_func_800fb164, 4.5f);
        }
        if (ovl0_func_800b8e68(3) == 0 && ovl0_func_800b8ee8(3) > 0) {
            if (ovl0_func_800b8ee8(3) == (0xF - ovl0_func_800b8ee8(2))) {
                ovl0_func_800b8e0c(3, 1);
            }
        }
    }
    return 0;
}

void ovl0_func_800fb148(void) {
    ovl0_func_800b9038();
}

void ovl0_func_800fb164(void) {
    ovl0_func_800b9004();
}

s32 ovl0_func_800fb180(void) {
    ovl0_func_800b90fc(&ovl0_func_800fb1cc, 1, 1, 0, 0);
    ovl0_D_800fede0 = 0;
    return 0;
}

s32 ovl0_func_800fb1bc(void) {
    return 0;
}

s32 ovl0_func_800fb1c4(void) {
    return 0;
}

void ovl0_func_800fb1cc(void) {
    s32 i;
    for (i = 0xA; i < 0x19; i++) {
        ovl0_func_800b8e0c(i, 1);
    }
}
