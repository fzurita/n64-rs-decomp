/* Merged Pure-C TU: main/engine/io/ovl_heap (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 g_ovl2_bss_end[];
extern u8 g_ovl1_bss_end[];
extern u8 g_main_bss_start[];

void ovl_heap_region_enable(u8 arg0) {
    extern void heap_role_region_build_from_base_size(void *, s32);

    u8 *var_v1 = NULL;
    s32 var_a1 = 0;
    if (arg0 == 2) {
        var_v1 = g_ovl2_bss_end;
        var_a1 = g_main_bss_start - var_v1;
    } else if (arg0 == 1) {
        var_v1 = g_ovl1_bss_end;
        var_a1 = g_main_bss_start - var_v1;
    }
    heap_role_region_build_from_base_size(var_v1, var_a1);
}

void ovl_heap_region_disable(void) {
    extern s32 heap_role_region_build_from_base_size();

    heap_role_region_build_from_base_size(0, 0);
}
