/* Merged Pure-C TU: main/engine/fx/level_config (15 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 bytes[4];
} LevelRgbaBytes;

typedef struct {
    s32 flags;
    u16 dlPoolAKb;
    u16 dlPoolBKb;
    u16 dlPoolCKb;
    u16 pad_0a;
    s32 terrainFlags;
    s32 extraFlags;
    s32 skyDomeFlags;
    s32 skyStripFlags;
    f32 skyYOff;
    f32 skyYDiv;
    LevelRgbaBytes skyZenithRgba;
    u8 skyHorizonR;
    u8 skyHorizonG;
    u8 skyHorizonB;
    u8 pad_2b;
    s16 skySkirtHeight;
    u8 pad_2e[2];
} LevelConfigEntry;

typedef struct {
    u8 levelId;
    u8 pad_01[0xf];
    s32 flags;
    u8 pad_14[2];
    u8 modeByte;
    u8 pad_17[0xc];
    u8 expansionPak;
} GameInfoState;

typedef struct {
    u8 pad_0[0x12];
    s16 screenWidth;
    s16 screenHeight;
    s16 borderHeight;
    u8 pad_18[0x10];
    s32 extraPoolSize;
    u8 pad_2c[4];
    s32 dlPoolA;
    s32 dlPoolC;
    s32 dlPoolB;
    s16 vtxCapA;
    s16 vtxCapB;
    u8 pad_40[4];
    s32 renderFlags;
} LevelDisplayCfg;

extern LevelDisplayCfg g_default_display_cfg;
extern LevelConfigEntry k_level_configs[];
extern u8 g_InFrontend;
extern u16 g_screen_dim;
extern u16 g_screen_height;

s32 level_config_get_flag(u32 arg0);

void level_config_apply_display(void) {
    extern GameInfoState g_GameInfo;

    g_default_display_cfg.dlPoolA = k_level_configs[g_GameInfo.levelId].dlPoolAKb << 10;
    g_default_display_cfg.dlPoolB = k_level_configs[g_GameInfo.levelId].dlPoolBKb << 10;
    g_default_display_cfg.dlPoolC = k_level_configs[g_GameInfo.levelId].dlPoolCKb << 10;
    g_default_display_cfg.renderFlags = 0;
    if (g_GameInfo.flags & 1) {
        g_default_display_cfg.screenWidth = 400;
        g_default_display_cfg.screenHeight = 448;
        g_default_display_cfg.renderFlags = 0x40;
        g_default_display_cfg.borderHeight = 16;
    } else {
        g_default_display_cfg.screenWidth = 320;
        g_default_display_cfg.screenHeight = 224;
        g_default_display_cfg.renderFlags = 0;
        if (g_GameInfo.expansionPak) {
            g_default_display_cfg.borderHeight = 16;
        }
    }
    if (g_GameInfo.expansionPak) {
        g_default_display_cfg.dlPoolC = 0x40000;
        g_default_display_cfg.dlPoolB = 0x100000;
        g_default_display_cfg.extraPoolSize = 0x40000;
        g_default_display_cfg.vtxCapA = 2000;
        g_default_display_cfg.vtxCapB = 2000;
        g_default_display_cfg.dlPoolA += 0x4B000;
        return;
    }
    if (level_config_get_flag(5) == 0) {
        g_default_display_cfg.dlPoolB -= 0xB400;
    }
    g_default_display_cfg.extraPoolSize = 0;
    switch (g_GameInfo.levelId) {
    case 3:
    case 6:
    case 9:
    case 12:
        g_default_display_cfg.extraPoolSize = 0x80000;
        break;
    }
}

s32 level_config_get_flag(u32 arg0) {
    extern GameInfoState g_GameInfo;

    switch (arg0) {
    case 0:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 1;
        }
        return 0;
    case 1:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 2;
        }
        return 1;
    case 2:
        if (g_GameInfo.expansionPak == 0) {
            return k_level_configs[g_GameInfo.levelId].flags & 4;
        }
        return 1;
    case 5:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 0x20;
        }
        return 1;
    case 6:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 0x40;
        }
        return 0;
    case 7:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 0x80;
        }
        return 0;
    case 3:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 8;
        }
        return 0;
    case 4:
        if ((g_GameInfo.expansionPak == 0) && (g_InFrontend == 0)) {
            return k_level_configs[g_GameInfo.levelId].flags & 0x10;
        }
        return 0;
    default:
        return 0;
    }
}

u16 Subtitles_LayoutWidth(void) {
    return g_screen_dim;
}

u16 Subtitles_LayoutHeight(void) {
    return g_screen_height;
}

s32 Level_GetFarTerrainFlags(void) {
    extern GameInfoState g_GameInfo;

    if ((g_GameInfo.flags & 1) && (g_GameInfo.levelId == 13 || g_GameInfo.levelId == 6 || g_GameInfo.levelId == 7)) {
        return 0;
    }
    return k_level_configs[g_GameInfo.levelId].terrainFlags;
}

s32 Level_GetNearTerrainFlags(void) {
    extern GameInfoState g_GameInfo;

    if ((g_GameInfo.flags & 1) && (g_GameInfo.levelId == 13 || g_GameInfo.levelId == 6)) {
        return 0;
    }
    return k_level_configs[g_GameInfo.levelId].terrainFlags;
}

s32 Level_GetSkyDomeFlags(void) {
    extern GameInfoState g_GameInfo;

    return k_level_configs[g_GameInfo.levelId].skyDomeFlags;
}

s32 Level_GetSkyStripFlags(void) {
    extern GameInfoState g_GameInfo;

    return k_level_configs[g_GameInfo.levelId].skyStripFlags;
}

f32 level_config_get_sky_y_off(void) {
    extern GameInfoState g_GameInfo;

    return k_level_configs[g_GameInfo.levelId].skyYOff;
}

f32 level_config_get_sky_y_div(void) {
    extern GameInfoState g_GameInfo;

    return k_level_configs[g_GameInfo.levelId].skyYDiv;
}

void level_config_get_sky_horizon_rgb(u8 *arg0) {
    extern GameInfoState g_GameInfo;

    arg0[0] = k_level_configs[g_GameInfo.levelId].skyHorizonR;
    arg0[1] = k_level_configs[g_GameInfo.levelId].skyHorizonG;
    arg0[2] = k_level_configs[g_GameInfo.levelId].skyHorizonB;
}

void level_config_get_sky_zenith_rgba(LevelRgbaBytes *arg0) {
    extern GameInfoState g_GameInfo;

    *arg0 = k_level_configs[g_GameInfo.levelId].skyZenithRgba;
}

s16 level_config_get_sky_skirt_height(void) {
    extern GameInfoState g_GameInfo;

    return k_level_configs[g_GameInfo.levelId].skySkirtHeight;
}

s32 level_config_get_tile_cache_size(void) {
    extern GameInfoState g_GameInfo;

    if (g_GameInfo.expansionPak != 0) return 0x800;
    if (g_GameInfo.levelId == 3) return 400;
    if (g_GameInfo.levelId == 7) return 625;
    if (g_GameInfo.levelId == 5) return 600;
    if (g_GameInfo.levelId == 14) return 600;
    return 500;
}

s32 level_config_get_extra_map_nodes(void) {
    extern GameInfoState g_GameInfo;

    if (g_GameInfo.expansionPak != 0) {
        return 2000;
    }
    switch (g_GameInfo.levelId) {
    case 4:
    case 9:
    case 13:
        return 400;
    case 7:
        return 500;
    case 14:
        return 600;
    case 17:
        return 1000;
    default:
        return 300;
    }
}
