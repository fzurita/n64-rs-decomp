/* @rodata_f32 0x3f800000=D_80000460 */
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
    u16 duration;
    u16 count;
    u16 *on_table;
    u16 *off_table;
} PadRamp;

typedef struct {
    u8 pfs[0x68];
    u8 pad_ready;
    u8 probe_tried;
    u8 motor_on;
    u8 motor_active;
    u8 state_flags;
    u8 pad6D[3];
    PadRamp *ramp;
    f32 phase_timer;
    f32 on_dur;
    f32 off_dur;
    f32 ramp_elapsed;
    s32 sync_latch_id;
} PadRecord;

typedef struct {
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadType;

extern f32 func_80002dd0(void);
extern s32 func_80007c20(f32);
extern s32 osMotorInit(void *, PadRecord *, s32);
extern s32 osMotorStop(PadRecord *);
extern s32 func_80035908(PadRecord *);

extern PadRecord pad_record_entries[4];
extern u8 pad_motor_ramp_tick_all_channels_msgq[];
extern PadType pad_type_entries[4];

void func_80002ef0(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (pad_record_entries[i].motor_active != 0) {
            PadRamp *ramp = pad_record_entries[i].ramp;
            if (pad_record_entries[i].ramp_elapsed < (f32)ramp->duration && !(pad_record_entries[i].state_flags & 2)) {
                f32 pos = (pad_record_entries[i].ramp_elapsed / (f32)ramp->duration) * (f32)ramp->count;
                s32 idx = func_80007c20(pos);
                s32 last;
                f32 frac = pos - (f32)idx;
                last = pad_record_entries[i].ramp->count - 1;
                if (idx >= last) {
                    pad_record_entries[i].on_dur = (f32)pad_record_entries[i].ramp->on_table[last];
                    pad_record_entries[i].off_dur = (f32)pad_record_entries[i].ramp->off_table[last];
                } else {
                    pad_record_entries[i].on_dur = (f32)pad_record_entries[i].ramp->on_table[idx] * (1.0f - frac) + (f32)pad_record_entries[i].ramp->on_table[idx + 1] * frac;
                    pad_record_entries[i].off_dur = (f32)pad_record_entries[i].ramp->off_table[idx] * (1.0f - frac) + (f32)pad_record_entries[i].ramp->off_table[idx + 1] * frac;
                }
                pad_record_entries[i].ramp_elapsed += func_80002dd0();
            } else {
                pad_record_entries[i].motor_active = 0;
                pad_record_entries[i].sync_latch_id = -1;
                if (pad_type_entries[i].type_byte != 8 && pad_type_entries[i].type_byte != 4) {
                    if (pad_record_entries[i].pad_ready != 0) {
                        if (osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[i], i) == 0) {
                            osMotorStop(&pad_record_entries[i]);
                        } else {
                            pad_record_entries[i].pad_ready = 0;
                        }
                        pad_record_entries[i].motor_on = 0;
                    }
                } else if (pad_type_entries[i].type_byte == 8) {
                    goto no_pad;
                }
            }
        }
        if (pad_type_entries[i].type_byte != 8 && pad_type_entries[i].type_byte != 4) {
            if (pad_record_entries[i].pad_ready == 0 && pad_record_entries[i].probe_tried == 0) {
                pad_record_entries[i].pad_ready = (osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[i], i) == 0);
                if (pad_record_entries[i].pad_ready != 0) {
                    pad_record_entries[i].motor_on = 0;
                    pad_record_entries[i].phase_timer = 0.0f;
                }
                pad_record_entries[i].probe_tried = 1;
            }
            if (pad_record_entries[i].motor_active != 0 && pad_record_entries[i].pad_ready != 0) {
                if (pad_record_entries[i].phase_timer <= 0.0f) {
                    if (pad_record_entries[i].state_flags & 1) {
                        pad_record_entries[i].state_flags &= ~1;
                        if (pad_record_entries[i].motor_on != 0) {
                            goto do_sample;
                        }
                    }
                    if (pad_record_entries[i].motor_on == 0) {
                        if (func_80035908(&pad_record_entries[i]) == 0) {
                        do_sample:
                            pad_record_entries[i].motor_on = 1;
                            pad_record_entries[i].phase_timer = pad_record_entries[i].on_dur;
                        } else {
                            pad_record_entries[i].state_flags |= 2;
                        }
                    } else {
                        if (osMotorStop(&pad_record_entries[i]) == 0) {
                            pad_record_entries[i].motor_on = 0;
                            pad_record_entries[i].phase_timer = pad_record_entries[i].off_dur;
                        } else {
                            pad_record_entries[i].state_flags |= 2;
                        }
                    }
                }
                pad_record_entries[i].phase_timer -= func_80002dd0();
            }
        } else {
        no_pad:
            pad_record_entries[i].probe_tried = 0;
        }
    }
}
