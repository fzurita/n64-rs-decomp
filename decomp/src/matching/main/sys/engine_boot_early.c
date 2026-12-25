/* Merged Pure-C TU: main/text1/tu_800012d0 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    void *rom[8];
    void *ram[8];
    u32 size[8];
    s32 count;
    void *bss;
    u32 bssSize;
} OvlLoad;

extern s32 D_8002e520;
extern u8 D_b0096ce0[];
extern u8 D_b00fdec0[];
extern u8 D_b0126660[];
extern u8 D_800960e0[];
extern u8 D_800fd2c0[];
extern u8 D_800be880[];
extern u8 D_800a1920[];
extern u8 D_80145d90[];
extern u8 D_000671e0[];
extern u8 D_00001b30[];
extern u8 D_000287a0[];
extern u8 D_00002f20[];
extern u8 D_0000b840[];
extern u8 D_000015b0[];
extern s32 D_8002e4d0;

extern void osInvalICache(void *, s32);
extern void osWritebackDCacheAll(void);
extern void osInvalDCache(void *, s32);
extern void overlay_dma_load(OvlLoad *);

void overlay_load_by_id(s32 ovl) {
    OvlLoad desc;
    if (ovl != D_8002e520) {
        switch (ovl) {
            case 0:
                desc.rom[0] = D_b0096ce0;
                desc.ram[0] = D_800960e0;
                desc.size[0] = (u32)D_000671e0;
                desc.count = 1;
                desc.bss = D_800fd2c0;
                desc.bssSize = (u32)D_00001b30;
                break;
            case 1:
                desc.rom[0] = D_b00fdec0;
                desc.ram[0] = D_800960e0;
                desc.size[0] = (u32)D_000287a0;
                desc.count = 1;
                desc.bss = D_800be880;
                desc.bssSize = (u32)D_00002f20;
                break;
            case 2:
                desc.rom[0] = D_b0126660;
                desc.ram[0] = D_800960e0;
                desc.size[0] = (u32)D_0000b840;
                desc.count = 1;
                desc.bss = D_800a1920;
                desc.bssSize = (u32)D_000015b0;
                break;
        }
        osInvalICache(D_800960e0, D_80145d90 - D_800960e0);
        osWritebackDCacheAll();
        osInvalDCache(D_800960e0, D_80145d90 - D_800960e0);
        overlay_dma_load(&desc);
        D_8002e520 = ovl;
    }
}

s32 *display_mode_latch_ff_screen_cfg_ptr_getter(void) {
    return &D_8002e4d0;
}
