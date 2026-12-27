/* Merged Pure-C TU: ovl1/frontend/main_frontend (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum FrontendState {
    FE_STATE_HANGAR           = 0,
    FE_STATE_LEVEL_SELECT     = 1,
    FE_STATE_TITLE            = 2,
    FE_STATE_DEBRIEF          = 3,
    FE_STATE_DEBUG_DIFFICULTY = 4,
    FE_STATE_DEBUG_CONTROLLER = 5,
    FE_STATE_CHAPTER_INTRO    = 6,
    FE_STATE_DEBUG_CUTSCENE   = 7,
    FE_STATE_CREDITS          = 8,
    FE_STATE_LEGAL            = 9,
    FE_STATE_JUKEBOX          = 10
} FrontendState;

typedef enum FrontendDebugMode {
    FE_DBG_LEVEL      = 1,
    FE_DBG_CRAFT      = 2,
    FE_DBG_DIFFICULTY = 3,
    FE_DBG_CONTROLLER = 4,
    FE_DBG_CUTSCENE   = 5
} FrontendDebugMode;

typedef struct {
    u16 width;
    u16 height;
    u16 borderTop;
    u16 borderBottom;
    u8 soundVoices;
    u8 soundSfxVoices;
    u8 soundChannels;
    u8 pad0B;
    u16 soundFreq;
    u16 soundFlags;
    u16 dlPoolBKb;
    u16 dlPoolAKb;
    u16 dlPoolCKb;
    u16 renderFlags;
    u8 videoMode;
    u8 pad19;
} ScreenMode;
typedef struct {
    u8 pad0[0x10];
    u16 videoFlags;
    u16 screenWidth;
    u16 screenHeight;
    u16 colorDepth;
    u8 videoMode;
    u8 interlaced;
    u8 pad1A[2];
    s32 soundFreq;
    u8 soundVoices;
    u8 soundSfxVoices;
    u8 soundChannels;
    u8 pad23;
    u16 soundFlags;
    u8 pad26[6];
    s32 halHeader;
    s32 dlPoolA;
    s32 dlPoolC;
    s32 dlPoolB;
    s16 vtxCapA;
    s16 vtxCapB;
    u16 borderTop;
    u16 borderBottom;
    s32 renderFlags;
    u8 pad48[8];
} AppDesc;
typedef struct {
    u8 level;
    u8 craft;
    u8 difficulty;
    u8 weapon;
    u8 pad04;
    u8 ctrlStyle;
    u8 pad06[6];
    union {
        struct {
            s32 cheatFlags;
            u32 flags10;
            u8 demoIdx;
            u8 pad15[3];
            u32 flags18;
            u8 pad1C[7];
            u8 lowMem;
            u8 titleReturn;
            u8 pad25[8];
            u8 cutsceneType;
        } s;
        s32 flags[32];
    } u;
} GameInfo;
typedef struct {
    u8 pad0[0x1F];
    u8 highestCompleted;
    u8 titleReturnFlag;
    u8 pad21;
    u8 selectLevelFlagA;
    u8 selectLevelFlagB;
} GameState;
typedef union {
    s32 word;
    struct {
#ifdef PC_PORT
        /* N64 is big-endian so the low byte of s32 word sits at +3; on
         * little-endian PC_PORT swap field order so defaultCraft reads byte 0. */
        u8 defaultCraft;
        u8 pad0[3];
#else
        u8 pad0[3];
        u8 defaultCraft;
#endif
    } s;
} LevelInfo;
typedef struct {
    u8 pad0[0x1C];
    f32 refreshPeriod;
    f32 frameTime;
    u8 pad24[4];
} FrameInfo;
typedef struct {
    s32 pad[3];
    s32 flags[32];
} GameInfoFlags;

extern AppDesc g_default_display_cfg;
extern ScreenMode g_FrontendScreenModes[];
extern u8 g_FrontendDemoLevelTable[];
extern u16 g_FrontendState;
extern AppDesc g_SavedAppDescriptor;
extern u8 g_FrontendActive;
extern s32 g_MissionStats;
extern s32 g_data_drive;
extern u8 g_HighestLevel;
extern u8 g_FrontendDebugMenuView[];
extern u8 g_FrontendDebugMenuViewMtx[];
extern u8 g_FrontendUnlocked;
extern s32 g_RenderFrameCount;

