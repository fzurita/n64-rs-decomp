/* Merged Pure-C TU: main/engine/world/save_manager_3 (41 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0x00[0x0c];
    u8 medals[19];
} SaveProg;
typedef struct {
    u8 data[8];
} HighScoreEntry;
typedef struct {
    u8 pad_0x00[0x52];
    HighScoreEntry entries[10];
} HighScoreTable;
typedef struct {
    u8 pad_0[5];
    u8 f_0x5;
    u8 f_0x6;
    u8 pad_7[5];
    s32 f_0xc[1];
    s32 f_0x10;
    u8 pad_14[4];
    s32 f_0x18[2];
    u8 f_0x20;
    u8 f_0x21;
    u8 f_0x22;
    u8 f_0x23;
} Unk80121710;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8[2];
    u8 f_0x10;
    u8 f_0x11;
    u8 f_0x12;
    u8 f_0x13;
    u8 pad_14[0x94];
    u8 f_0xa8;
    u8 f_0xa9;
} SaveData;
typedef struct {
    u8 pad_0[5];
    u8 f_0x5;
    u8 f_0x6;
    u8 pad_7[5];
    s32 f_0xc;
    s32 f_0x10;
    u8 pad_14[4];
    s32 f_0x18[2];
    u8 f_0x20;
    u8 f_0x21;
    u8 f_0x22;
    u8 f_0x23;
    u8 pad_24[4];
    s32 f_0x28;
    u8 f_0x2c;
} Unk80121710_u2;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8[2];
    u8 f_0x10;
    u8 f_0x11;
    u8 f_0x12;
    u8 f_0x13;
    u8 pad_14[0x8e];
    u8 f_0xa2;
    u8 pad_a3[5];
    u8 f_0xa8;
    u8 f_0xa9;
    u8 pad_aa[2];
    s32 f_0xac;
} SaveData_u2;
typedef struct {
    u8 pad_0[0xa2];
    u8 f_0xa2;
    u8 f_0xa3[6];
    u8 f_0xa9;
    u8 pad_aa[2];
    s32 f_0xac;
} SaveData_u3;
typedef struct {
    u8 pad_0[0x23];
    u8 f_0x23;
    u8 pad_24[4];
    s32 f_0x28;
    u8 f_0x2c;
} Unk80121710_u3;
typedef struct {
    u8 pad0[0x10];
    u32 pad_hi : 24;
    u32 b7 : 1;
    u32 pad64 : 3;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
    u8 pad14[0xC];
    u8 vol[3];
} S1710_80062ef4;
typedef struct {
    u8 pad_0[0xc];
    s32 f_0xc[1];
    s32 f_0x10;
    u8 pad_14[0xc];
    u8 f_0x20;
    u8 f_0x21;
    u8 f_0x22;
    u8 f_0x23;
    u8 pad_24[8];
    u8 f_0x2c;
    u8 pad_2d[3];
} Unk80121710_u5;
typedef struct {
    u8 f0;
    u8 f1[1];
    u8 pad2[0xA];
    u8 fC[0x13];
    s8 f1F;
    u8 pad20;
    s8 f21;
    u8 pad22[2];
    s8 f24;
} S16e0_80063358;
typedef struct {
    u8 f0;
    u8 pad1[3];
    s8 f4;
    u8 pad5[2];
    u8 f7[4];
    u8 padB;
    u32 fC[1];
    u8 pad10[8];
    u32 f18;
} S1710_80063358;
typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } S1710_80063470;
typedef struct { u8 pad[2]; u8 f2[1]; u8 f3[1]; u8 pad4; s8 f5; s8 f6; s8 f7; } S16e0_80063470;
typedef struct {
    u8 f_0x0[4];
    u8 f_0x4;
    u8 f_0x5;
    u8 f_0x6[5];
    u8 pad_b;
    s32 f_0xc;
    u8 f_0x10;
    u8 pad_11[3];
} SaveSlot;
typedef struct {
    u8 pad_0;
    u8 f_0x1;
    u8 pad_2[0xa];
    u8 f_0xc[0x13];
    u8 f_0x1f;
    u8 pad_20[4];
    u8 f_0x24;
} Unk801216e0;
typedef struct {
    u8 pad_0[7];
    u8 f_0x7[5];
    s32 f_0xc;
} Unk80121710_u12;
typedef struct { u8 pad[6]; u8 bits[8]; } Save_800635d4;
typedef struct {
    u8 pad_0[6];
    u8 f_0x6[5];
} SaveSlot_u14;
typedef struct {
    u8 pad_0[0x10];
    u8 f_0x10;
    u8 pad_11[3];
} SaveSlot_u16;
typedef struct {
    u8 f_0x0;
    u8 pad_1[7];
} SaveScore;
typedef struct {
    u8 pad_0[0x14];
    SaveSlot_u16 slots[3];
    u8 pad_50[8];
    SaveScore scores[10];
} SaveData_u16;
typedef struct {
    u8 pad_0[0xc];
    s32 f_0xc[1];
    s32 f_0x10;
    u8 pad_14[0xf];
    u8 f_0x23;
} Unk80121710_u18;
typedef struct {
    u8 pad0[0x10];
    u32 pad_hi : 24;
    u32 b7 : 1;
    u32 pad65 : 2;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 pad10 : 2;
    u8 pad14[0xC];
    s8 f20;
    s8 f21;
    s8 f22;
} S_8006381c;
typedef struct { u8 pad[0xA3]; u8 bits[32]; } S_8006385c;
typedef struct {
    u32 pad_0x00[3];
    u32 f_0x0c;
} Unk80121710_u22;
typedef struct { u8 pad[0xC]; u32 unkC; } S_800638e0;
typedef struct {
    u8 pad_0[5];
    u8 f_0x5;
    u8 pad_6[0xe];
} SaveSlot_u25;
typedef struct {
    u8 pad_0[0x14];
    SaveSlot_u25 slots[3];
    u8 f_0x50;
    u8 f_0x51;
} SaveData_u25;
typedef struct {
    u8 pad_0[0x14];
    u8 f_0x14;
    u8 f_0x15;
} Unk80121710_u30;
typedef struct {
    u8 pad_0[0xa2];
    u8 f_0xa2;
    u8 pad_a3[6];
    u8 f_0xa9;
    u8 pad_aa[2];
    s32 f_0xac;
} SaveData_u33;
typedef struct {
    u8 pad_0[0x23];
    u8 f_0x23;
    u8 pad_24[4];
    s32 f_0x28;
    u8 f_0x2c;
} Unk80121710_u33;
typedef struct {
    u8 pad_0[0x2c];
    u8 f_0x2c;
} Unk80121710_u35;
typedef struct 
{
  u8 pad[7];
  u8 f7;
  u8 f8;
  u8 f9;
} S1710_80063e58;
typedef struct 
{
  u8 f0;
  u8 f1;
  u8 f2;
  s8 f3;
  s16 f4;
  u8 f6;
  u8 f7;
} Elem_80063e58;
typedef struct 
{
  u8 pad[0x52];
  Elem_80063e58 arr[16];
} S_80063e58;
typedef struct { u8 pad[4]; u16 unk4; u8 unk6; u8 unk7; } Elem_80063ea4;
typedef struct { u8 pad[0x52]; Elem_80063ea4 arr[16]; } S_80063ea4;

extern u8 g_HighScoreRank;
extern u8 g_ProfileOwnerId;
extern u8 g_SavedExpansionPak;
extern s32 g_eeprom_async_task;
extern char g_CheatMessageBuf[];
extern u8 g_SaveSlotUsedMask;
extern u8 g_CurrentSaveSlot;
extern SaveSlot g_SaveSlotScratch;
extern s32 g_HighScoreTable;
extern s32 g_SaveSlots;
extern u8 g_eeprom_async_busy;
extern u8 g_eeprom_needs_format;
extern u8 g_EepromSaveDisabled;
extern s32 g_GameThreadId;
extern u8 g_SaveMagicByte;

extern u8 Cheat_IsSavable(u8);
extern u8 pak_workbuf_write_gated_dispatch(s32, s32, s32, void *, void *, s32);
extern void speech_set_master_volume(u8);
extern void sndMasterVolume(u8, s32, s32, s32);
extern void sndOutputMode(u8);
extern u32 get_dslot_dev_base_offset(void);
extern s32 sprintf(char *, const char *, ...);
extern char *string_table_get(s32);
extern s32 save_highscore_reset_defaults();
extern void c_memcpy(void *, void *, s32);
extern s32 engine_task_alloc();
extern s32 engine_task_start();
extern s32 get_disk_complete_flag();
extern u8 pak_workbuf_read_gated_dispatch(s32, s32, s32, void *, s32);
extern s32 heap_alloc();
extern s32 drive_completion_release();
extern s32 drive_sync_wait_result(s32);
extern void heap_free(s32);
void save_options_commit(void);
void Save_ResetLives(void);
SaveSlot *save_slot_save(u8 arg0);
void save_medals_pack(SaveSlot_u14 *arg0, u8 *arg1);
u8 save_alloc_slot_uid(void);
void save_slot_write(SaveSlot_u25 *arg0, u8 arg1);
void eeprom_write_save_ctl(void);
void eeprom_async_request_write(void);
void eeprom_async_task_main(s32 *arg0);
void save_highscore_set_entry(u8 arg0, u16 arg1, u8 arg2);
s32 save_highscore_weighted_score(u8 arg0);
s32 save_medals_weighted_score(u16 arg0);
s32 Craft_GetSecondaryAmmo(u8 arg0, u8 arg1);

void save_highscore_submit(u8 arg0) {
    extern SaveProg g_GameState;
    extern HighScoreTable g_SettingsBlock;

    u8 counts[3];
    HighScoreEntry tmp;
    s32 i, j;
    s32 score;
    s32 idx;
    u16 packed;

    g_HighScoreRank = 0;
    counts[0] = counts[1] = counts[2] = 0;
    for (i = 0; i < 19; i++) {
        if (g_GameState.medals[i] != 0) {
            counts[g_GameState.medals[i] - 1]++;
        }
    }

    score = save_medals_weighted_score((u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)));

    idx = -1;
    for (i = 0; i < 10; i++) {
        if (g_SettingsBlock.entries[i].data[6] == g_ProfileOwnerId) {
            idx = i;
            break;
        }
    }

    if (idx != -1) {
        save_highscore_set_entry((u8)idx, (u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)), arg0);
    } else {
        for (i = 0; i < 10; i++) {
            if (score >= save_highscore_weighted_score((u8)i)) {
                for (j = 8; j >= i; j--) {
                    g_SettingsBlock.entries[j + 1] = g_SettingsBlock.entries[j];
                }
                save_highscore_set_entry((u8)i, (u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)), arg0);
                break;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (save_highscore_weighted_score((u8)i) < save_highscore_weighted_score((u8)j)) {
                tmp = g_SettingsBlock.entries[i];
                g_SettingsBlock.entries[i] = g_SettingsBlock.entries[j];
                g_SettingsBlock.entries[j] = tmp;
            }
        }
    }

    g_HighScoreRank = 0;
    for (i = 0; i < 10; i++) {
        if (g_SettingsBlock.entries[i].data[6] == g_ProfileOwnerId) {
            g_HighScoreRank = (u8)(i + 1);
            break;
        }
    }
}

void save_options_load(void) {
    extern Unk80121710 g_GameInfo;
    extern SaveData g_SettingsBlock;

    u8 i;
    g_GameInfo.f_0x10 = g_SettingsBlock.f_0x0;
    for (i = 0; i < 1; i++) {
        g_GameInfo.f_0xc[i] = (g_GameInfo.f_0xc[i] & ~0xAB) | (g_SettingsBlock.f_0x4 & 0xAB);
    }
    g_GameInfo.f_0x18[0] = 0;
    g_GameInfo.f_0x18[1] = 0;
    g_GameInfo.f_0x20 = g_SettingsBlock.f_0x10;
    g_GameInfo.f_0x21 = g_SettingsBlock.f_0x11;
    g_GameInfo.f_0x22 = g_SettingsBlock.f_0x12;
    g_GameInfo.f_0x5 = g_SettingsBlock.f_0x13;
    g_GameInfo.f_0x6 = g_SettingsBlock.f_0xa8;
    for (i = 0; i < 29; i++) {
        u32 mask;
        if (g_SettingsBlock.f_0x8[i >> 5] & (mask = 1 << (i & 31))) {
            if (Cheat_IsSavable(i) != 0) {
                g_GameInfo.f_0x18[i >> 5] |= mask;
            }
        }
    }
    if (g_GameInfo.f_0x23 == 0) {
        g_GameInfo.f_0x10 &= ~1;
        if (g_SavedExpansionPak == 1) {
            save_options_commit();
        }
    } else if (g_SavedExpansionPak == 0) {
        g_GameInfo.f_0x10 |= 1;
        save_options_commit();
    }
}

static inline void save_flush(void) {
    extern Unk80121710_u2 g_GameInfo;
    extern SaveData_u2 g_SettingsBlock;

    u8 buf[0x10];
    g_SettingsBlock.f_0xa2 = 0x6C;
    g_SettingsBlock.f_0xa9 = g_GameInfo.f_0x23;
    g_SettingsBlock.f_0xac = g_GameInfo.f_0x28;
    if (g_eeprom_async_task == -1) {
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
    } else {
        eeprom_async_request_write();
    }
}

void save_options_commit(void) {
    extern Unk80121710_u2 g_GameInfo;
    extern SaveData_u2 g_SettingsBlock;

    u8 i;
    g_SettingsBlock.f_0x0 = g_GameInfo.f_0x10;
    g_SettingsBlock.f_0x4 = g_GameInfo.f_0xc & 0xAB;
    g_SettingsBlock.f_0x8[0] = 0;
    g_SettingsBlock.f_0x8[1] = 0;
    g_SettingsBlock.f_0x10 = g_GameInfo.f_0x20;
    g_SettingsBlock.f_0x11 = g_GameInfo.f_0x21;
    g_SettingsBlock.f_0x12 = g_GameInfo.f_0x22;
    g_SettingsBlock.f_0x13 = g_GameInfo.f_0x5;
    g_SettingsBlock.f_0xa8 = g_GameInfo.f_0x6;
    for (i = 0; i < 29; i++) {
        u32 mask;
        if (g_GameInfo.f_0x18[i >> 5] & (mask = 1 << (i & 31))) {
            if (Cheat_IsSavable(i) != 0) {
                g_SettingsBlock.f_0x8[i >> 5] |= mask;
            }
        }
    }
    save_flush();
}

void save_unlock_flag_set(u8 arg0) {
    extern SaveData_u3 g_SettingsBlock;
    extern Unk80121710_u3 g_GameInfo;
    extern void engine_task_destroy(s32);

    u8 buf[0x10];
    if (((g_SettingsBlock.f_0xa3[arg0 / 8] >> (arg0 & 7)) & 1) == 0) {
        g_SettingsBlock.f_0xa3[arg0 / 8] |= 1 << (arg0 & 7);
        if (g_eeprom_async_task != -1) {
            engine_task_destroy(g_eeprom_async_task);
        }
        g_eeprom_async_task = -1;
        g_SettingsBlock.f_0xa2 = 0x6C;
        g_SettingsBlock.f_0xa9 = g_GameInfo.f_0x23;
        g_SettingsBlock.f_0xac = g_GameInfo.f_0x28;
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
    }
}

void audio_options_apply(void) {
    extern S1710_80062ef4 g_GameInfo;

    u8 music = g_GameInfo.vol[0];
    u8 effects = g_GameInfo.vol[1];
    u8 speech = g_GameInfo.vol[2];
    g_GameInfo.b1 = 0;
    g_GameInfo.b2 = 0;
    g_GameInfo.b3 = 0;
    if (music == 0) g_GameInfo.b1 = 1;
    if (effects == 0) g_GameInfo.b2 = 1;
    if (speech == 0) g_GameInfo.b3 = 1;
    sndMasterVolume(music, 0, 1, 0);
    sndMasterVolume(effects, 0, 0, 1);
    speech_set_master_volume(speech);
    sndOutputMode(g_GameInfo.b7 ? 0x80 : 0);
}

void save_game_ctx_init(void) {
    extern Unk80121710_u5 g_GameInfo;
    extern u8 g_GameState[0x28];
    extern u8 g_MissionStats[0x10];
    extern void mem_fill_byte_fast(void *, s32, s32);

    u8 i;
    mem_fill_byte_fast(&g_GameInfo, 0, 0x30);
    mem_fill_byte_fast(g_GameState, 0, 0x28);
    mem_fill_byte_fast(g_MissionStats, 0, 0x10);
    g_GameInfo.f_0x10 = 0x10;
    g_GameInfo.f_0x2c = 0;
    for (i = 0; i < 1; i++) {
        g_GameInfo.f_0xc[i] = 0x19B;
    }
    g_GameInfo.f_0x23 = (get_dslot_dev_base_offset() > 0x400000U);
    g_GameInfo.f_0x10 &= ~1;
    if (g_GameInfo.f_0x23) {
        g_GameInfo.f_0x10 |= 1;
    }
    g_GameInfo.f_0x20 = 0x7F;
    g_GameInfo.f_0x21 = 0x7F;
    g_GameInfo.f_0x22 = 0x7F;
    g_GameInfo.f_0x10 &= ~0x80;
    g_GameInfo.f_0x10 &= ~0x04;
    g_GameInfo.f_0x10 &= ~0x08;
    g_GameInfo.f_0x10 |= 0x10;
}

char *Cheat_GetUnlockMessage(u8 which) {
    extern u32 g_SavedCheatFlags;
    extern u32 g_PlayerCtrlFlags;

    s32 special = 0;
    u32 added;
    char *head;

    added = g_PlayerCtrlFlags & 0x7FFE00U;
    added &= ~g_SavedCheatFlags;
    if (which == 4 || which == 9) {
        special = 1;
    }
    head = string_table_get(special == 1 ? 0xE9 : 0xE8);
    if (added & 0x200U) {
        sprintf(g_CheatMessageBuf, "%s %s%s", head, string_table_get(0x5F), string_table_get(0x61));
    }
    if (added & 0x400U) {
        sprintf(g_CheatMessageBuf, "%s %s%s", head, string_table_get(0x5F), string_table_get(0x64));
    }
    if (added & 0x800U) {
        sprintf(g_CheatMessageBuf, "%s %s", head, string_table_get(0x65));
    }
    if (added & 0x1000U) {
        sprintf(g_CheatMessageBuf, "%s %s%s", head, string_table_get(0x5F), string_table_get(0x67));
    }
    if (added & 0x2000U) {
        sprintf(g_CheatMessageBuf, "%s %s", head, string_table_get(0x69));
    }
    if (added & 0x4000U) {
        sprintf(g_CheatMessageBuf, "%s %s", head, string_table_get(0x6A));
    }
    if (added & 0x8000U) {
        sprintf(g_CheatMessageBuf, "%s %s%s", head, string_table_get(0x5F), string_table_get(0x66));
    }
    if (added & 0x10000U) {
        sprintf(g_CheatMessageBuf, "%s %s%s", head, string_table_get(0x5F), string_table_get(0x60));
    }
    return added ? g_CheatMessageBuf : NULL;
}

u8 save_slots_valid_mask_get(void) {
    return g_SaveSlotUsedMask;
}

u8 save_active_slot_idx_get(void) {
    return g_CurrentSaveSlot;
}

void save_slot_new_game(s32 arg0, s8 arg1) {
    extern s32 name_table_entry_walk(void *, s32);
    extern s32 mem_fill_byte_fast(void *, s32, s32);
    extern S16e0_80063358 g_GameState;
    extern S1710_80063358 g_GameInfo;

    u32 i;
    Save_ResetLives();
    for (i = 0; i < 1; i++) {
        g_GameState.f1[i] = 0;
        name_table_entry_walk((u8 *)&g_GameInfo + 7 + i * 4, arg0);
        g_GameInfo.fC[i] &= 0xFF8001FF;
    }
    g_GameState.f1F = 0;
    mem_fill_byte_fast(g_GameState.fC, 0, 0x13);
    g_GameInfo.f0 = 0;
    g_GameInfo.f4 = arg1;
    g_GameState.f21 = 1;
    if (g_GameInfo.f18 & 0x01000000) {
        g_GameInfo.fC[0] |= 0x1FE00;
    }
    g_GameState.f24 = save_alloc_slot_uid();
    save_slot_save(arg1);
}

void Save_ResetMission(void) {
    extern s32 mem_fill_byte_fast(void *, s32, s32);
    extern S16e0_80063470 g_GameState;
    extern S1710_80063470 g_GameInfo;
    extern u8 g_MissionStats[];

    u32 i;
    for (i = 0; i < 1; i++) {
        g_GameState.f2[i] = g_GameInfo.f3;
        g_GameState.f3[i] = Craft_GetSecondaryAmmo(g_GameInfo.f1, g_GameInfo.f3);
    }
    g_GameState.f5 = 0;
    g_GameState.f6 = 0;
    g_GameState.f7 = 0;
    mem_fill_byte_fast(g_MissionStats, 0, 0x10);
}

void Save_ResetLives(void) {
    extern s8 g_GameState[];

    u8 i;
    for (i = 0; i < 1; i++) {
        g_GameState[i] = 3;
    }
}

SaveSlot *save_slot_save(u8 arg0) {
    extern Unk801216e0 g_GameState;
    extern Unk80121710_u12 g_GameInfo;
    extern void name_table_entry_walk(void *, void *);

    name_table_entry_walk(&g_SaveSlotScratch, g_GameInfo.f_0x7);
    g_SaveSlotScratch.f_0x4 = g_GameState.f_0x1;
    g_SaveSlotScratch.f_0x5 = g_GameState.f_0x1f;
    g_SaveSlotScratch.f_0xc = g_GameInfo.f_0xc & 0x7FFE00;
    g_SaveSlotScratch.f_0x10 = g_GameState.f_0x24;
    save_medals_pack(&g_SaveSlotScratch, g_GameState.f_0xc);
    save_slot_write(&g_SaveSlotScratch, arg0);
    return &g_SaveSlotScratch;
}

void save_medals_unpack(Save_800635d4 *arg0, u8 *arg1) {
    u8 i;
    for (i = 0; i < 19; i++) {
        arg1[i] = (arg0->bits[i >> 2] >> ((i & 3) * 2)) & 3;
    }
}

void save_medals_pack(SaveSlot_u14 *arg0, u8 *arg1) {
    u8 i;
    for (i = 0; i < 5; i++) {
        arg0->f_0x6[i] = 0;
    }
    for (i = 0; i < 19; i++) {
        arg0->f_0x6[i >> 2] |= (arg1[i] & 3) << ((i & 3) << 1);
    }
}

s32 *save_highscores_get_ptr(void) {
    return &g_HighScoreTable;
}

u8 save_alloc_slot_uid(void) {
    extern SaveData_u16 g_SettingsBlock;

    u8 id;
    u8 i;
    u8 used;
    for (id = 1; id < 255; id++) {
        used = 0;
        for (i = 0; i < 3; i++) {
            if (g_SettingsBlock.slots[i].f_0x10 == id) {
                used = 1;
                break;
            }
        }
        for (i = 0; i < 10; i++) {
            if (g_SettingsBlock.scores[i].f_0x0 == id) {
                used = 1;
                break;
            }
        }
        if (!used) {
            break;
        }
    }
    return id;
}

void save_factory_reset(void) {
    extern s32 mem_fill_byte_fast();
    extern s32 g_SettingsBlock;

    save_game_ctx_init();
    mem_fill_byte_fast(&g_SettingsBlock, 0, 0xB0);
    save_highscore_reset_defaults();
    eeprom_write_save_ctl();
    save_options_commit();
}

void game_options_reset_defaults(void) {
    extern Unk80121710_u18 g_GameInfo;

    u8 i;
    for (i = 0; i < 1; i++) {
        g_GameInfo.f_0xc[i] = 0x19B;
    }
    g_GameInfo.f_0x23 = (get_dslot_dev_base_offset() > 0x400000U);
    g_GameInfo.f_0x10 &= ~1;
    if (g_GameInfo.f_0x23) {
        g_GameInfo.f_0x10 |= 1;
    }
}

void audio_options_reset_defaults(void) {
    extern S_8006381c g_GameInfo;

    S_8006381c *p = &g_GameInfo;
    p->f20 = 0x7F;
    p->f21 = 0x7F;
    p->f22 = 0x7F;
    p->b7 = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->b4 = 1;
}

s32 save_unlock_flag_get(u32 arg0) {
    extern S_8006385c g_SettingsBlock;

    return ((s32)g_SettingsBlock.bits[(arg0 & 0xFF) >> 3] >> (arg0 & 7)) & 1;
}

void Cheat_SaveSessionFlags(void) {
    extern s32 g_SavedCheatFlags;
    extern s32 g_PlayerCtrlFlags;

    g_SavedCheatFlags = g_PlayerCtrlFlags & 0x7FFE00;
}

void Cheat_RestoreSessionFlags(void) {
    extern Unk80121710_u22 g_GameInfo;
    extern u32 g_SavedCheatFlags;

    u32 v = g_GameInfo.f_0x0c;
    u32 a = v & 0x007FFE00;

    a &= g_SavedCheatFlags;
    g_GameInfo.f_0x0c = a | (v & 0xFF8001FF);
}

void Cheat_NoteUnlock(u8 arg0) {
    extern S_800638e0 g_GameInfo;

    if (arg0 == 4) {
        g_GameInfo.unkC |= 0x1000;
    }
    if (arg0 == 9) {
        g_GameInfo.unkC |= 0x400;
    }
}

void *save_slot_get_ptr(u8 arg0) {
    void *temp_v1;

    temp_v1 = (s32 *)((unsigned char *)&g_SaveSlots + (arg0 * 0x14));
    if ((u8) (*(u8 *)((s8 *)(temp_v1) + (5))) >= 0x11U) {
        (*(u8 *)((s8 *)(temp_v1) + (5))) = 0x10U;
    }
    return temp_v1;
}

void save_slot_write(SaveSlot_u25 *arg0, u8 arg1) {
    extern SaveData_u25 g_SettingsBlock;

    if (arg0->f_0x5 > 16) {
        arg0->f_0x5 = 16;
    }
    if (arg0 != &g_SettingsBlock.slots[arg1]) {
        c_memcpy(&g_SettingsBlock.slots[arg1], arg0, sizeof(SaveSlot_u25));
    }
    g_SettingsBlock.f_0x51 = arg1;
    g_SettingsBlock.f_0x50 |= 1 << arg1;
    eeprom_write_save_ctl();
}

void save_slot_delete(u8 arg0) {
    extern s32 mem_fill_byte_fast();

    s32 *temp_s0;
    s32 temp_s1;

    temp_s1 = arg0;
    mem_fill_byte_fast((s32 *)((unsigned char *)&g_SaveSlots + (temp_s1 * 0x14)), 0, 0x14);
    temp_s0 = &g_SaveSlots - 5;
    (*(u8 *)((s8 *)(temp_s0) + (0x50))) = (u8) ((*(u8 *)((s8 *)(temp_s0) + (0x50))) & ~(1 << temp_s1));
    eeprom_write_save_ctl();
}

void eeprom_async_task_start(u8 arg0) {
    s32 temp_v0;

    temp_v0 = engine_task_alloc(4, 0x800, arg0, &eeprom_async_task_main);
    g_eeprom_async_task = temp_v0;
    engine_task_start(temp_v0);
    g_eeprom_async_busy = 0;
}

void eeprom_async_task_stop(void) {
    extern s32 engine_task_destroy();

    if (g_eeprom_async_task != -1) {
        engine_task_destroy(g_eeprom_async_task);
    }
    g_eeprom_async_task = -1;
}

s32 Frontend_IsLowMemory(void) {
    return (get_disk_complete_flag() & 0xFF) == 1;
}

void Demo_NextIndex(void) {
    extern Unk80121710_u30 g_GameInfo;

    g_GameInfo.f_0x14 = (g_GameInfo.f_0x14 + 1) % 6;
    if (g_GameInfo.f_0x14 == 5) {
        if (g_GameInfo.f_0x15 < 4) {
            g_GameInfo.f_0x15++;
            g_GameInfo.f_0x14 = 0;
        } else {
            g_GameInfo.f_0x15 = 0;
        }
    }
}

s32 eeprom_format_verify_cb(s32 arg0) {
    switch (arg0) {
    case 6:
    case 9:
        return 1;
    case 8:
        g_eeprom_needs_format = 1;
        return 2;
    default:
        return 0;
    }
}

s32 eeprom_read_save_ctl(void) {
    extern s32 g_SettingsBlock;

    u8 err;
    if (g_EepromSaveDisabled != 0) {
        return 0;
    }
    err = pak_workbuf_read_gated_dispatch(1, 0, 0, &g_SettingsBlock, 0xB0);
    if (err != 0) {
        err = pak_workbuf_read_gated_dispatch(1, 0, 1, &g_SettingsBlock, 0xB0);
    }
    return err == 0;
}

void eeprom_write_save_ctl(void) {
    extern SaveData_u33 g_SettingsBlock;
    extern Unk80121710_u33 g_GameInfo;

    u8 buf[0x10];
    g_SettingsBlock.f_0xa2 = 0x6C;
    g_SettingsBlock.f_0xa9 = g_GameInfo.f_0x23;
    g_SettingsBlock.f_0xac = g_GameInfo.f_0x28;
    if (g_eeprom_async_task == -1) {
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
    } else {
        eeprom_async_request_write();
    }
}

void eeprom_async_request_write(void) {
    extern s32 mem_fill_byte_fast();

    s32 temp_v0;

    temp_v0 = heap_alloc(0x14, 0);
    mem_fill_byte_fast(temp_v0, 0, 0x14);
    drive_completion_release(g_GameThreadId, g_eeprom_async_task, temp_v0, 0);
}

void eeprom_async_task_main(s32 *arg0) {
    extern Unk80121710_u35 g_GameInfo;
    extern s32 g_SettingsBlock;
    extern void mem_fill_byte_fast(void *, s32, s32);

    u8 buf[0x10];
    s32 msg;
    mem_fill_byte_fast(buf, 0, 0x10);
    while (1) {
        msg = drive_sync_wait_result(*arg0);
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.f_0x2c = 1;
        }
        heap_free(msg);
    }
}

s32 eeprom_save_magic_invalid(void) {
    return g_SaveMagicByte != 0x6C;
}

void save_highscore_set_entry(u8 arg0, u16 arg1, u8 arg2)
{
    extern S1710_80063e58 g_GameInfo;
    extern S_80063e58 g_SettingsBlock;

  u8 t;
  g_SettingsBlock.arr[arg0 & 0xFF].f0 = g_GameInfo.f7;
  g_SettingsBlock.arr[arg0 & 0xFF].f1 = g_GameInfo.f8;
  t = g_GameInfo.f9;
  g_SettingsBlock.arr[arg0 & 0xFF].f3 = arg2;
  g_SettingsBlock.arr[arg0 & 0xFF].f4 = arg1;
 do { g_SettingsBlock.arr[arg0 & 0xFF].f2 = t; } while (0);
  g_SettingsBlock.arr[arg0 & 0xFF].f6 = g_ProfileOwnerId;
}

s32 save_highscore_weighted_score(u8 arg0) {
    extern S_80063ea4 g_SettingsBlock;

    s32 var_v0;
    var_v0 = save_medals_weighted_score(g_SettingsBlock.arr[arg0 & 0xFF].unk4);
    if (g_SettingsBlock.arr[arg0 & 0xFF].unk6 == g_ProfileOwnerId) {
        var_v0 += 1;
    }
    return var_v0;
}

s32 save_medals_weighted_score(u16 arg0) {
    return ((arg0 & 0x1F) + (((arg0 & 0xFFFF) >> 4) & 0x3E) + (((arg0 & 0xFFFF) >> 8) & 0x7C)) * 2;
}

s32 Craft_GetSecondaryAmmo(u8 arg0, u8 arg1) {
    s32 var_a2;
    u32 temp_v1;

    temp_v1 = arg0;
    var_a2 = 0;
    switch (temp_v1) {
    case 0:
        var_a2 = 6;
        if (arg1 != 1) {
            break;
        }
        /* fallthrough */
    case 7:
        var_a2 = 0xFF;
        break;
    case 1:
        var_a2 = 0x14;
        break;
    case 3:
    case 4:
        var_a2 = 6;
        break;
    case 5:
        var_a2 = 0xF;
        break;
    case 2:
    case 6:
        var_a2 = 8;
        break;
    case 8:
        var_a2 = 0xA;
        break;
    }
    return var_a2;
}
