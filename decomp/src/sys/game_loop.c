/* Merged Pure-C TU: main/engine/io/motor_rumble (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    u8 lives;
    u8 rank;
    u8 secondaryType;
    u8 secondaryAmmo;
    u8 status;
    u8 bonusBits;
    u8 objectiveBits;
    u8 pad7[5];
    u8 medals[0x13];
    u8 maxLevel;
    u8 showIntro;
    u8 inProgress;
    u8 postRunMenu;
    u8 pad23[2];
    u8 forceEnding;
} GameState;
typedef struct {
    u8 level;
    u8 craft;
    s8 variant;
    u8 secondaryWeapon;
    u8 saveSlot;
    u8 controlScheme;
    u8 language;
    char pilotName[4];
    s32 cheatFlags;
    s32 flags1;
    u8 demoIndex;
    u8 demoSet;
    u8 inputLocked;
    s32 flags2;
    s32 progressFlagsHi;
    u8 volume[3];
    u8 expansionPak;
    u8 rank;
    u8 pad25[3];
    s32 playerCount;
} MissionState;
typedef struct {
#ifdef PC_PORT
    /* g_LevelParams is an array of 32-bit words swapped to host endianness: on N64 BE
     * the low byte sits at +3, whereas on little-endian PC hosts it sits at +0. */
    u8 craft;
    u8 pad0[3];
#else
    u8 pad0[3];
    u8 craft;
#endif
} LevelEntry;

extern s32 g_display_cfg[];
extern LevelEntry g_LevelParams[];
extern GameState g_GameState;
extern MissionState g_GameInfo;
extern u16 g_PadStates[];
extern u8 g_FirstAttempt;
extern s32 g_data_drive;
extern u16 g_HudVariant;
extern s16 g_OpkgType;
extern s32 g_GameThreadId;

extern void overlay_load_by_id(s32);
extern s32 level_load_core_dispatch(void *, void *, void *);
extern s32 drive_mount_cells_store(u8, void *);
extern void Rand_Seed(s32);
extern s32 drive_mount_load(const char *);
extern s32 drive_mount_release(s32);
extern void prof_set_enabled(s32);
extern void level_config_apply_display(void);
extern void save_system_init(void);
extern void save_unlock_flag_set(s32);
extern void Save_ResetLives(void);
extern u8 save_unlock_flag_get(s32);
extern void Cheat_RestoreSessionFlags(void);
extern u8 Frontend_IsLowMemory(void);
extern void Demo_NextIndex(void);
extern void Font_InitAll(void);
extern void FettMain_FruteLoop(s32, s32, s32);
extern void Cheat_StartMedalCutscene(void *, s32);
extern void Demo_UseHighRes(void);
extern void Demo_RestoreSettings(void);
extern void Frontend_Run(void *, s32, s32);
extern void level_load_init(void);
extern void level_run_main_loop(void);
extern void level_unload_cleanup(void);
extern s32 __osMotorAccess(void *, s32);

