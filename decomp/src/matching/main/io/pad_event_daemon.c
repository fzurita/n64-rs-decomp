/* Merged Pure-C TU: main/io/pad_event_daemon (16 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_main_types.h"
#include "f5_main_ext_types.h"

typedef struct {
    u16 duration;
    u16 count;
    u16 *on_table;
    u16 *off_table;
} PadRamp_u0;
typedef struct {
    u8 pfs[0x68];
    u8 pad_ready;
    u8 probe_tried;
    u8 motor_on;
    u8 motor_active;
    u8 state_flags;
    u8 pad6D[3];
    PadRamp_u0 *ramp;
    f32 phase_timer;
    f32 on_dur;
    f32 off_dur;
    f32 ramp_elapsed;
    s32 sync_latch_id;
} PadRecord_u0;
typedef struct {
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadType_u0;
typedef struct {
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadStatusEntry;
typedef struct {
    u16 hdr_word;
    u8 hdr_byte;
    u8 flag_byte;
    s8 pad_rec_type;
    u8 reserved;
} PadReplyRecord;
typedef struct {
    u8 pad0[0x6B];
    u8 motor_active;
    u8 state_flags;
    u8 pad6D[0x17];
    s32 sync_latch_id;
} PadRecord_u2;
typedef struct {
    u8 pad0[0x68];
    u8 pad_ready;
    u8 pad69;
    u8 motor_on;
    u8 motor_active;
    u8 state_flags;
    u8 pad6D[0x17];
    s32 sync_latch_id;
} PadRecord_u4;
typedef struct {
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadType_u4;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
} PadStatus;
typedef struct {
    u8 pad0[0x68];
    u8 f68;
    u8 f69;
    u8 pad6a;
    u8 f6b;
    u8 pad6c[0x1C];
} PadRec;
typedef struct {
    u16 hdr_word;
    u8 hdr_byte;
    u8 flag_byte;
    s8 pad_rec_type;
    u8 pad5;
} PadReplyRecord_u7;

extern volatile u8 pad_gate_open_flag;
extern volatile s32 pad_press_record_author_msgq;
extern volatile s32 g_pad_motor_seq_id_counter;
extern s32 event_gate_msgq_buf_first;
extern s32 g_pad_connected_bitmask;
extern s32 g_pad_eeprom_probe_result;
extern s32 event_gate_msgq;
extern s32 event_gate_msgq_buf_second;
extern volatile u8 event_service_thread_running_flag;
extern volatile s32 event_gate_thread;
extern u32 drive_mount_base_w;
extern volatile u8 event_service_stop_requested_flag;
extern volatile s32 pad_gate_msgq_msgq_buf;
extern u8 g_pad_event_stop_requested;

extern f32 vi_time_ratio_sample(void);
extern s32 ftoi_trunc(f32);
extern s32 motor_rumble_start(PadRecord_u0 *);
extern s32 osMotorStart(PadRecord *);
extern void osContInit(void *, void *, void *);
extern s32 osEepromProbe(void *);
extern void osYieldThread();
void post_to_event_service_queue_if_active(void);
extern void osStopThread();
void pad_motor_ramp_tick_all_channels(void);
void pad_controllers_reset_all(void);
void event_gate_service_daemon(void);
s32 pad_records_pump(void);
extern void audio_callback_slot_claim(void *);
void post_to_event_service_queue_if_active(void);

void pad_motor_ramp_tick_all_channels(void) {
    extern s32 osMotorInit(void *, PadRecord_u0 *, s32);
    extern s32 osMotorStop(PadRecord_u0 *);
    extern PadRecord_u0 pad_record_entries[4];
    extern u8 pad_motor_ramp_tick_all_channels_msgq[];
    extern PadType_u0 pad_type_entries[4];

    s32 i;
    for (i = 0; i < 4; i++) {
        if (pad_record_entries[i].motor_active != 0) {
            PadRamp_u0 *ramp = pad_record_entries[i].ramp;
            if (pad_record_entries[i].ramp_elapsed < (f32)ramp->duration && !(pad_record_entries[i].state_flags & 2)) {
                f32 pos = (pad_record_entries[i].ramp_elapsed / (f32)ramp->duration) * (f32)ramp->count;
                s32 idx = ftoi_trunc(pos);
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
                pad_record_entries[i].ramp_elapsed += vi_time_ratio_sample();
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
                        if (motor_rumble_start(&pad_record_entries[i]) == 0) {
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
                pad_record_entries[i].phase_timer -= vi_time_ratio_sample();
            }
        } else {
        no_pad:
            pad_record_entries[i].probe_tried = 0;
        }
    }
}

s32 pad_press_record_author(u8 pad_idx, s32 ramp_ptr) {
    extern PadRecord pad_record_entries[4];
    extern s32 osRecvMesg();
    extern s32 osSendMesg();

    if (pad_gate_open_flag == 0) {
        osRecvMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 1);
        pad_record_entries[pad_idx].motor_active = 1;
        pad_record_entries[pad_idx].state_flags = 1;
        pad_record_entries[pad_idx].ramp = (u32)(ramp_ptr);
        pad_record_entries[pad_idx].phase_timer = 0;
        pad_record_entries[pad_idx].ramp_elapsed = 0;
        pad_record_entries[pad_idx].sync_latch_id = (*(s32 *)(&g_pad_motor_seq_id_counter))++;
        if ((*(s32 *)(&g_pad_motor_seq_id_counter)) == -1) {
            g_pad_motor_seq_id_counter = 0;
        }
        osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
        return pad_record_entries[pad_idx].sync_latch_id;
    }
    return -1;
}

s32 sync_acquire_release_cycle(s32 sync_id) {
    extern void osRecvMesg(void *, void *, s32);
    extern void osSendMesg(void *, void *, s32);
    extern PadRecord_u2 pad_record_entries[4];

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

void pad_pak_eeprom_reset_all_channels(void) {
    extern PadRecord pad_record_entries[4];
    extern PadType pad_type_entries[4];
    extern u8 pad_motor_ramp_tick_all_channels_msgq[];
    extern s32 osMotorInit();
    extern s32 osMotorStop();

    s32 channel_idx;

    pad_gate_open_flag = 1;
    for (channel_idx = 0; channel_idx < 4; channel_idx++) {
        u8 pad_type;
        pad_record_entries[channel_idx].motor_active = 0;
        pad_record_entries[channel_idx].sync_latch_id = -1;
        pad_type = pad_type_entries[channel_idx].type_byte;
        if (pad_type != 8 && pad_type != 4) {
            if (pad_record_entries[channel_idx].pad_ready != 0) {
                osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[channel_idx], channel_idx);
                osMotorStop(&pad_record_entries[channel_idx]);
            }
        }
    }
}

void pad_controllers_reset_all(void) {
    extern s32 osMotorInit(void *, void *, s32);
    extern void osRecvMesg(void *, void *, s32);
    extern void osSendMesg(void *, void *, s32);
    extern void osMotorStop(void *);
    extern PadRecord_u4 pad_record_entries[4];
    extern s32 pad_motor_ramp_tick_all_channels_msgq;
    extern PadType_u4 pad_type_entries[4];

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

void event_gate_service_daemon(void) {
    extern s32 osContStartQuery();
    extern void osContGetQuery();
    extern s32 osContStartReadData();
    extern s32 osContGetReadData();
    extern s32 osCreateMesgQueue();
    extern s32 osRecvMesg();
    extern s32 osSendMesg();
    extern void osSetEventMesg();
    extern s32 joybus_pad_reply_records;
    extern s32 pad_motor_ramp_tick_all_channels_msgq;
    extern s32 pad_type_entries;

    osCreateMesgQueue(&pad_motor_ramp_tick_all_channels_msgq, &event_gate_msgq_buf_first, 1);
    osSetEventMesg(5, &pad_motor_ramp_tick_all_channels_msgq, 0);
    osContInit(&pad_motor_ramp_tick_all_channels_msgq, &g_pad_connected_bitmask, &pad_type_entries);
    osCreateMesgQueue(&event_gate_msgq, &event_gate_msgq_buf_second, 1);
    while (1) {
        osRecvMesg(&event_gate_msgq, 0, 1);
        osYieldThread();
        osRecvMesg(&pad_press_record_author_msgq, 0, 1);
        event_service_thread_running_flag = 1;
        osContStartQuery(&pad_motor_ramp_tick_all_channels_msgq);
        osRecvMesg(&pad_motor_ramp_tick_all_channels_msgq, 0, 1);
        osYieldThread();
        osContGetQuery(&pad_type_entries);
        osContStartReadData(&pad_motor_ramp_tick_all_channels_msgq);
        osRecvMesg(&pad_motor_ramp_tick_all_channels_msgq, 0, 1);
        osYieldThread();
        osContGetReadData(&joybus_pad_reply_records);
        pad_motor_ramp_tick_all_channels();
        event_service_thread_running_flag = 0;
        osSendMesg(&pad_press_record_author_msgq, 0, 0);
    }
}

void pad_records_zero_and_event_service_spawn(void) {
    extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
    extern void osStartThread(void *);
    extern PadStatus joybus_pad_reply_records[4];
    extern PadRec pad_record_entries[4];

    s32 i;
    for (i = 0; i < 4; i++) {
        joybus_pad_reply_records[i].f4 = 8;
        pad_record_entries[i].f69 = 0;
        pad_record_entries[i].f68 = 0;
        pad_record_entries[i].f6b = 0;
    }
    event_service_thread_running_flag = 0;
    osCreateThread(&event_gate_thread, 0, event_gate_service_daemon, NULL, pad_record_entries, 0x76);
    osStartThread(&event_gate_thread);
    audio_callback_slot_claim(post_to_event_service_queue_if_active);
}

s32 pad_records_pump(void) {
    extern void osRecvMesg(void *, void *, s32);
    extern void osSendMesg(void *, void *, s32);
    extern PadReplyRecord_u7 joybus_pad_reply_records[4];
    extern PadStatusEntry pad_type_entries[4];

    s32 i;
    if (drive_mount_base_w != 0) {
        osRecvMesg(&pad_press_record_author_msgq, NULL, 1);
        for (i = 0; i < 4; i++) {
            u8 stat_type = pad_type_entries[i].type_byte;
            if (((stat_type != 8) && (stat_type != 4)) && (pad_type_entries[i].device_type & 1)) {
                u8 rec_type = joybus_pad_reply_records[i].pad_rec_type;
                if ((rec_type != 8) && (rec_type != 4)) {
                    PadReplyRecord_u7 *dst_hdr_rec = &((PadReplyRecord_u7 *)drive_mount_base_w)[i];
                    PadReplyRecord_u7 *dst_flag_rec;
                    PadReplyRecord_u7 *dst_state_rec;
                    dst_hdr_rec->hdr_word = joybus_pad_reply_records[i].hdr_word;
                    dst_hdr_rec->hdr_byte = joybus_pad_reply_records[i].hdr_byte;
                    dst_flag_rec = &((PadReplyRecord_u7 *)drive_mount_base_w)[i];
                    dst_flag_rec->flag_byte = joybus_pad_reply_records[i].flag_byte;
                    dst_state_rec = &((PadReplyRecord_u7 *)drive_mount_base_w)[i];
                    dst_state_rec->pad_rec_type = 1;
                    continue;
                }
            }
            {
                PadReplyRecord_u7 *dst_clear_rec = &((PadReplyRecord_u7 *)drive_mount_base_w)[i];
                dst_clear_rec->pad_rec_type = 0;
            }
        }
        osSendMesg(&pad_press_record_author_msgq, NULL, 0);
    }
    return 1;
}

s32 drive_mount_cells_store(u8 mode, u32 mount_base) {
    s32 i;
    if (mode == 1) {
        drive_mount_base_w = mount_base;
        for (i = 0; i < 4; i++) {
            PadReplyRecord *rec = &((PadReplyRecord *)drive_mount_base_w)[i];
            rec->pad_rec_type = 0;
        }
        return 1;
    }
    return 0;
}

u8 get_pad_record_active_flag(u8 pad_idx) {
    extern PadRecord pad_record_entries[4];

    if (pad_idx >= 4) {
        return 0;
    }
    {
        PadRecord *tbl = pad_record_entries;
        return tbl[pad_idx].motor_active;
    }
}

s32 pad_record_flags_clear_by_channel(s32 channel_idx) {
    extern PadRecord pad_record_entries[4];

    u32 ch = channel_idx & 0xFF;
    PadRecord *tbl;
    PadRecord *rec;

    if (ch >= 4U) {
        return 0;
    }
    tbl = pad_record_entries;
    rec = &tbl[ch];
    if (rec->probe_tried != 0) {
        rec->probe_tried = 0U;
        rec->pad_ready = 0;
    }
    return 1;
}

s32 set_pad_gate_flag_and_release_active_pad_records(u8 gate_closed) {
    extern PadRecord pad_record_entries[4];

    if (pad_gate_open_flag == 0) {
        if (gate_closed != 0) {
            s32 i;
            for (i = 0; i < 4; i++) {
                if (pad_record_entries[i].motor_active != 0) {
                    sync_acquire_release_cycle(pad_record_entries[i].sync_latch_id);
                }
            }
        }
    }
    pad_gate_open_flag = gate_closed;
    return 1;
}

void post_to_event_service_queue_if_active(void) {
    extern s32 osSendMesg();

    if (g_pad_event_stop_requested == 0) {
        osSendMesg(&event_gate_msgq, 0, 0);
    }
}

void event_gate_idle_stop_thread(void)

{
  while (event_service_thread_running_flag != 0) {
    osYieldThread();
  }
  event_service_stop_requested_flag = 1;
  osStopThread(((s32)&event_gate_thread));
  return;
}

void event_gate_reset_start_thread(void) {
    extern void osStartThread();

    event_service_stop_requested_flag = 0;
    osStartThread(&event_gate_thread);
}

void pad_gate_msgq_init(void)

{
    extern s32 osSendMesg();
    extern void osCreateMesgQueue();

  event_service_stop_requested_flag = 0;
  drive_mount_base_w = 0;
  g_pad_motor_seq_id_counter = 0;
  pad_gate_open_flag = 0;
  osCreateMesgQueue(((s32)&pad_press_record_author_msgq),((s32)&pad_gate_msgq_msgq_buf),1);
  osSendMesg(((s32)&pad_press_record_author_msgq),0,0);
  pad_records_zero_and_event_service_spawn();
  return;
}
