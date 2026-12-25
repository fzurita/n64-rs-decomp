/* Merged Pure-C TU: ovl1/fx/frame_timer (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 pad0B;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 f18;
    u8 pad19;
} ScreenMode;
typedef struct {
    u8 pad0[0x10];
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 f18;
    u8 f19;
    u8 pad1A[2];
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23;
    u16 f24;
    u8 pad26[6];
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    u16 f40;
    u16 f42;
    s32 f44;
    u8 pad48[8];
} AppDesc;
typedef struct {
    u8 level;
    u8 craft;
    u8 f02;
    u8 weapon;
    u8 pad04;
    u8 f05;
    u8 pad06[0xA];
    u32 flags10;
    u8 demoIdx;
    u8 pad15[3];
    u32 flags18;
    u8 pad1C[7];
    u8 lowMem;
    u8 f24;
    u8 pad25[8];
    u8 f2D;
} GameInfo;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21;
    u8 f22;
    u8 f23;
} Unk801216E0;
typedef struct {
    u8 pad0[3];
    u8 defaultCraft;
} LevelInfo;
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    u8 pad10[8];
    s32 f18;
} Unk80121710;
typedef struct StrList8 {
    char *s[8];
} StrList8;
typedef struct StrList3 {
    char *s[3];
} StrList3;
typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
} Unk801216e0;
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
} Unk80121710_u5;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    f32 f20;
    u8 pad24[4];
} FrameInfo;
typedef struct {
    s32 pad[3];
    s32 flags[32];
} Unk80121710_u8;

extern AppDesc D_8002e4d0;
extern ScreenMode ovl1_D_800be6c0[];
extern u8 ovl1_D_800be814[];
extern u16 ovl1_D_800c1740;
extern AppDesc ovl1_D_800c1750;
extern u8 D_8012170a;
extern s32 D_80121748;
extern s32 D_801288cc;
extern u8 D_801216ff;
extern u8 ovl1_D_800be81c[];
extern u8 ovl1_D_800be848[];
extern u8 D_80121705;
extern s32 D_8012946c;

extern s32 level_load_core_dispatch(void *, void *, void *);
extern s32 drive_mount_load(void *);
extern u8 drive_mount_release(s32);
extern void present_barrier_and_frame_record_drain(void);
extern void c_memcpy(void *, void *, s32);
extern s32 ovl_heap_region_enable(s32);
extern s32 ovl_heap_region_disable(void);
extern void TextRes_LoadGame(void *);
extern s32 string_table_free(void);
extern void sound_bank_init(void);
extern void sound_bank_shutdown(void);
extern s32 eeprom_async_task_start(s32);
extern s32 eeprom_async_task_stop(void);
extern s32 pad_button_states_reset(void);
extern void sndSilence(void);
extern u8 sndIsIdle(void);
extern void Fade_Init(void);
extern s32 ui_hangar_viewer_run(s32, u8);
extern s32 Title_MainRun(s32, u8);
extern s32 Title_Run(s32, void *, u8, u8);
extern s32 ui_credits_run(s32);
extern s32 ui_legal_screen_run(s32);
extern s32 ui_jukebox_run(s32);
extern void Bridge_Init(s32, s32, s32, u32);
extern u32 Bridge_Run(void);
extern void Bridge_Shutdown(void);
extern void pad_records_pump(void);
extern void func_80003b60(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(void);
extern void dl_segment_begin(void *);
extern void dc0_retry_wait(void);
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
u8 Frontend_SelectLevel(u8 *arg0, s32 arg1);
u32 Frontend_DebugMenu(u8 mode, void *unused1);
s32 Frontend_ReturnZero(s32 unused0);
s32 Craft_GetSecondaryWeapon(u8 arg0, u8 arg1, u8 arg2);
u8 Frontend_SelectCraft(u8 *arg0, s32 arg1, s32 arg2);
u8 Frontend_LevelToChapter(u8 arg0);

void Frontend_Run(GameInfo *info, u8 state, s32 arg2) {
    extern LevelInfo D_80092d20[];
    extern Unk801216E0 D_801216e0;
    extern GameInfo D_80121710;

    ovl1_D_800c1740 = state;
    D_8012170a = 1;
    c_memcpy(&ovl1_D_800c1750, &D_8002e4d0, 0x50);
    pad_button_states_reset();
    do {
        sndSilence();
        while (!sndIsIdle()) {
        }
        D_8002e4d0.f12 = ovl1_D_800be6c0[ovl1_D_800c1740].f00;
        D_8002e4d0.f14 = ovl1_D_800be6c0[ovl1_D_800c1740].f02;
        D_8002e4d0.f16 = 0x10;
        D_8002e4d0.f40 = ovl1_D_800be6c0[ovl1_D_800c1740].f04;
        D_8002e4d0.f42 = ovl1_D_800be6c0[ovl1_D_800c1740].f06;
        D_8002e4d0.f38 = ovl1_D_800be6c0[ovl1_D_800c1740].f10 << 10;
        D_8002e4d0.f30 = ovl1_D_800be6c0[ovl1_D_800c1740].f12 << 10;
        { u16 f14 = ovl1_D_800be6c0[ovl1_D_800c1740].f14;
        D_8002e4d0.f34 = f14 << 10;
        D_8002e4d0.f44 = ovl1_D_800be6c0[ovl1_D_800c1740].f16;
        D_8002e4d0.f20 = ovl1_D_800be6c0[ovl1_D_800c1740].f08;
        D_8002e4d0.f21 = ovl1_D_800be6c0[ovl1_D_800c1740].f09;
        D_8002e4d0.f22 = ovl1_D_800be6c0[ovl1_D_800c1740].f0A;
        D_8002e4d0.f1C = ovl1_D_800be6c0[ovl1_D_800c1740].f0C;
        D_8002e4d0.f18 = ovl1_D_800be6c0[ovl1_D_800c1740].f18;
        D_8002e4d0.f24 = ovl1_D_800be6c0[ovl1_D_800c1740].f0E;
        D_8002e4d0.f3C = 0x400;
        D_8002e4d0.f3E = 0x200;
        D_8002e4d0.f19 = 0;
        if (info->lowMem == 1) {
            D_8002e4d0.f34 = f14 << 11;
        } }
        level_load_core_dispatch(&D_8002e4d0.f10, &D_8002e4d0.f2C, &D_8002e4d0.f1C);
        ovl_heap_region_enable(1);
        D_801288cc = drive_mount_load("data");
        sound_bank_init();
        TextRes_LoadGame("front_TXT");
        eeprom_async_task_start(6);
        Fade_Init();
        switch (ovl1_D_800c1740) {
        case 0:
            if (!Frontend_SelectCraft(info, 0, info->level)) {
                ovl1_D_800c1740 = 1;
            } else {
            check_chapter:
                if (Frontend_LevelToChapter(info->level) != 0xFF) {
                    ovl1_D_800c1740 = 6;
                } else {
                    ovl1_D_800c1740 = 0xB;
                }
            }
            break;
        case 1:
            if (!Frontend_SelectLevel(info, 0)) {
                ovl1_D_800c1740 = 2;
            } else if (info->level == 0x10) {
                D_80121710.craft = 7;
                goto check_chapter;
            } else {
                ovl1_D_800c1740 = 0;
            }
            break;
        case 4:
            info->f02 = Frontend_DebugMenu(3, "CHOOSE DIFFICULTY:");
            ovl1_D_800c1740 = 5;
            break;
        case 5:
            info->f05 = Frontend_DebugMenu(4, "CHOOSE CONTROLLER STYLE:");
            ovl1_D_800c1740 = 0;
            break;
        case 2:
            Title_MainRun(0, arg2);
            D_80121710.f24 = 0;
            if (arg2 == 0xB) {
                ovl1_D_800c1740 = 0xC;
            } else if (D_80121710.flags10 & 0x20) {
                D_80121710.level = ovl1_D_800be814[D_80121710.demoIdx];
                D_80121710.craft = D_80092d20[D_80121710.level].defaultCraft;
                D_80121710.f02 = 0;
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 0xC;
            } else if (D_80121710.flags10 & 0x200) {
                D_80121710.flags10 &= ~0x200;
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 0xA;
            } else if (D_80121710.flags18 & 0x200000) {
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 8;
            } else if (D_80121710.flags18 & 0x02000000) {
                D_801216e0.f20 = 0;
                ovl1_D_800c1740 = 0xC;
            } else {
                D_801216e0.f22 = 0;
                D_801216e0.f20 = 0;
                D_801216e0.f23 = 0;
                ovl1_D_800c1740 = 1;
            }
            arg2 = 0;
            break;
        case 6:
            ui_hangar_viewer_run(0, Frontend_LevelToChapter(info->level));
            ovl1_D_800c1740 = 0xB;
            break;
        case 3:
            Title_Run(0, &D_80121748, info->level, arg2);
            ovl1_D_800c1740 = 0xC;
            break;
        case 8:
            ui_credits_run(0);
            ovl1_D_800c1740 = 0xC;
            if (D_80121710.flags18 & 0x200000) {
                D_80121710.flags18 &= ~0x200000;
                ovl1_D_800c1740 = 2;
            }
            break;
        case 9:
            ui_legal_screen_run(0);
            ovl1_D_800c1740 = 0xC;
            break;
        case 7:
            info->f2D = Frontend_DebugMenu(5, "CHOOSE CUTSCENE TYPE:");
            ovl1_D_800c1740 = 0xB;
            break;
        case 10:
            ui_jukebox_run(0);
            ovl1_D_800c1740 = 2;
            D_80121710.flags18 &= ~0x20;
            if (D_80121710.flags10 & 0x400) {
                ovl1_D_800c1740 = 0xC;
            }
            break;
        }
        present_barrier_and_frame_record_drain();
        sound_bank_shutdown();
        string_table_free();
        drive_mount_release(D_801288cc);
        eeprom_async_task_stop();
        ovl_heap_region_disable();
    } while ((ovl1_D_800c1740 != 0xB) && (ovl1_D_800c1740 != 0xC));
    info->weapon = Craft_GetSecondaryWeapon(info->level, info->craft, 0);
    c_memcpy(&D_8002e4d0, &ovl1_D_800c1750, 0x50);
    D_8012170a = 0;
}

u8 Frontend_SelectLevel(u8 *arg0, s32 arg1) {
    extern Unk80121710 D_80121710;

    u32 res;
    u32 maxLv;
    u32 startLv;

    maxLv = D_801216ff;
    if (maxLv >= 16) {
        maxLv = 15;
    }
    if (D_80121710.f18 & 1) {
        maxLv = 15;
    }
    if ((D_80121710.f0C & 0x100000) || (D_80121710.f18 & 0x04000000)) {
        maxLv = 16;
    }
    if ((D_80121710.f0C & 0x200000) || (D_80121710.f18 & 0x08000000)) {
        maxLv = 17;
    }
    if ((D_80121710.f0C & 0x400000) || (D_80121710.f18 & 0x10000000)) {
        maxLv = 18;
    }
    startLv = (arg0[0] > maxLv) ? maxLv : arg0[0];
    Bridge_Init(arg1, 1 << startLv, (1 << (maxLv + 1)) - 1, startLv);
    do {
        res = Bridge_Run();
    } while (res == 0xFFFFFF);
    Bridge_Shutdown();
    if (res != 0xFFFFFE) {
        arg0[0] = (u8)res;
        arg0[2] = 0;
        return 1;
    }
    return 0;
}

u32 Frontend_DebugMenu(u8 mode, void *unused1) {
    extern u8 D_80121710;

    char *items[32];
    char line[128];
    StrList8 list4 = {{"ALPHA", "BETA", "GAMMA", "DELTA", NULL, NULL, NULL, NULL}};
    StrList3 list5 = {{"INTRO", "EXTRO", "SPECIAL"}};
    char note[128];
    u32 count = 0;
    u32 sel = 0;
    u32 i;


    hal_MtxIdentity(ovl1_D_800be848);
    switch (mode) {
    case 1:
        count = 0x12;
        for (i = 0; i <= count; i++) {
            items[i] = string_table_get(i);
        }
        break;
    case 2:
        count = 8;
        for (i = 0; i <= count; i++) {
            items[i] = string_table_get(i + 0x18);
        }
        break;
    case 3:
        count = 3;
        for (i = 0; i <= count; i++) {
            items[i] = string_table_get(i + 0x14);
        }
        sel = Frontend_ReturnZero(D_80121710);
        break;
    case 4:
        count = 3;
        for (i = 0; i <= count; i++) {
            items[i] = list4.s[i];
        }
        break;
    case 5:
        count = 2;
        for (i = 0; i <= count; i++) {
            items[i] = list5.s[i];
        }
        break;
    }

    for (;;) {
        func_80003b60();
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
            sprintf(note, "\nNOTE: HARDWIRED DIFFICULTY FOR\n      %s\n      IS %s", string_table_get(D_80121710), string_table_get(Frontend_ReturnZero(D_80121710) + 0x14));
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
        dl_segment_begin(ovl1_D_800be81c);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    present_barrier_and_frame_record_drain();
    return sel;
}

s32 Level_GetCraftMask(u32 arg0) {
    extern s32 D_80092d20[];
    extern Unk801216e0 D_801216e0;
    extern Unk80121710 D_80121710;

    s32 mask = 1 << D_80092d20[arg0];

    if ((D_801216e0.f1F >= 5) && (arg0 < D_801216e0.f1F) && (mask & 0xD)) {
        mask |= 4;
    }
    if ((D_801216e0.f1F >= 10) && (arg0 < D_801216e0.f1F) && (mask & 0xD)) {
        mask |= 8;
    }
    if ((D_801216e0.f1F >= 15) && (arg0 < D_801216e0.f1F) && (mask & 0xD)) {
        mask |= 1;
    }
    if (D_80121710.f0C & 0x80000) {
        mask |= 0x7F;
    }
    if ((D_80121710.f18 & 4) || (D_80121710.f0C & 0x20000)) {
        mask |= 0x20;
    }
    if ((D_80121710.f18 & 8) || (D_80121710.f0C & 0x40000)) {
        mask |= 0x40;
    }
    if (arg0 < D_801216ff) {
        mask |= 0x100;
    }
    if (arg0 == 0xA) {
        mask &= ~8;
        mask &= ~0x10;
    }
    if (arg0 == 0x11) {
        mask &= 0x101;
    }
    if (arg0 == 8) {
        mask &= 3;
    }
    if ((arg0 == 3) || (arg0 == 6) || (arg0 == 0xB) || (arg0 == 0x12)) {
        mask &= 0x10;
    }
    if (arg0 == 0x10) {
        mask &= 0x80;
    }
    return mask;
}

s32 Level_GetCraftMaskBasic(s32 arg0) {
    extern s32 D_80092d20[];
    extern Unk80121710 D_80121710;

    s32 mask = 1 << D_80092d20[arg0];

    if (mask & 0xD) {
        mask |= 0xD;
    }
    if (D_80121710.f0C & 0x80000) {
        mask |= 0x7F;
    }
    if ((D_80121710.f18 & 4) || (D_80121710.f0C & 0x20000)) {
        mask |= 0x20;
    }
    if ((D_80121710.f18 & 8) || (D_80121710.f0C & 0x40000)) {
        mask |= 0x40;
    }
    if (mask & 1) {
        mask |= 0x100;
    }
    if (arg0 == 0xA) {
        mask &= ~8;
        mask &= ~0x10;
    }
    if (arg0 == 0x11) {
        mask &= 0x101;
    }
    if (arg0 == 8) {
        mask &= 3;
    }
    if ((arg0 == 3) || (arg0 == 6) || (arg0 == 0xB) || (arg0 == 0x12)) {
        mask &= 0x10;
    }
    if (arg0 == 0x10) {
        mask &= 0x80;
    }
    return mask;
}

void Medals_UpdateCheatUnlocks(u8 *arg0) {
    extern Unk80121710_u5 D_80121710;

    u8 i;
    u8 unlocked = 0;
    u8 bronze = 1;
    u8 silver = 1;
    u8 gold = 1;

    for (i = 0; i < 16; i++) {
        if (arg0[i] < 3) {
            gold = 0;
        }
        if (arg0[i] < 2) {
            silver = 0;
        }
        if (arg0[i] == 0) {
            bronze = 0;
        }
    }
    if (bronze == 1) {
        if (!(D_80121710.f0C & 0x100000)) {
            unlocked = 1;
        }
        D_80121710.f0C |= 0x100000;
    }
    if (silver == 1) {
        if (!(D_80121710.f0C & 0x200000)) {
            unlocked = 1;
        }
        D_80121710.f0C |= 0x200000;
    }
    if (gold == 1) {
        if (!(D_80121710.f0C & 0x400000)) {
            unlocked = 1;
        }
        D_80121710.f0C |= 0x400000;
    }
    D_80121705 = unlocked;

    bronze = 1;
    silver = 1;
    gold = 1;
    for (i = 16; i < 19; i++) {
        if (arg0[i] < 3) {
            gold = 0;
        }
        if (arg0[i] < 2) {
            silver = 0;
        }
        if (arg0[i] == 0) {
            bronze = 0;
        }
    }
    if (bronze == 1) {
        D_80121710.f0C |= 0x20000;
    }
    if (silver == 1) {
        D_80121710.f0C |= 0x40000;
    }
    if (gold == 1) {
        D_80121710.f0C |= 0x80000;
    }
}

f32 frame_timer_step_dt(void) {
    FrameInfo sp10;
    f32 rem;
    f32 dt;

    sample_frame_time_ratios(&sp10);
    dt = sp10.f20;
    D_8012946c += 1;
    rem = float_fmod_wrap(dt, sp10.f1C);
    if (rem > 0.0f) {
        if ((rem / sp10.f1C) < 0.5f) {
            dt -= rem;
        } else {
            dt = (dt + sp10.f1C) - rem;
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

s32 Craft_GetSecondaryWeapon(u8 arg0, u8 arg1, u8 arg2) {
    extern Unk80121710_u8 D_80121710;

    s32 var_a3;

    var_a3 = 0xFF;
    switch (arg1) {
    case 0:
        var_a3 = 5;
        break;
    case 1:
        var_a3 = 4;
        break;
    case 2:
        var_a3 = 2;
        break;
    case 3:
        var_a3 = 7;
        break;
    case 4:
        var_a3 = 6;
        break;
    case 6:
    case 7:
        var_a3 = 0xFF;
        break;
    case 5:
    case 8:
        var_a3 = 8;
        break;
    }
    if (arg0 == 8) {
        if (!arg1) {
            var_a3 = 1;
        }
    }
    if (var_a3 == 2) {
        if (D_80121710.flags[arg2] & 0x800) {
            var_a3 = 3;
        }
    }
    if (var_a3 == 5) {
        if (D_80121710.flags[arg2] & 0x2000) {
            var_a3 = 8;
        }
    }
    if ((var_a3 == 7) && (D_80121710.flags[arg2] & 0x4000)) {
        var_a3 = 9;
    }
    return var_a3;
}

s32 Frontend_GetLastBiography(void) {
    s32 ret;
    u8 ok = save_unlock_flag_get(0x26);
    ret = 4;
    if (ok) {
        ret = 5;
    }
    return ret;
}

u8 Frontend_SelectCraft(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 D_80092d20[];

    u32 res;

    Hangar_Init(arg1, (u8)D_80092d20[arg2], Level_GetCraftMask(arg2), arg2);
    do {
        res = Hangar_Run(arg2);
    } while (res == 0xFFFFFF);
    Hangar_Shutdown();
    if (res != 0xFFFFFE) {
        arg0[1] = (u8)res;
        return 1;
    }
    return 0;
}

u8 Frontend_LevelToChapter(u8 arg0) {
    switch (arg0) {
    case 0:
        return 0;
    case 5:
        return 1;
    case 10:
        return 2;
    case 15:
        return 3;
    default:
        return 0xFF;
    }
}
