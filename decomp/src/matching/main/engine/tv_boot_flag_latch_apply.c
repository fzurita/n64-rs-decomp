#include "types.h"

extern u8 disk_complete_flag;

extern u8 osResetType_low_byte;

extern s32 osTvType;

float vi_time_ratio_sample(void);

u8 get_disk_complete_flag(void);

u8 get_os_reset_type_low_byte(void);



/* --- member 3: tv_boot_flag_latch_apply --- */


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