extern s32 level_load_core_dispatch(void *, void *, void *);
extern s32 drive_mount_load(void *);
extern u8 drive_mount_release(s32);
extern void present_barrier_and_frame_record_drain(void);
extern void c_memcpy(void *, void *, s32);
extern void ovl_heap_region_enable(u8);
extern void ovl_heap_region_disable(void);
extern s32 TextRes_LoadGame(void *);
extern void string_table_free(void);
extern void sound_bank_init(void);
extern void sound_bank_shutdown(void);
extern void eeprom_async_task_start(u8);
extern void eeprom_async_task_stop(void);
extern void pad_button_states_reset(void);
extern void sndSilence(void);
extern u8 sndIsIdle(void);
extern void Fade_Init(void);
extern void ui_hangar_viewer_run(u8, u8);
extern void Title_MainRun(u8, u8);
extern void Title_Run(u8, void *, u8, u8);
extern void ui_credits_run(u8);
extern void ui_legal_screen_run(u8);
extern void ui_jukebox_run(u8);
extern void Bridge_Init(s32, u32, u32);
extern u32 Bridge_Run(void);
extern void Bridge_Shutdown(void);
extern s32 pad_records_pump(void);
extern s32 Rand_Next(void);
extern s32 ring_cursor_zeroer(void);
extern s32 dl_frame_seal(void);
extern s32 frame_post_seal_gc(void);
extern u8 dl_segment_begin(void *);
extern s32 dc0_retry_wait(void);
extern void hal_MtxIdentity(void *);
extern char *string_table_get(u32);
extern void pad_button_states_update(void);
extern u32 Input_GetMenuKeys(s32);
extern s32 sprintf(char *, char *, ...);
extern s32 sample_frame_time_ratios(FrameInfo *);
extern f32 float_fmod_wrap(f32, f32);
extern u8 save_unlock_flag_get(s32);
extern void Hangar_Init(u8, u8, u32, u8);
extern u32 Hangar_Run(u8);
extern void Hangar_Shutdown(void);
u8 Frontend_SelectLevel(u8 *info, s32 slot);
u32 Frontend_DebugMenu(u8 mode, void *unused1);
s32 Frontend_ReturnZero(s32 unused0);
s32 Craft_GetSecondaryWeapon(u8 level, u8 craft, u8 playerIdx);
u8 Frontend_SelectCraft(u8 *info, s32 slot, s32 level);
u8 Frontend_LevelToChapter(u8 level);

extern GameState g_GameState;
extern LevelInfo g_LevelParams[];
extern GameInfo g_GameInfo;

