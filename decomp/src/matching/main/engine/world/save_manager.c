/* Merged Pure-C TU: main/engine/world/save_manager (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0x00[0x10];
    s32 w;
    s32 h;
    s32 cx;
    s32 cy;
    f32 fov;
    f32 near;
    f32 far;
    u8 mtx[0x30];
} SaveInitCamera;
typedef struct {
    u8 lives[1];
    u8 rank[1];
    u8 pad02[10];
    u8 medals[19];
    u8 highestLevel;
    u8 resetFlag;
    u8 continueMode;
    u8 pad22[2];
    u8 ownerId;
} ProfileInfo;
typedef struct {
    u8 level;
    u8 pad01[3];
    u8 saveSlot;
    u8 pad05[2];
    char pilotName[1][4];
    u8 pad0B;
    u32 cheatFlags[1];
    u8 pad10[8];
    u32 progressWords[1];
} GameInfo;
typedef struct {
    char pilotName[4];
    u8 rank;
    u8 missionsCompleted;
    u8 pad06[6];
    u32 progressFlags;
    u8 highScoreId;
    u8 pad11[3];
} ProfileProgress;
typedef struct {
    u8 name0;
    u8 name1;
    u8 name2;
    s8 mission;
    s16 packedScore;
    u8 ownerId;
    u8 pad07;
} HighScoreEntry;
typedef struct {
    u8 pad00[0x14];
    ProfileProgress slots[3];
    u8 pad50;
    u8 currentSlot;
    HighScoreEntry highScores[16];
} SaveFile;

extern F5_PTR_CELL(void) g_data_drive;
extern u8 g_eeprom_needs_format;
extern u8 g_eeprom_async_busy;
extern u8 g_EepromSaveDisabled;
extern u8 g_FrontendActive;
extern u8 g_InFrontend;
extern u8 l3d_HideType32;
extern u8 g_MedalCutscene;
extern u8 g_GameInputLocked;
extern GameInfo g_GameInfo;
extern ProfileProgress g_SaveSlots[];
extern F5_PTR_CELL(u8) g_HighScoreDefaultNames[];

extern void mem_fill_byte_fast(void *, s32, s32);
extern void hal_MtxIdentity(void *);
extern s32 color_rgb_bytes_store(s8, s8, s8);
extern s32 pad_records_pump(void);
extern s32 dc0_retry_wait(void);
extern s32 ring_cursor_zeroer(void);
extern u8 dl_segment_begin(void *);
extern s32 dl_frame_seal(void);
extern s32 frame_post_seal_gc(void);
extern void save_game_ctx_init(void);
extern s32 drive_mount_load(void *);
extern void *asset_load_file(char *);
extern u8 pak_workbuf_eeprom_format_verify(void *, void *);
extern s32 eeprom_format_verify_cb(s32);
extern void heap_free(void *);
extern void save_factory_reset(void);
extern u8 eeprom_read_save_ctl(void);
extern u8 eeprom_save_magic_invalid(void);
extern s32 drive_mount_release(s32);
extern u8 pad_is_connected(s32);
extern void save_options_load(void);
extern void * name_table_entry_walk(void *, void *);
extern void c_memcpy(void *, void *, s32);
extern void save_medals_unpack(ProfileProgress *, u8 *);
extern void eeprom_write_save_ctl(void);

extern ProfileInfo g_GameState;
extern SaveFile g_SettingsBlock;

void save_system_init(void) {
    SaveInitCamera cam;
    u32 i;
    void *ptr;

    mem_fill_byte_fast(&cam, 0, sizeof(cam));
    cam.w = 320;
    cam.h = 224;
    cam.cx = 160;
    cam.cy = 112;
    cam.fov = 45.0f;
    cam.near = 0.5f;
    cam.far = 10.0f;
    hal_MtxIdentity(cam.mtx);
    color_rgb_bytes_store(0, 0, 0);

    for (i = 0; i < 36; i++) {
        pad_records_pump();
        dc0_retry_wait();
        ring_cursor_zeroer();
        dl_segment_begin(&cam);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    mem_fill_byte_fast(&g_SettingsBlock, 0, 0xB0);
    save_game_ctx_init();
    F5_PTR_SET(g_data_drive, void, F5_PTR(void, drive_mount_load("data")));
    g_eeprom_needs_format = 0;
    g_eeprom_async_busy = 0;
    ptr = asset_load_file("gamesave");
    if (!pak_workbuf_eeprom_format_verify(ptr, eeprom_format_verify_cb)) {
        g_EepromSaveDisabled = 1;
    }
    heap_free(ptr);
    if (g_eeprom_needs_format == 1) {
    clear_save:
        save_factory_reset();
        g_eeprom_needs_format = 0;
    } else if (!eeprom_read_save_ctl() || eeprom_save_magic_invalid()) {
        goto clear_save;
    }
    drive_mount_release(F5_PTR_ADDR(F5_PTR_GET(g_data_drive, void)));
    g_FrontendActive = 0;
    g_InFrontend = 0;
    l3d_HideType32 = 0;
    g_MedalCutscene = 0;
    g_GameState.resetFlag = 1;
    g_GameState.continueMode = 0;

    for (i = 0; i < 12; i++) {
        pad_records_pump();
        dc0_retry_wait();
        ring_cursor_zeroer();
        dl_segment_begin(&cam);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    g_GameInputLocked = !pad_is_connected(0);
    save_options_load();
}

void save_slot_load(u8 slot) {
    u8 medals[0x14];
    ProfileProgress *p;
    u8 i;
    u32 j;

    for (i = 0; i < 1; i++) {
        g_GameState.lives[i] = 3;
    }

    p = &g_SaveSlots[slot];
    for (j = 0; j < 1; j++) {
        g_GameState.rank[j] = p->rank;
        name_table_entry_walk(g_GameInfo.pilotName[j], p->pilotName);
        g_GameInfo.cheatFlags[j] = (g_GameInfo.cheatFlags[j] & ~0x7FFE00U) | (p->progressFlags & 0x7FFE00U);
    }

    g_GameState.highestLevel = p->missionsCompleted;
    g_GameInfo.level = p->missionsCompleted;
    g_GameState.ownerId = p->highScoreId;
    g_GameInfo.saveSlot = slot;
    save_medals_unpack(p, medals);
    c_memcpy(g_GameState.medals, medals, 19);
    g_GameState.continueMode = 1;
    if (g_GameInfo.progressWords[0] & 0x01000000U) {
        g_GameInfo.cheatFlags[0] |= 0x0001FE00U;
    }
    if (g_SettingsBlock.currentSlot != slot) {
        g_SettingsBlock.currentSlot = slot;
        eeprom_write_save_ctl();
    }
}

void save_highscore_reset_defaults(void) {
    s8 i;
    for (i = 0; i < 10; i++) {
        g_SettingsBlock.highScores[i].name0 = F5_PTR_GET(g_HighScoreDefaultNames[i], u8)[0];
        g_SettingsBlock.highScores[i].name1 = F5_PTR_GET(g_HighScoreDefaultNames[i], u8)[1];
        g_SettingsBlock.highScores[i].name2 = F5_PTR_GET(g_HighScoreDefaultNames[i], u8)[2];
        g_SettingsBlock.highScores[i].packedScore = 9 - i;
        g_SettingsBlock.highScores[i].mission = 9 - i;
    }
}
