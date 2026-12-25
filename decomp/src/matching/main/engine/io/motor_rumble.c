/* Merged Pure-C TU: main/libultra/io/motor (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 lives;
    u8 pad1[3];
    u8 status;
    u8 pad5[7];
    u8 f0C[0x13];
    u8 maxLevel;
    u8 showIntro;
    u8 inProgress;
    u8 f22;
    u8 pad23[2];
    u8 f25;
} GameState;
typedef struct {
    u8 level;
    u8 craft;
    s8 f02;
    u8 pad03[0x0D];
    s32 flags1;
    s32 pad14;
    s32 flags2;
    u8 pad1C[0x0C];
    s32 f28;
} MissionState;
typedef struct {
    u8 pad0[3];
    u8 craft;
} LevelEntry;

extern s32 D_8002e4e0[];
extern LevelEntry D_80092d20[];
extern GameState D_801216e0;
extern MissionState D_80121710;
extern u16 D_80121758[];
extern u8 D_801288b0;
extern s32 D_801288cc;
extern u16 D_801288d0;
extern s16 D_80128c2c;
extern s32 D_801294f0;

extern void overlay_load_by_id(s32);
extern void level_load_core_dispatch(void *, void *, void *);
extern void drive_mount_cells_store(s32, u16 *);
extern void Rand_Seed(s32);
extern s32 drive_mount_load(const char *);
extern void drive_mount_release(s32);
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

void main_GameStateLoop(s32 *arg0) {
    D_801294f0 = *arg0;
    prof_set_enabled(0);
    drive_mount_cells_store(1, D_80121758);
    Font_InitAll();
    Rand_Seed(1);
    overlay_load_by_id(1);
    save_system_init();
    D_80121710.f28 = 1;
    {
        s32 f = D_80121710.flags1;
        D_801288d0 = f & 1;
        D_80128c2c = D_801288d0;
    }

    while (1) {
        D_80121710.flags1 &= ~0x20;
        D_80121710.flags1 &= ~0x200;
        D_80121710.flags1 &= ~0x400;
        D_80121710.flags2 &= ~0x20;
        overlay_load_by_id(1);
        if (D_801216e0.showIntro != 0) {
            Frontend_Run(&D_80121710, 9, 0);
            if (Frontend_IsLowMemory() && !save_unlock_flag_get(5)) {
                overlay_load_by_id(1);
                Frontend_Run(&D_80121710, 2, 0xB);
                save_unlock_flag_set(5);
            }
        }
        if (D_801216e0.inProgress == 0 && D_801216e0.status != 5 && D_801216e0.status != 3) {
            overlay_load_by_id(2);
            FettMain_FruteLoop(0x13, 2, 0);
        }

    loop_menu:
        {
            s32 param = (D_801216e0.f22 != 0) ? 4 : 0;
            s32 a1;
            u32 f;
            overlay_load_by_id(1);
            a1 = 1;
            if (D_801216e0.inProgress != 1) {
                a1 = 2;
            }
            Frontend_Run(&D_80121710, a1, param);
            f = D_80121710.flags1 & 1;
            D_801288d0 = f;
            D_80128c2c = f;
        }

        if (D_80121710.flags1 & 0x400) {
            u8 i;
            D_80121710.flags1 &= ~0x800;
            overlay_load_by_id(2);
            for (i = 0; i < 16; i++) {
                D_80121710.craft = D_80092d20[i].craft;
                FettMain_FruteLoop(i, 0, 0);
                if (D_80121710.flags1 & 0x800) {
                    break;
                }
                D_80121710.craft = D_80092d20[i].craft;
                FettMain_FruteLoop(i, 1, 0);
                if (D_80121710.flags1 & 0x800) {
                    break;
                }
            }
            D_80121710.level = 0;
            D_801216e0.inProgress = 0;
            D_80121710.flags1 &= ~0x800;
            D_80121710.flags1 &= ~0x400;
            goto loop_menu;
        }

        if (D_80121710.flags2 & 0x02000000) {
            D_80121710.flags2 &= ~0x02000000;
            overlay_load_by_id(0);
            D_80121710.craft = 0;
            D_80121710.level = 0x14;
            D_80121710.f02 = 0;
            D_801216e0.lives = 1;
            level_config_apply_display();
            level_load_core_dispatch(&D_8002e4e0[0], &D_8002e4e0[7], &D_8002e4e0[3]);
            D_801288cc = drive_mount_load("data");
            level_load_init();
            level_run_main_loop();
            level_unload_cleanup();
            drive_mount_release(D_801288cc);
            D_801216e0.inProgress = 0;
            D_80121710.level = 0;
            goto loop_menu;
        }

        D_801288b0 = 1;
        while (1) {
            if (!(D_80121710.flags1 & 0x100)) {
                overlay_load_by_id(2);
                FettMain_FruteLoop(D_80121710.level, 0, 0);
                if ((D_80121710.flags1 & 0x820) == 0x820) {
                    D_80121710.flags1 &= ~0x800;
                    D_80121710.flags1 &= ~0x20;
                    D_801216e0.inProgress = 0;
                    Demo_NextIndex();
                    goto loop_menu;
                }
            }
            overlay_load_by_id(0);
            Demo_UseHighRes();
            level_config_apply_display();
            level_load_core_dispatch(&D_8002e4e0[0], &D_8002e4e0[7], &D_8002e4e0[3]);
            D_801288cc = drive_mount_load("data");
            level_load_init();
            level_run_main_loop();
            level_unload_cleanup();
            drive_mount_release(D_801288cc);
            if (D_801216e0.status != 4 && D_801216e0.status != 5 && D_801216e0.status != 1) {
                Cheat_RestoreSessionFlags();
            }

            switch (D_801216e0.status) {
            case 1: {
                u8 prevMax;
                u8 lvl;
                overlay_load_by_id(2);
                FettMain_FruteLoop(D_80121710.level, 1, 0);
                prevMax = D_801216e0.maxLevel;
                Save_ResetLives();
                lvl = D_80121710.level;
                D_801216e0.maxLevel = ((s32)D_801216e0.maxLevel >= (s32)lvl + 1) ? D_801216e0.maxLevel : (lvl + 1);
                if (lvl >= 5) {
                    save_unlock_flag_set(0x26);
                }
                overlay_load_by_id(1);
                Frontend_Run(&D_80121710, 3, 0);
                if (D_80121710.level < 16) {
                    if ((D_80121710.level == 15 && prevMax < 16) || D_801216e0.f25 != 0) {
                        overlay_load_by_id(2);
                        Cheat_StartMedalCutscene(D_801216e0.f0C, 0);
                        overlay_load_by_id(1);
                        Frontend_Run(&D_80121710, 8, 0);
                        D_801216e0.f22 = 1;
                        D_801216e0.inProgress = 0;
                        D_801216e0.status = 3;
                    } else {
                        D_80121710.level++;
                    }
                }
                goto next_outer;
            }
            case 2:
                D_801288b0 = 0;
                if ((s8)(--D_801216e0.lives) > 0) {
                    overlay_load_by_id(1);
                    Frontend_Run(&D_80121710, 3, 1);
                    break;
                }
                goto game_over;
            case 0:
                if ((s8)(--D_801216e0.lives) <= 0) {
                    goto game_over;
                }
                overlay_load_by_id(1);
                Frontend_Run(&D_80121710, 3, 2);
                goto next_outer;
            case 3:
            game_over:
                D_801216e0.inProgress = 0;
                D_801216e0.status = 3;
                overlay_load_by_id(1);
                Frontend_Run(&D_80121710, 3, 3);
                D_801216e0.f22 = 1;
                goto next_outer;
            case 4:
            case 5:
                Demo_RestoreSettings();
                D_801216e0.inProgress = 0;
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

s32 motor_rumble_stop(void *arg0) {
    return __osMotorAccess(arg0, 0);
}

s32 motor_rumble_start(void *arg0) {
    return __osMotorAccess(arg0, 1);
}
