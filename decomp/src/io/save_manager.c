/* Merged Pure-C TU: io/save_manager (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_libc.h"
#include "rs_math_api.h"
#include "rs_io.h"
#include "rs_globals.h"
#include "rs_gfx.h"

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
    char pilotName[4];
    u8 rank;
    u8 missionsCompleted;
    u8 pad06[6];
    u32 progressFlags;
    u8 highScoreId;
} ProfileProgress;
typedef struct {
    u8 name0;
    u8 name1;
    u8 name2;
    s8 mission;
    s16 packedScore;
    u8 ownerId;
} HighScoreEntry;
typedef struct {
    u8 pad00[0x14];
    ProfileProgress slots[3];
    u8 pad50;
    u8 currentSlot;
    HighScoreEntry highScores[16];
} SaveFile;

extern F5_PTR_CELL(void) g_data_drive;
extern ProfileProgress g_SaveSlots[];
extern F5_PTR_CELL(u8) g_HighScoreDefaultNames[];

extern ProfileInfo g_GameState;
extern SaveFile g_SettingsBlock;

void save_system_init(void) {
    HalView cam;
    u32 i;
    void *ptr;

    mem_fill_byte_fast(&cam, 0, sizeof(cam));
    cam.width = 320;
    cam.height = 224;
    cam.centerX = 160;
    cam.centerY = 112;
    cam.fovDeg = 45.0f;
    cam.zNear = 0.5f;
    cam.zFar = 10.0f;
    hal_MtxIdentity(cam.matrix);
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
        name_table_entry_walk(((GameInfo *)((u32 *)&g_GameInfo + j))->pilotName, p->pilotName);
        ((GameInfo *)((u32 *)&g_GameInfo + j))->cheatFlags =
            ((u32)((GameInfo *)((u32 *)&g_GameInfo + j))->cheatFlags & ~0x7FFE00U) | (p->progressFlags & 0x7FFE00U);
    }

    g_GameState.highestLevel = p->missionsCompleted;
    g_GameInfo.level = p->missionsCompleted;
    g_GameState.ownerId = p->highScoreId;
    g_GameInfo.saveSlot = slot;
    save_medals_unpack(p, medals);
    c_memcpy(g_GameState.medals, medals, 19);
    g_GameState.continueMode = 1;
    if ((u32)g_GameInfo.progressFlags[0] & 0x01000000U) {
        g_GameInfo.cheatFlags |= 0x0001FE00U;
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