void Frontend_Run(GameInfo *info, u8 state, s32 subState) {
    g_FrontendState = state;
    g_FrontendActive = 1;
    c_memcpy(&g_SavedAppDescriptor, &g_default_display_cfg, 0x50);
    pad_button_states_reset();
    do {
        sndSilence();
        while (!sndIsIdle()) {
        }
        g_default_display_cfg.screenWidth = g_FrontendScreenModes[g_FrontendState].width;
        g_default_display_cfg.screenHeight = g_FrontendScreenModes[g_FrontendState].height;
        g_default_display_cfg.colorDepth = 0x10;
        g_default_display_cfg.borderTop = g_FrontendScreenModes[g_FrontendState].borderTop;
        g_default_display_cfg.borderBottom = g_FrontendScreenModes[g_FrontendState].borderBottom;
        g_default_display_cfg.dlPoolB = g_FrontendScreenModes[g_FrontendState].dlPoolBKb << 10;
        g_default_display_cfg.dlPoolA = g_FrontendScreenModes[g_FrontendState].dlPoolAKb << 10;
        { u16 dlPoolCKb = g_FrontendScreenModes[g_FrontendState].dlPoolCKb;
        g_default_display_cfg.dlPoolC = dlPoolCKb << 10;
        g_default_display_cfg.renderFlags = g_FrontendScreenModes[g_FrontendState].renderFlags;
        g_default_display_cfg.soundVoices = g_FrontendScreenModes[g_FrontendState].soundVoices;
        g_default_display_cfg.soundSfxVoices = g_FrontendScreenModes[g_FrontendState].soundSfxVoices;
        g_default_display_cfg.soundChannels = g_FrontendScreenModes[g_FrontendState].soundChannels;
        g_default_display_cfg.soundFreq = g_FrontendScreenModes[g_FrontendState].soundFreq;
        g_default_display_cfg.videoMode = g_FrontendScreenModes[g_FrontendState].videoMode;
        g_default_display_cfg.soundFlags = g_FrontendScreenModes[g_FrontendState].soundFlags;
        g_default_display_cfg.vtxCapA = 0x400;
        g_default_display_cfg.vtxCapB = 0x200;
        g_default_display_cfg.interlaced = 0;
        if (info->u.s.lowMem == 1) {
            g_default_display_cfg.dlPoolC = dlPoolCKb << 11;
        } }
        level_load_core_dispatch(&g_default_display_cfg.videoFlags, &g_default_display_cfg.halHeader, &g_default_display_cfg.soundFreq);
        ovl_heap_region_enable(1);
        g_data_drive = drive_mount_load("data");
        sound_bank_init();
        TextRes_LoadGame("front_TXT");
        eeprom_async_task_start(6);
        Fade_Init();
        switch (g_FrontendState) {
        case FE_STATE_HANGAR:
            if (!Frontend_SelectCraft(info, 0, info->level)) {
                g_FrontendState = 1;
            } else {
            check_chapter:
                if (Frontend_LevelToChapter(info->level) != 0xFF) {
                    g_FrontendState = 6;
                } else {
                    g_FrontendState = 0xB;
                }
            }
            break;
        case FE_STATE_LEVEL_SELECT:
            if (!Frontend_SelectLevel(info, 0)) {
                g_FrontendState = 2;
            } else if (info->level == 0x10) {
                g_GameInfo.craft = 7;
                goto check_chapter;
            } else {
                g_FrontendState = 0;
            }
            break;
        case FE_STATE_DEBUG_DIFFICULTY:
            info->difficulty = Frontend_DebugMenu(3, "CHOOSE DIFFICULTY:");
            g_FrontendState = 5;
            break;
        case FE_STATE_DEBUG_CONTROLLER:
            info->ctrlStyle = Frontend_DebugMenu(4, "CHOOSE CONTROLLER STYLE:");
            g_FrontendState = 0;
            break;
        case FE_STATE_TITLE:
            Title_MainRun(0, subState);
            g_GameInfo.u.s.titleReturn = 0;
            if (subState == 0xB) {
                g_FrontendState = 0xC;
            } else if (g_GameInfo.u.s.flags10 & 0x20) {
                g_GameInfo.level = g_FrontendDemoLevelTable[g_GameInfo.u.s.demoIdx];
                g_GameInfo.craft = g_LevelParams[g_GameInfo.level].s.defaultCraft;
                g_GameInfo.difficulty = 0;
                g_GameState.titleReturnFlag = 0;
                g_FrontendState = 0xC;
            } else if (g_GameInfo.u.s.flags10 & 0x200) {
                g_GameInfo.u.s.flags10 &= ~0x200;
                g_GameState.titleReturnFlag = 0;
                g_FrontendState = 0xA;
            } else if (g_GameInfo.u.s.flags18 & 0x200000) {
                g_GameState.titleReturnFlag = 0;
                g_FrontendState = 8;
            } else if (g_GameInfo.u.s.flags18 & 0x02000000) {
                g_GameState.titleReturnFlag = 0;
                g_FrontendState = 0xC;
            } else {
                g_GameState.selectLevelFlagA = 0;
                g_GameState.titleReturnFlag = 0;
                g_GameState.selectLevelFlagB = 0;
                g_FrontendState = 1;
            }
            subState = 0;
            break;
        case FE_STATE_CHAPTER_INTRO:
            ui_hangar_viewer_run(0, Frontend_LevelToChapter(info->level));
            g_FrontendState = 0xB;
            break;
        case FE_STATE_DEBRIEF:
            Title_Run(0, &g_MissionStats, info->level, subState);
            g_FrontendState = 0xC;
            break;
        case FE_STATE_CREDITS:
            ui_credits_run(0);
            g_FrontendState = 0xC;
            if (g_GameInfo.u.s.flags18 & 0x200000) {
                g_GameInfo.u.s.flags18 &= ~0x200000;
                g_FrontendState = 2;
            }
            break;
        case FE_STATE_LEGAL:
            ui_legal_screen_run(0);
            g_FrontendState = 0xC;
            break;
        case FE_STATE_DEBUG_CUTSCENE:
            info->u.s.cutsceneType = Frontend_DebugMenu(5, "CHOOSE CUTSCENE TYPE:");
            g_FrontendState = 0xB;
            break;
        case FE_STATE_JUKEBOX:
            ui_jukebox_run(0);
            g_FrontendState = 2;
            g_GameInfo.u.s.flags18 &= ~0x20;
            if (g_GameInfo.u.s.flags10 & 0x400) {
                g_FrontendState = 0xC;
            }
            break;
        }
        present_barrier_and_frame_record_drain();
        sound_bank_shutdown();
        string_table_free();
        drive_mount_release(g_data_drive);
        eeprom_async_task_stop();
        ovl_heap_region_disable();
    } while ((g_FrontendState != 0xB) && (g_FrontendState != 0xC));
    info->weapon = Craft_GetSecondaryWeapon(info->level, info->craft, 0);
    c_memcpy(&g_default_display_cfg, &g_SavedAppDescriptor, 0x50);
    g_FrontendActive = 0;
}

