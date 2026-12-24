#include "f5_main_types.h"
#include "f5_main_ext_types.h"

/* --- member 0 (head): pad_motor_ramp_tick_all_channels --- */
/* improved: dw 75 -> 101 (dist 0.349% -> 9.864%, penalty 23717 -> 21272, branch=0, 32/42 BBs MATCH, rodata=MATCH) | 9.864% (21272 penalty) | gcc295_fpfix_o2_r4k_cop1_gas0 | rodata=0x40044cc0:4 */


extern PadRecord pad_record_entries[4];

extern PadType pad_type_entries[4];

extern u8 pad_motor_ramp_tick_all_channels_msgq[];

extern f32 vi_time_ratio_sample(void);

extern s32 osMotorInit();

extern s32 osMotorStop();

extern s32 osMotorStart(PadRecord *);

extern volatile u8 pad_gate_open_flag;

extern volatile s32 pad_press_record_author_msgq;

extern volatile s32 g_pad_motor_seq_id_counter;

extern s32 osRecvMesg();

extern s32 osSendMesg();

extern s32 event_gate_msgq_buf_first;

extern s32 g_pad_connected_bitmask;

extern s32 g_pad_eeprom_probe_result;

extern s32 event_gate_msgq;

extern s32 event_gate_msgq_buf_second;

extern volatile u8 event_service_thread_running_flag;

extern JoybusPadReply joybus_pad_reply_records[4];

extern void osCreateMesgQueue();

extern void osSetEventMesg(s32, void *, s32);

extern void osContInit(void *, void *, void *);

extern s32 osEepromProbe(void *);

extern void osYieldThread();

extern void osContStartQuery(void *);

extern void osContGetQuery(void *);

extern void osContStartReadData(void *);

extern void osContGetReadData(void *);

extern void post_to_event_service_queue_if_active();

extern s32 audio_callback_slot_claim(s32 val);

extern void osCreateThread(void *t, s32 id, void *entry, void *arg, void *sp, s32 p);

extern void osStartThread();

extern volatile s32 event_gate_thread;

extern u32 drive_mount_base_w;

extern volatile u8 event_service_stop_requested_flag;

extern void osStopThread();

extern volatile s32 pad_gate_msgq_msgq_buf;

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

void pad_motor_ramp_tick_all_channels(void);

s32 sync_acquire_release_cycle(s32 sync_id);

void pad_pak_eeprom_reset_all_channels(void);

void pad_controllers_reset_all(void);

void event_gate_service_daemon(void);

void pad_records_zero_and_event_service_spawn(void);

s32 pad_records_pump(void);

s32 drive_mount_cells_store(u8 mode, u32 mount_base);

u8 get_pad_record_active_flag(u8 pad_idx);

s32 pad_record_flags_clear_by_channel(s32 channel_idx);

s32 set_pad_gate_flag_and_release_active_pad_records(u8 gate_closed);

void post_to_event_service_queue_if_active(void);

void event_gate_idle_stop_thread(void);

void event_gate_reset_start_thread(void);

void pad_gate_msgq_init(void);



/* --- member 1: pad_press_record_author --- */


s32 pad_press_record_author(u8 pad_idx, s32 ramp_ptr) {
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
