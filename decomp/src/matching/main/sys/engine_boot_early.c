/* Merged Pure-C TU: main/sys/engine_boot_early (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    F5_PTR_CELL(void) rom[8];
    F5_PTR_CELL(void) ram[8];
    u32 size[8];
    s32 count;
    F5_PTR_CELL(void) bss;
    u32 bssSize;
} OvlLoad;

extern s32 g_current_overlay_id;
extern u8 g_ovl0_rom_start[];
extern u8 g_ovl1_rom_start[];
extern u8 g_ovl2_rom_start[];
extern u8 g_overlay_ram_start[];
extern u8 g_ovl0_bss_start[];
extern u8 g_ovl1_bss_start[];
extern u8 g_ovl2_bss_start[];
extern u8 g_ovl_region_ram_end[];
extern u8 g_ovl0_segment_size[];
extern u8 g_ovl0_bss_size[];
extern u8 g_ovl1_segment_size[];
extern u8 g_ovl1_bss_size[];
extern u8 g_ovl2_segment_size[];
extern u8 g_ovl2_bss_size[];
extern s32 g_default_display_cfg;

extern void osInvalICache(void *, s32);
extern void osWritebackDCacheAll(void);
extern void osInvalDCache(void *, s32);
extern s32 overlay_dma_load(void *);

enum OverlayId {
    OVERLAY_GAME     = 0,
    OVERLAY_FRONTEND = 1,
    OVERLAY_CUTSCENE = 2
};

void overlay_load_by_id(s32 ovl) {
    OvlLoad desc;
    if (ovl != g_current_overlay_id) {
        switch (ovl) {
            case OVERLAY_GAME:
                F5_PTR_SET(desc.rom[0], void, g_ovl0_rom_start);
                F5_PTR_SET(desc.ram[0], void, g_overlay_ram_start);
                desc.size[0] = (u32)g_ovl0_segment_size;
                desc.count = 1;
                F5_PTR_SET(desc.bss, void, g_ovl0_bss_start);
                desc.bssSize = (u32)g_ovl0_bss_size;
                break;
            case OVERLAY_FRONTEND:
                F5_PTR_SET(desc.rom[0], void, g_ovl1_rom_start);
                F5_PTR_SET(desc.ram[0], void, g_overlay_ram_start);
                desc.size[0] = (u32)g_ovl1_segment_size;
                desc.count = 1;
                F5_PTR_SET(desc.bss, void, g_ovl1_bss_start);
                desc.bssSize = (u32)g_ovl1_bss_size;
                break;
            case OVERLAY_CUTSCENE:
                F5_PTR_SET(desc.rom[0], void, g_ovl2_rom_start);
                F5_PTR_SET(desc.ram[0], void, g_overlay_ram_start);
                desc.size[0] = (u32)g_ovl2_segment_size;
                desc.count = 1;
                F5_PTR_SET(desc.bss, void, g_ovl2_bss_start);
                desc.bssSize = (u32)g_ovl2_bss_size;
                break;
        }
        osInvalICache(g_overlay_ram_start, g_ovl_region_ram_end - g_overlay_ram_start);
        osWritebackDCacheAll();
        osInvalDCache(g_overlay_ram_start, g_ovl_region_ram_end - g_overlay_ram_start);
        overlay_dma_load(&desc);
        g_current_overlay_id = ovl;
    }
}

s32 *display_mode_latch_ff_screen_cfg_ptr_getter(s32 modeIdx) {
    return &g_default_display_cfg;
}