u8 Frontend_SelectLevel(u8 *info, s32 slot) {
    u32 res;
    u32 maxLv;
    u32 startLv;

    maxLv = g_HighestLevel;
    if (maxLv >= 16) {
        maxLv = 15;
    }
    if (g_GameInfo.u.s.flags18 & 1) {
        maxLv = 15;
    }
    if ((g_GameInfo.u.s.cheatFlags & 0x100000) || (g_GameInfo.u.s.flags18 & 0x04000000)) {
        maxLv = 16;
    }
    if ((g_GameInfo.u.s.cheatFlags & 0x200000) || (g_GameInfo.u.s.flags18 & 0x08000000)) {
        maxLv = 17;
    }
    if ((g_GameInfo.u.s.cheatFlags & 0x400000) || (g_GameInfo.u.s.flags18 & 0x10000000)) {
        maxLv = 18;
    }
    startLv = (info[0] > maxLv) ? maxLv : info[0];
    Bridge_Init(slot, 1 << startLv, (1 << (maxLv + 1)) - 1);
    do {
        res = Bridge_Run();
    } while (res == 0xFFFFFF);
    Bridge_Shutdown();
    if (res != 0xFFFFFE) {
        info[0] = (u8)res;
        info[2] = 0;
        return 1;
    }
    return 0;
}

