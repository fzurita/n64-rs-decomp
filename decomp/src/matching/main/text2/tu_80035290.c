/* Merged Pure-C TU: main/text2/tu_80035290 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 D_800a2ed0[];
extern u8 D_800c17a0[];
extern u8 D_800fedf0[];

void func_80035290(u8 arg0) {
    extern void func_80002ac8(void *, s32);

    u8 *var_v1 = NULL;
    s32 var_a1 = 0;
    if (arg0 == 2) {
        var_v1 = D_800a2ed0;
        var_a1 = D_800fedf0 - var_v1;
    } else if (arg0 == 1) {
        var_v1 = D_800c17a0;
        var_a1 = D_800fedf0 - var_v1;
    }
    func_80002ac8(var_v1, var_a1);
}

void func_800352e8(void) {
    extern s32 func_80002ac8();

    func_80002ac8(0, 0);
}
