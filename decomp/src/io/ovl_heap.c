/* Merged Pure-C TU: main/engine/io/ovl_heap (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 g_ovl2_bss_end[];
extern u8 g_ovl1_bss_end[];
extern u8 g_main_bss_start[];

extern s32 heap_role_region_build_from_base_size(void *, s32);

void ovl_heap_region_enable(u8 ovl_id) {
    u8 *base = NULL;
    s32 size = 0;
    if (ovl_id == 2) {
        base = g_ovl2_bss_end;
        size = g_main_bss_start - base;
    } else if (ovl_id == 1) {
        base = g_ovl1_bss_end;
        size = g_main_bss_start - base;
    }
    heap_role_region_build_from_base_size(base, size);
}

void ovl_heap_region_disable(void) {
    heap_role_region_build_from_base_size(0, 0);
}