u32 Frontend_DebugMenu(u8 mode, void *unused1) {
    char *items[32];
    char line[128];
    char *list4[8] = {"ALPHA", "BETA", "GAMMA", "DELTA", NULL, NULL, NULL, NULL};
    char *list5[3] = {"INTRO", "EXTRO", "SPECIAL"};
    char note[128];
    u32 count = 0;
    u32 sel = 0;
    u32 i;


    hal_MtxIdentity(g_FrontendDebugMenuViewMtx);
    switch (mode) {
    case FE_DBG_LEVEL:
        count = 0x12;
        for (i = 0; i <= count; i++) {
            items[i] = string_table_get(i);
        }
        break;
    case FE_DBG_CRAFT:
        count = 8;
        for (i = 0; i <= count; i++) {
            items[i] = string_table_get(i + 0x18);
        }
        break;
    case FE_DBG_DIFFICULTY:
        count = 3;
        for (i = 0; i <= count; i++) {
            items[i] = string_table_get(i + 0x14);
        }
        sel = Frontend_ReturnZero(g_GameInfo.level);
        break;
    case FE_DBG_CONTROLLER:
        count = 3;
        for (i = 0; i <= count; i++) {
            items[i] = list4[i];
        }
        break;
    case FE_DBG_CUTSCENE:
        count = 2;
        for (i = 0; i <= count; i++) {
            items[i] = list5[i];
        }
        break;
    }

    for (;;) {
        Rand_Next();
        pad_records_pump();
        pad_button_states_update();
        dc0_retry_wait();
        ring_cursor_zeroer();

        for (i = 0; i <= count; i++) {
            sprintf(line, " %s", items[i]);
            if (i == sel) {
                line[0] = '>';
            }
        }
        if (mode == 3) {
            sprintf(note, "\nNOTE: HARDWIRED DIFFICULTY FOR\n      %s\n      IS %s", string_table_get(g_GameInfo.level), string_table_get(Frontend_ReturnZero(g_GameInfo.level) + 0x14));
        }

        if (Input_GetMenuKeys(0) & 0x200800) {
            sel = (sel != 0) ? (sel - 1) : count;
        }
        if (Input_GetMenuKeys(0) & 0x100400) {
            sel = (sel != count) ? (sel + 1) : 0;
        }
        if (Input_GetMenuKeys(0) & 0x5000) {
            break;
        }
        dl_segment_begin(g_FrontendDebugMenuView);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    present_barrier_and_frame_record_drain();
    return sel;
}

s32 Level_GetCraftMask(u32 level) {
    s32 mask = 1 << g_LevelParams[level].word;

    if ((g_GameState.highestCompleted >= 5) && (level < g_GameState.highestCompleted) && (mask & 0xD)) {
        mask |= 4;
    }
    if ((g_GameState.highestCompleted >= 10) && (level < g_GameState.highestCompleted) && (mask & 0xD)) {
        mask |= 8;
    }
    if ((g_GameState.highestCompleted >= 15) && (level < g_GameState.highestCompleted) && (mask & 0xD)) {
        mask |= 1;
    }
    if (g_GameInfo.u.s.cheatFlags & 0x80000) {
        mask |= 0x7F;
    }
    if ((g_GameInfo.u.s.flags18 & 4) || (g_GameInfo.u.s.cheatFlags & 0x20000)) {
        mask |= 0x20;
    }
    if ((g_GameInfo.u.s.flags18 & 8) || (g_GameInfo.u.s.cheatFlags & 0x40000)) {
        mask |= 0x40;
    }
    if (level < g_HighestLevel) {
        mask |= 0x100;
    }
    if (level == 0xA) {
        mask &= ~8;
        mask &= ~0x10;
    }
    if (level == 0x11) {
        mask &= 0x101;
    }
    if (level == 8) {
        mask &= 3;
    }
    if ((level == 3) || (level == 6) || (level == 0xB) || (level == 0x12)) {
        mask &= 0x10;
    }
    if (level == 0x10) {
        mask &= 0x80;
    }
    return mask;
}

s32 Level_GetCraftMaskBasic(s32 level) {
    s32 mask = 1 << g_LevelParams[level].word;

    if (mask & 0xD) {
        mask |= 0xD;
    }
    if (g_GameInfo.u.s.cheatFlags & 0x80000) {
        mask |= 0x7F;
    }
    if ((g_GameInfo.u.s.flags18 & 4) || (g_GameInfo.u.s.cheatFlags & 0x20000)) {
        mask |= 0x20;
    }
    if ((g_GameInfo.u.s.flags18 & 8) || (g_GameInfo.u.s.cheatFlags & 0x40000)) {
        mask |= 0x40;
    }
    if (mask & 1) {
        mask |= 0x100;
    }
    if (level == 0xA) {
        mask &= ~8;
        mask &= ~0x10;
    }
    if (level == 0x11) {
        mask &= 0x101;
    }
    if (level == 8) {
        mask &= 3;
    }
    if ((level == 3) || (level == 6) || (level == 0xB) || (level == 0x12)) {
        mask &= 0x10;
    }
    if (level == 0x10) {
        mask &= 0x80;
    }
    return mask;
}

void Medals_UpdateCheatUnlocks(u8 *medals) {
    u8 i;
    u8 unlocked = 0;
    u8 bronze = 1;
    u8 silver = 1;
    u8 gold = 1;

    for (i = 0; i < 16; i++) {
        if (medals[i] < 3) {
            gold = 0;
        }
        if (medals[i] < 2) {
            silver = 0;
        }
        if (medals[i] == 0) {
            bronze = 0;
        }
    }
    if (bronze == 1) {
        if (!(g_GameInfo.u.s.cheatFlags & 0x100000)) {
            unlocked = 1;
        }
        g_GameInfo.u.s.cheatFlags |= 0x100000;
    }
    if (silver == 1) {
        if (!(g_GameInfo.u.s.cheatFlags & 0x200000)) {
            unlocked = 1;
        }
        g_GameInfo.u.s.cheatFlags |= 0x200000;
    }
    if (gold == 1) {
        if (!(g_GameInfo.u.s.cheatFlags & 0x400000)) {
            unlocked = 1;
        }
        g_GameInfo.u.s.cheatFlags |= 0x400000;
    }
    g_FrontendUnlocked = unlocked;

    bronze = 1;
    silver = 1;
    gold = 1;
    for (i = 16; i < 19; i++) {
        if (medals[i] < 3) {
            gold = 0;
        }
        if (medals[i] < 2) {
            silver = 0;
        }
        if (medals[i] == 0) {
            bronze = 0;
        }
    }
    if (bronze == 1) {
        g_GameInfo.u.s.cheatFlags |= 0x20000;
    }
    if (silver == 1) {
        g_GameInfo.u.s.cheatFlags |= 0x40000;
    }
    if (gold == 1) {
        g_GameInfo.u.s.cheatFlags |= 0x80000;
    }
}

f32 frame_timer_step_dt(void) {
    FrameInfo frameInfo;
    f32 rem;
    f32 dt;

    sample_frame_time_ratios(&frameInfo);
    dt = frameInfo.frameTime;
    g_RenderFrameCount += 1;
    rem = float_fmod_wrap(dt, frameInfo.refreshPeriod);
    if (rem > 0.0f) {
        if ((rem / frameInfo.refreshPeriod) < 0.5f) {
            dt -= rem;
        } else {
            dt = (dt + frameInfo.refreshPeriod) - rem;
        }
    }
    if (dt <= 0.0f) {
        dt = 0.016666668f;
    }
    if (dt > 0.16666667f) {
        dt = 0.16666667f;
    }
    return dt;
}

s32 Frontend_ReturnZero(s32 unused0) {
    return 0;
}

s32 Craft_GetSecondaryWeapon(u8 level, u8 craft, u8 playerIdx) {
    s32 weapon;

    weapon = 0xFF;
    switch (craft) {
    case CRAFT_XWING:
        weapon = 5;
        break;
    case CRAFT_YWING:
        weapon = 4;
        break;
    case CRAFT_AWING:
        weapon = 2;
        break;
    case CRAFT_VWING:
        weapon = 7;
        break;
    case CRAFT_SPEEDER:
        weapon = 6;
        break;
    case CRAFT_TIE:
    case CRAFT_T16:
        weapon = 0xFF;
        break;
    case CRAFT_FALCON:
    case CRAFT_NABOO:
        weapon = 8;
        break;
    }
    if (level == 8) {
        if (!craft) {
            weapon = 1;
        }
    }
    if (weapon == 2) {
        if (g_GameInfo.u.flags[playerIdx] & 0x800) {
            weapon = 3;
        }
    }
    if (weapon == 5) {
        if (g_GameInfo.u.flags[playerIdx] & 0x2000) {
            weapon = 8;
        }
    }
    if ((weapon == 7) && (g_GameInfo.u.flags[playerIdx] & 0x4000)) {
        weapon = 9;
    }
    return weapon;
}

u8 Frontend_GetLastBiography(u8 slot) {
    s32 ret;
    u8 ok = save_unlock_flag_get(0x26);
    ret = 4;
    if (ok) {
        ret = 5;
    }
    return ret;
}

u8 Frontend_SelectCraft(u8 *info, s32 slot, s32 level) {
    u32 res;

    Hangar_Init(slot, (u8)g_LevelParams[level].word, Level_GetCraftMask(level), level);
    do {
        res = Hangar_Run(level);
    } while (res == 0xFFFFFF);
    Hangar_Shutdown();
    if (res != 0xFFFFFE) {
        info[1] = (u8)res;
        return 1;
    }
    return 0;
}

u8 Frontend_LevelToChapter(u8 level) {
    switch (level) {
    case LEVEL_MOS_EISLEY:
        return 0;
    case LEVEL_JADE_MOON:
        return 1;
    case LEVEL_TALORAAN:
        return 2;
    case LEVEL_CALAMARI:
        return 3;
    default:
        return 0xFF;
    }
}
