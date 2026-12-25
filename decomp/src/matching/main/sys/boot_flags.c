/* Merged Pure-C TU: main/sys/boot_flags (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 D_80101b10;
extern u32 D_8002e5b0;
extern u64 D_800300a0;
extern u8 disk_complete_flag;
extern u8 osResetType_low_byte;
extern s32 osTvType;

extern u64 osGetTime(void);
float vi_time_ratio_sample(void);
u8 get_disk_complete_flag(void);
u8 get_os_reset_type_low_byte(void);

f32 vi_time_ratio_sample(void) {
    f32 var_f0;

    var_f0 = 16.666666f;
    if (D_80101b10 == 1) {
        var_f0 = 20.0f;
    }
    return var_f0;
}

u8 get_disk_complete_flag(void) {
    return D_80101b10;
}

u32 boot_elapsed_us_sample(void) {
    u32 prev = D_8002e5b0;
    u32 now = (u32)osGetTime();
    u32 dt = now - prev;
    D_8002e5b0 = now;
    return (u32)((((u64)dt * 1000000000ULL) / D_800300a0) / 1000ULL);
}

u8 get_os_reset_type_low_byte(void) {
    return *(u8 *)0x8000030F;
}

void tv_boot_flag_latch_apply(void) {
    s32 mode = osTvType;
    switch (mode) {
    case OS_TV_PAL:
        disk_complete_flag = 1;
        break;
    case OS_TV_NTSC:
        disk_complete_flag = 0;
        break;
    case OS_TV_MPAL:
        disk_complete_flag = mode;
        break;
    }
}
