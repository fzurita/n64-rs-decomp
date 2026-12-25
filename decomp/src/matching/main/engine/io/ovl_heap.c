/* Merged Pure-C TU: main/text2/tu_80035290 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 D_800a2ed0[];
extern u8 D_800c17a0[];
extern u8 D_800fedf0[];

void ovl_heap_region_enable(u8 arg0) {
    extern void heap_role_region_build_from_base_size(void *, s32);

    u8 *var_v1 = NULL;
    s32 var_a1 = 0;
    if (arg0 == 2) {
        var_v1 = D_800a2ed0;
        var_a1 = D_800fedf0 - var_v1;
    } else if (arg0 == 1) {
        var_v1 = D_800c17a0;
        var_a1 = D_800fedf0 - var_v1;
    }
    heap_role_region_build_from_base_size(var_v1, var_a1);
}

void ovl_heap_region_disable(void) {
    extern s32 heap_role_region_build_from_base_size();

    heap_role_region_build_from_base_size(0, 0);
}
