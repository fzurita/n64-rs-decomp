#ifndef RS_IO_H
#define RS_IO_H

/* Heap, arena, asset/ROM I/O, controller, and save/EEPROM prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern char *Cheat_GetUnlockMessage(u8);
extern void Cheat_NoteUnlock(u8);
extern void Cheat_RestoreSessionFlags(void);
extern void Cheat_SaveSessionFlags(void);
extern void *Data_LoadResourceEx(void *, u32);
extern void Demo_NextIndex(void);
extern u8 Frontend_IsLowMemory(void);
extern u32 Input_GetMenuKeys(u8);
extern void Save_ResetLives(void);
extern void Save_ResetMission(void);
extern void *asset_load_file(void *);
extern void audio_options_apply(void);
extern void audio_options_reset_defaults(void);
extern u8 drive_dma_completion_release_cycle(s32);
extern void drive_dma_slot_request_then_remainder_pump(u32, void *, u32);
extern s32 drive_entry_kind_lookup(s32, void *);
extern u32 drive_entry_size_field_select(s32, char *);
extern u32 drive_entry_stored_size(s32, const char *);
extern s32 drive_handle_position_compute(s32);
extern s32 drive_handle_position_compute_forward_thunk(s32);
extern s32 drive_mount_cells_store(u8, void *);
extern s32 drive_mount_load(void *);
extern s32 drive_mount_release(s32);
extern void drive_reset_halt_stub(void);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern void eeprom_async_task_start(u8);
extern void eeprom_async_task_stop(void);
extern s32 eeprom_format_verify_cb(s32);
extern u8 eeprom_read_save_ctl(void);
extern u8 eeprom_save_magic_invalid(void);
extern void eeprom_write_save_ctl(void);
extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern void game_options_reset_defaults(void);
extern u8 get_drive_dma_busy_flag(void);
extern u32 get_dslot_dev_base_offset(void);
extern u8 get_pad_record_active_flag(u8);
extern s32 gsys_InitArena(void *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern u32 heap_largest_free_cell_size(void);
extern void heap_region_init_reserve_desc_blocks(u32, void *, void *, void *);
extern void heap_region_reinit_and_reserve_descs(u32, void *, void *, void *);
extern s32 heap_role_region_build_from_base_size(void *, s32);
extern void heap_tertiary_region_ptr_zero(void);
extern u8 overlay_dma_init(void);
extern s32 overlay_dma_load(void *);
extern void ovl_heap_region_disable(void);
extern void ovl_heap_region_enable(u8);
extern void pad_button_states_clear(u32, s32);
extern void pad_button_states_reset(void);
extern void pad_button_states_update(void);
extern void pad_controllers_reset_all(void);
extern void pad_gate_msgq_init(void);
extern u8 pad_is_connected(s32);
extern void pad_pak_eeprom_reset_all_channels(void);
extern s32 pad_press_record_author(u8, void *);
extern u32 pad_read_buttons(u8);
extern s32 pad_record_flags_clear_by_channel(s32);
extern s32 pad_records_pump(void);
extern u8 pak_workbuf_eeprom_format_verify(void *, void *);
extern u8 pak_workbuf_read_gated_dispatch(s32, s32, s32, void *, s32);
extern u8 pak_workbuf_write_gated_dispatch(s32, s32, s32, void *, void *, s32);
extern s8 save_active_slot_idx_get(void);
extern void save_factory_reset(void);
extern void save_game_ctx_init(void);
extern void save_highscore_reset_defaults(void);
extern void save_highscore_submit(u8);
extern void *save_highscores_get_ptr(void);
extern void save_medals_unpack(void *, void *);
extern void save_options_commit(void);
extern void save_options_load(void);
extern void save_slot_delete(u8);
extern void save_slot_load(u8);
extern void save_slot_new_game(char *, u8);
extern void *save_slot_save(u8);
extern u8 save_slots_valid_mask_get(void);
extern void save_system_init(void);
extern u8 save_unlock_flag_get(u8);
extern void save_unlock_flag_set(u8);
extern void secondary_task_bootstrap(void);
extern u8 spawn_boot_asset_tasks(s32, void *);
extern s32 src_item_ring_enqueue_batch(void *, s32, void *);
extern s32 sync_acquire_release_cycle(s32);

#endif /* RS_IO_H */
