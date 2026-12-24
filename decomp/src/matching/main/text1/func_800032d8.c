typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x6B];
    u8 motor_active;
    u8 state_flags;
    u8 pad6D[0x17];
    s32 sync_latch_id;
} PadRecord;

extern void osRecvMesg(void *, void *, s32);
extern void osSendMesg(void *, void *, s32);
extern PadRecord pad_record_entries[4];
extern u8 pad_gate_open_flag;
extern s32 pad_press_record_author_msgq;

s32 sync_acquire_release_cycle(s32 sync_id) {
    s32 pad_idx;

    if (pad_gate_open_flag == 0) {
        osRecvMesg(&pad_press_record_author_msgq, NULL, 1);
        for (pad_idx = 0; pad_idx < 4; pad_idx++) {
            if (pad_record_entries[pad_idx].motor_active != 0 && sync_id == pad_record_entries[pad_idx].sync_latch_id) {
                pad_record_entries[pad_idx].state_flags |= 2;
                osSendMesg(&pad_press_record_author_msgq, NULL, 0);
                return 1;
            }
        }
        osSendMesg(&pad_press_record_author_msgq, NULL, 0);
    }
    return 0;
}