void main_GameStateLoop(s32 *threadIdPtr) {
    g_GameThreadId = *threadIdPtr;
    prof_set_enabled(0);
    drive_mount_cells_store(1, g_PadStates);
    Font_InitAll();
    Rand_Seed(1);
    overlay_load_by_id(1);
    save_system_init();
    g_GameInfo.playerCount = 1;
    {
        s32 f = g_GameInfo.flags1;
        g_HudVariant = f & 1;
        g_OpkgType = g_HudVariant;
    }

    while (1) {
        g_GameInfo.flags1 &= ~0x20;
        g_GameInfo.flags1 &= ~0x200;
        g_GameInfo.flags1 &= ~0x400;
        g_GameInfo.flags2 &= ~0x20;
        overlay_load_by_id(1);
        if (g_GameState.showIntro != 0) {
            Frontend_Run(&g_GameInfo, 9, 0);
            if (Frontend_IsLowMemory() && !save_unlock_flag_get(5)) {
                overlay_load_by_id(1);
                Frontend_Run(&g_GameInfo, 2, 0xB);
                save_unlock_flag_set(5);
            }
        }
        if (g_GameState.inProgress == 0 && g_GameState.status != 5 && g_GameState.status != 3) {
            overlay_load_by_id(2);
            FettMain_FruteLoop(0x13, 2, 0);
        }

    loop_menu:
        {
            s32 param = (g_GameState.postRunMenu != 0) ? 4 : 0;
            s32 a1;
            u32 f;
            overlay_load_by_id(1);
            a1 = 1;
            if (g_GameState.inProgress != 1) {
                a1 = 2;
            }
            Frontend_Run(&g_GameInfo, a1, param);
            f = g_GameInfo.flags1 & 1;
            g_HudVariant = f;
            g_OpkgType = f;
        }

        if (g_GameInfo.flags1 & 0x400) {
            u8 i;
            g_GameInfo.flags1 &= ~0x800;
            overlay_load_by_id(2);
            for (i = 0; i < 16; i++) {
                g_GameInfo.craft = g_LevelParams[i].craft;
                FettMain_FruteLoop(i, 0, 0);
                if (g_GameInfo.flags1 & 0x800) {
                    break;
                }
                g_GameInfo.craft = g_LevelParams[i].craft;
                FettMain_FruteLoop(i, 1, 0);
                if (g_GameInfo.flags1 & 0x800) {
                    break;
                }
            }
            g_GameInfo.level = 0;
            g_GameState.inProgress = 0;
            g_GameInfo.flags1 &= ~0x800;
            g_GameInfo.flags1 &= ~0x400;
            goto loop_menu;
        }

        if (g_GameInfo.flags2 & 0x02000000) {
            g_GameInfo.flags2 &= ~0x02000000;
            overlay_load_by_id(0);
            g_GameInfo.craft = 0;
            g_GameInfo.level = 0x14;
            g_GameInfo.variant = 0;
            g_GameState.lives = 1;
            level_config_apply_display();
            level_load_core_dispatch(&g_display_cfg[0], &g_display_cfg[7], &g_display_cfg[3]);
            g_data_drive = drive_mount_load("data");
            level_load_init();
            level_run_main_loop();
            level_unload_cleanup();
            drive_mount_release(g_data_drive);
            g_GameState.inProgress = 0;
            g_GameInfo.level = 0;
            goto loop_menu;
        }

        g_FirstAttempt = 1;
        while (1) {
            if (!(g_GameInfo.flags1 & 0x100)) {
                overlay_load_by_id(2);
                FettMain_FruteLoop(g_GameInfo.level, 0, 0);
                if ((g_GameInfo.flags1 & 0x820) == 0x820) {
                    g_GameInfo.flags1 &= ~0x800;
                    g_GameInfo.flags1 &= ~0x20;
                    g_GameState.inProgress = 0;
                    Demo_NextIndex();
                    goto loop_menu;
                }
            }
            overlay_load_by_id(0);
            Demo_UseHighRes();
            level_config_apply_display();
            level_load_core_dispatch(&g_display_cfg[0], &g_display_cfg[7], &g_display_cfg[3]);
            g_data_drive = drive_mount_load("data");
            level_load_init();
            level_run_main_loop();
            level_unload_cleanup();
            drive_mount_release(g_data_drive);
            if (g_GameState.status != 4 && g_GameState.status != 5 && g_GameState.status != 1) {
                Cheat_RestoreSessionFlags();
            }

            switch (g_GameState.status) {
            case MISSION_RESULT_SUCCESS: {
                u8 prevMax;
                u8 lvl;
                overlay_load_by_id(2);
                FettMain_FruteLoop(g_GameInfo.level, 1, 0);
                prevMax = g_GameState.maxLevel;
                Save_ResetLives();
                lvl = g_GameInfo.level;
                g_GameState.maxLevel = ((s32)g_GameState.maxLevel >= (s32)lvl + 1) ? g_GameState.maxLevel : (lvl + 1);
                if (lvl >= 5) {
                    save_unlock_flag_set(0x26);
                }
                overlay_load_by_id(1);
                Frontend_Run(&g_GameInfo, 3, 0);
                if (g_GameInfo.level < 16) {
                    if ((g_GameInfo.level == 15 && prevMax < 16) || g_GameState.forceEnding != 0) {
                        overlay_load_by_id(2);
                        Cheat_StartMedalCutscene(g_GameState.medals, 0);
                        overlay_load_by_id(1);
                        Frontend_Run(&g_GameInfo, 8, 0);
                        g_GameState.postRunMenu = 1;
                        g_GameState.inProgress = 0;
                        g_GameState.status = 3;
                    } else {
                        g_GameInfo.level++;
                    }
                }
                goto next_outer;
            }
            case MISSION_RESULT_RESTART:
                g_FirstAttempt = 0;
                if ((s8)(--g_GameState.lives) > 0) {
                    overlay_load_by_id(1);
                    Frontend_Run(&g_GameInfo, 3, 1);
                    break;
                }
                goto game_over;
            case MISSION_RESULT_FAILED_RETRY:
                if ((s8)(--g_GameState.lives) <= 0) {
                    goto game_over;
                }
                overlay_load_by_id(1);
                Frontend_Run(&g_GameInfo, 3, 2);
                goto next_outer;
            case MISSION_RESULT_GAME_OVER:
            game_over:
                g_GameState.inProgress = 0;
                g_GameState.status = MISSION_RESULT_GAME_OVER;
                overlay_load_by_id(1);
                Frontend_Run(&g_GameInfo, 3, 3);
                g_GameState.postRunMenu = 1;
                goto next_outer;
            case MISSION_RESULT_QUIT:
            case MISSION_RESULT_QUIT_DEMO:
                Demo_RestoreSettings();
                g_GameState.inProgress = 0;
                Demo_NextIndex();
                goto next_outer;
            default:
                break;
            }
        }
    next_outer:;
    }
}

void Main_Nop(void) {
}

s32 motor_rumble_stop(void *pfs) {
    return __osMotorAccess(pfs, 0);
}

s32 motor_rumble_start(void *pfs) {
    return __osMotorAccess(pfs, 1);
}
