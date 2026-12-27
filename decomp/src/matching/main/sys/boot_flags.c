/* Merged Pure-C TU: main/sys/boot_flags (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 g_disk_complete_state;
extern u32 g_boot_elapsed_prev_count;
extern u64 g_boot_os_clock_rate;
extern u8 disk_complete_flag;
extern u8 osResetType_low_byte;
extern s32 osResetType;
extern s32 osTvType;

extern u64 osGetTime(void);
float vi_time_ratio_sample(void);
u8 get_disk_complete_flag(void);
u8 get_os_reset_type_low_byte(void);

f32 vi_time_ratio_sample(void) {
    f32 frameMs;

    frameMs = 16.666666f;
    if (g_disk_complete_state == 1) {
        frameMs = 20.0f;
    }
    return frameMs;
}

u8 get_disk_complete_flag(void) {
    return g_disk_complete_state;
}

u32 boot_elapsed_us_sample(void) {
    u32 prev = g_boot_elapsed_prev_count;
    u32 now = (u32)osGetTime();
    u32 dt = now - prev;
    g_boot_elapsed_prev_count = now;
    return (u32)((((u64)dt * 1000000000ULL) / g_boot_os_clock_rate) / 1000ULL);
}

u8 get_os_reset_type_low_byte(void) {
#ifdef PC_PORT
    /* On N64 BE, 0x8000030F is the low byte (+3) of s32 osResetType (0x8000030C).
     * On LE PC_PORT, raw 0x8000030F would read byte +3 (high byte) and bypass guestmem. */
    return (u8)osResetType;
#else
    return *(u8 *)0x8000030F;
#endif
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
