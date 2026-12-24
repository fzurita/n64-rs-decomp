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
    u8 pad0[0x68];
    u8 pad_ready;
    u8 pad69;
    u8 motor_on;
    u8 motor_active;
    u8 state_flags;
    u8 pad6D[0x17];
    s32 sync_latch_id;
} PadRecord;

typedef struct {
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadType;

extern s32 osMotorInit(void *, void *, s32);
extern void osRecvMesg(void *, void *, s32);
extern void osSendMesg(void *, void *, s32);
extern void osMotorStop(void *);
extern PadRecord pad_record_entries[4];
extern s32 pad_press_record_author_msgq;
extern s32 pad_motor_ramp_tick_all_channels_msgq;
extern PadType pad_type_entries[4];

void func_80003458(void) {
    s32 i;
    osRecvMesg(&pad_press_record_author_msgq, NULL, 1);
    for (i = 0; i < 4; i++) {
        pad_record_entries[i].motor_active = 0;
        pad_record_entries[i].sync_latch_id = -1;
        if (pad_type_entries[i].type_byte != 8 && pad_type_entries[i].type_byte != 4 && pad_record_entries[i].pad_ready != 0) {
            if (osMotorInit(&pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[i], i) == 0) {
                osMotorStop(&pad_record_entries[i]);
            } else {
                pad_record_entries[i].pad_ready = 0;
            }
            pad_record_entries[i].motor_on = 0;
        }
    }
    osSendMesg(&pad_press_record_author_msgq, NULL, 0);
}
