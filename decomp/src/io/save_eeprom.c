/* Merged Pure-C TU: main/engine/world/save_eeprom (41 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum PakSaveErr {
    PAK_SAVE_ERR_EXISTS  = 6,
    PAK_SAVE_ERR_DAMAGED = 8,
    PAK_SAVE_ERR_IO      = 9
};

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
    u8 controlScheme;
    u8 language;
    u8 pad_7[5];
    s32 cheatFlags[1];
    s32 flags;
    u8 pad_14[4];
    s32 progressFlags[2];
    u8 volumeMusic;
    u8 volumeEffects;
    u8 volumeSpeech;
    u8 expansionPak;
} GameInfoLoad;
typedef struct {
    s32 flags;
    s32 cheatFlags;
    s32 progressFlags[2];
    u8 volumeMusic;
    u8 volumeEffects;
    u8 volumeSpeech;
    u8 controlScheme;
    u8 pad_14[0x94];
    u8 language;
    u8 expansionPak;
} SaveData;
typedef struct {
    u8 pad_0[5];
    u8 controlScheme;
    u8 language;
    u8 pad_7[5];
    s32 cheatFlags;
    s32 flags;
    u8 pad_14[4];
    s32 progressFlags[2];
    u8 volumeMusic;
    u8 volumeEffects;
    u8 volumeSpeech;
    u8 expansionPak;
    u8 pad_24[4];
    s32 nabooKey;
    u8 eepromError;
} GameInfoCommit;
typedef struct {
    s32 flags;
    s32 cheatFlags;
    s32 progressFlags[2];
    u8 volumeMusic;
    u8 volumeEffects;
    u8 volumeSpeech;
    u8 controlScheme;
    u8 pad_14[0x8e];
    u8 magic;
    u8 pad_a3[5];
    u8 language;
    u8 expansionPak;
    u8 pad_aa[2];
    s32 nabooKey;
} SaveDataCommit;
typedef struct {
    u8 pad_0[0xa2];
    u8 magic;
    u8 seenBits[6];
    u8 expansionPak;
    u8 pad_aa[2];
    s32 nabooKey;
} SaveDataUnlock;
typedef struct {
    u8 pad_0[0x23];
    u8 expansionPak;
    u8 pad_24[4];
    s32 nabooKey;
    u8 eepromError;
} GameInfoFlush;
typedef struct {
    u8 pad0[0x10];
#ifdef PC_PORT
    /* On N64 big-endian, bitfields pack MSB-first (highRes at bit 0, mono at bit 7);
     * on little-endian PC hosts, reverse declaration order so bit positions match. */
    u32 highRes : 1;
    u32 musicOff : 1;
    u32 sfxOff : 1;
    u32 speechOff : 1;
    u32 pad64 : 3;
    u32 mono : 1;
    u32 pad_hi : 24;
#else
    u32 pad_hi : 24;
    u32 mono : 1;
    u32 pad64 : 3;
    u32 speechOff : 1;
    u32 sfxOff : 1;
    u32 musicOff : 1;
    u32 highRes : 1;
#endif
    u8 pad14[0xC];
    u8 vol[3];
} GameInfoAudio;
typedef struct {
    u8 pad_0[0xc];
    s32 cheatFlags[1];
    s32 flags;
    u8 pad_14[0xc];
    u8 volumeMusic;
    u8 volumeEffects;
    u8 volumeSpeech;
    u8 expansionPak;
    u8 pad_24[8];
    u8 eepromError;
    u8 pad_2d[3];
} GameInfoInit;
typedef struct {
    u8 lives;
    u8 rank[1];
    u8 pad2[0xA];
    u8 medals[0x13];
    s8 missionsCompleted;
    u8 pad20;
    s8 isNewGame;
    u8 pad22[2];
    s8 ownerId;
} GameStateNew;
typedef struct {
    u8 level;
    u8 pad1[3];
    s8 saveSlot;
    u8 pad5[2];
    u8 pilotName[4];
    u8 padB;
    u32 cheatFlags[1];
    u8 pad10[8];
    u32 progressFlags;
} GameInfoNew;
typedef struct { u8 level; u8 craft; u8 difficulty; u8 secondaryWeapon; } GameInfoMission;
typedef struct { u8 pad[2]; u8 secondaryWeapon[1]; u8 secondaryAmmo[1]; u8 pad4; s8 goalsDone; s8 goalsHidden; s8 hudNumGoals; } GameStateMission;
typedef struct {
    u8 pilotName[4];
    u8 rank;
    u8 missionsCompleted;
    u8 medals[5];
    u8 pad_b;
    s32 progressFlags;
    u8 ownerId;
    u8 pad_11[3];
} SaveSlot;
typedef struct {
    u8 pad_0;
    u8 rank;
    u8 pad_2[0xa];
    u8 medals[0x13];
    u8 missionsCompleted;
    u8 pad_20[4];
    u8 ownerId;
} GameStateSave;
typedef struct {
    u8 pad_0[7];
    u8 pilotName[5];
    s32 cheatFlags;
} GameInfoSave;
typedef struct { u8 pad[6]; u8 bits[8]; } SaveSlotMedalUnpack;
typedef struct {
    u8 pad_0[6];
    u8 medals[5];
} SaveSlotMedalPack;
typedef struct {
    u8 pad_0[0x10];
    u8 ownerId;
    u8 pad_11[3];
} SaveSlotUid;
typedef struct {
    u8 ownerId;
    u8 pad_1[7];
} SaveScore;
typedef struct {
    u8 pad_0[0x14];
    SaveSlotUid slots[3];
    u8 pad_50[8];
    SaveScore scores[10];
} SaveDataUid;
typedef struct {
    u8 pad_0[0xc];
    s32 cheatFlags[1];
    s32 flags;
    u8 pad_14[0xf];
    u8 expansionPak;
} GameInfoDefaults;
typedef struct {
    u8 pad0[0x10];
#ifdef PC_PORT
    /* On N64 big-endian, bitfields pack MSB-first; reverse on little-endian PC hosts. */
    u32 pad10 : 2;
    u32 sfxOff : 1;
    u32 speechOff : 1;
    u32 noSubtitles : 1;
    u32 pad65 : 2;
    u32 mono : 1;
    u32 pad_hi : 24;
#else
    u32 pad_hi : 24;
    u32 mono : 1;
    u32 pad65 : 2;
    u32 noSubtitles : 1;
    u32 speechOff : 1;
    u32 sfxOff : 1;
    u32 pad10 : 2;
#endif
    u8 pad14[0xC];
    s8 volumeMusic;
    s8 volumeEffects;
    s8 volumeSpeech;
} GameInfoAudioDefaults;
typedef struct { u8 pad[0xA3]; u8 bits[32]; } SaveDataSeenBits;
typedef struct {
    u32 pad_0x00[3];
    u32 cheatFlags;
} GameInfoCheatFlags;
typedef struct {
    u8 pad_0[5];
    u8 missionsCompleted;
    u8 pad_6[0xe];
} SaveSlotWrite;
typedef struct {
    u8 pad_0[0x14];
    SaveSlotWrite slots[3];
    u8 slotUsedMask;
    u8 currentSlot;
} SaveDataWrite;
typedef struct {
    u8 pad_0[0x14];
    u8 demoIndex;
    u8 demoSet;
} GameInfoDemo;
typedef struct {
    u8 pad_0[0xa2];
    u8 magic;
    u8 pad_a3[6];
    u8 expansionPak;
    u8 pad_aa[2];
    s32 nabooKey;
} SaveDataFlush;
typedef struct {
    u8 pad_0[0x2c];
    u8 eepromError;
} GameInfoAsync;
typedef struct {
    u8 pad[7];
    u8 name0;
    u8 name1;
    u8 name2;
} GameInfoPilotInitials;
typedef struct {
    u8 name0;
    u8 name1;
    u8 name2;
    s8 mission;
    s16 packedScore;
    u8 ownerId;
    u8 pad7;
} HighScoreSetEntry;
typedef struct {
    u8 pad[0x52];
    HighScoreSetEntry arr[16];
} SaveDataHighScoreSet;
typedef struct { u8 pad[4]; u16 packedScore; u8 ownerId; u8 pad7; } HighScoreScoreEntry;
typedef struct { u8 pad[0x52]; HighScoreScoreEntry arr[16]; } SaveDataHighScoreRank;
typedef struct {
    u8 level;
    u8 craft;
    u8 difficulty;
    u8 secondaryWeapon;
    s8 saveSlot;
    u8 controlScheme;
    u8 language;
    u8 pilotName[4];
    u8 pad_0b;
    u32 cheatFlags[1];
    union {
        s32 flags;
        struct {
#ifdef PC_PORT
            /* On N64 big-endian, bitfields pack MSB-first; reverse on little-endian PC hosts
             * so bits overlap the same bit positions of s32 flags as retail N64. */
            u32 highRes : 1;
            u32 musicOff : 1;
            u32 sfxOff : 1;
            u32 speechOff : 1;
            u32 noSubtitles : 1;
            u32 pad65 : 2;
            u32 mono : 1;
            u32 pad_hi : 24;
#else
            u32 pad_hi : 24;
            u32 mono : 1;
            u32 pad65 : 2;
            u32 noSubtitles : 1;
            u32 speechOff : 1;
            u32 sfxOff : 1;
            u32 musicOff : 1;
            u32 highRes : 1;
#endif
        } bits;
    } opt;
    u8 demoIndex;
    u8 demoSet;
    u8 pad_16[2];
    u32 progressFlags[2];
    u8 vol[3];
    u8 expansionPak;
    u8 pad_24[4];
    s32 nabooKey;
    u8 eepromError;
    u8 pad_2d[3];
} GameInfoUnified;
typedef struct {
    s8 lives[1];
    u8 rank[1];
    u8 secondaryWeapon[1];
    u8 secondaryAmmo[1];
    u8 pad_04;
    s8 goalsDone;
    s8 goalsHidden;
    s8 hudNumGoals;
    u8 pad_08[4];
    u8 medals[0x13];
    u8 missionsCompleted;
    u8 pad_20;
    s8 isNewGame;
    u8 pad_22[2];
    u8 ownerId;
    u8 pad_25[3];
} GameStateUnified;
typedef struct {
    s32 flags;
    s32 cheatFlags;
    s32 progressFlags[2];
    u8 volumeMusic;
    u8 volumeEffects;
    u8 volumeSpeech;
    u8 controlScheme;
    SaveSlot slots[3];
    u8 slotUsedMask;
    u8 currentSlot;
    union {
        HighScoreEntry raw[10];
        HighScoreSetEntry entries[10];
        HighScoreScoreEntry scores[10];
    } hs;
    u8 magic;
    u8 seenBits[5];
    u8 language;
    u8 expansionPak;
    u8 pad_aa[2];
    s32 nabooKey;
} SettingsBlockUnified;

typedef struct {
    SaveSlot slots[3];
    u8 slotUsedMask;
    u8 currentSlot;
} SaveSlotsBlock;

extern u8 g_HighScoreRank;
extern u8 g_ProfileOwnerId;
extern u8 g_SavedExpansionPak;
extern s32 g_eeprom_async_task;
extern char g_CheatMessageBuf[];
extern u8 g_SaveSlotUsedMask;
extern u8 g_CurrentSaveSlot;
extern SaveSlot g_SaveSlotScratch;
extern s32 g_HighScoreTable;
extern SaveSlotsBlock g_SaveSlots;
extern u8 g_eeprom_async_busy;
extern u8 g_eeprom_needs_format;
extern u8 g_EepromSaveDisabled;
extern s32 g_GameThreadId;
extern u8 g_SaveMagicByte;
extern GameInfoUnified g_GameInfo;
extern GameStateUnified g_GameState;
extern SettingsBlockUnified g_SettingsBlock;
extern u8 g_MissionStats[0x10];
extern u32 g_SavedCheatFlags;
extern u32 g_PlayerCtrlFlags;

extern u8 Cheat_IsSavable(u8);
extern u8 pak_workbuf_write_gated_dispatch(s32, s32, s32, void *, void *, s32);
extern void speech_set_master_volume(u8);
extern void sndMasterVolume(u8, s32, s32, s32);
extern void sndOutputMode(u8);
extern u32 get_dslot_dev_base_offset(void);
extern s32 sprintf(char *, const char *, ...);
extern char *string_table_get(s32);
extern void save_highscore_reset_defaults(void);
extern void c_memcpy(void *, void *, s32);
extern s32 engine_task_alloc(u16, u32, u8, void *);
extern s32 engine_task_start(s32);
extern u8 get_disk_complete_flag(void);
extern u8 pak_workbuf_read_gated_dispatch(s32, s32, s32, void *, s32);
extern void * heap_alloc(u32, u16);
extern s32 drive_completion_release(s32, s32, void *, s32);
extern void * drive_sync_wait_result(s32);
extern void heap_free(void *);
extern s32 engine_task_destroy(s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u8 *name_table_entry_walk(void *, void *);
void save_options_commit(void);
void Save_ResetLives(void);
SaveSlot *save_slot_save(u8 slotIdx);
void save_medals_pack(SaveSlotMedalPack *dst, u8 *medals);
u8 save_alloc_slot_uid(void);
void save_slot_write(SaveSlotWrite *src, u8 slotIdx);
void eeprom_write_save_ctl(void);
void eeprom_async_request_write(void);
void eeprom_async_task_main(s32 *taskIdPtr);
void save_highscore_set_entry(u8 entryIdx, u16 packedMedals, u8 mission);
s32 save_highscore_weighted_score(u8 entryIdx);
s32 save_medals_weighted_score(u16 packedMedals);
s32 Craft_GetSecondaryAmmo(u8 craftType, u8 weaponType);

void save_highscore_submit(u8 mission) {
    u8 counts[3];
    HighScoreEntry swap_entry;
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
        if (g_SettingsBlock.hs.raw[i].data[6] == g_ProfileOwnerId) {
            idx = i;
            break;
        }
    }

    if (idx != -1) {
        save_highscore_set_entry((u8)idx, (u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)), mission);
    } else {
        for (i = 0; i < 10; i++) {
            if (score >= save_highscore_weighted_score((u8)i)) {
                for (j = 8; j >= i; j--) {
                    g_SettingsBlock.hs.raw[j + 1] = g_SettingsBlock.hs.raw[j];
                }
                save_highscore_set_entry((u8)i, (u16)((counts[1] << 5) | counts[0] | (counts[2] << 10)), mission);
                break;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (save_highscore_weighted_score((u8)i) < save_highscore_weighted_score((u8)j)) {
                swap_entry = g_SettingsBlock.hs.raw[i];
                g_SettingsBlock.hs.raw[i] = g_SettingsBlock.hs.raw[j];
                g_SettingsBlock.hs.raw[j] = swap_entry;
            }
        }
    }

    g_HighScoreRank = 0;
    for (i = 0; i < 10; i++) {
        if (g_SettingsBlock.hs.raw[i].data[6] == g_ProfileOwnerId) {
            g_HighScoreRank = (u8)(i + 1);
            break;
        }
    }
}

void save_options_load(void) {
    u8 i;
    g_GameInfo.opt.flags = g_SettingsBlock.flags;
    for (i = 0; i < 1; i++) {
        g_GameInfo.cheatFlags[i] = (g_GameInfo.cheatFlags[i] & ~0xAB) | (g_SettingsBlock.cheatFlags & 0xAB);
    }
    g_GameInfo.progressFlags[0] = 0;
    g_GameInfo.progressFlags[1] = 0;
    g_GameInfo.vol[0] = g_SettingsBlock.volumeMusic;
    g_GameInfo.vol[1] = g_SettingsBlock.volumeEffects;
    g_GameInfo.vol[2] = g_SettingsBlock.volumeSpeech;
    g_GameInfo.controlScheme = g_SettingsBlock.controlScheme;
    g_GameInfo.language = g_SettingsBlock.language;
    for (i = 0; i < 29; i++) {
        u32 mask;
        if (g_SettingsBlock.progressFlags[i >> 5] & (mask = 1 << (i & 31))) {
            if (Cheat_IsSavable(i) != 0) {
                g_GameInfo.progressFlags[i >> 5] |= mask;
            }
        }
    }
    if (g_GameInfo.expansionPak == 0) {
        g_GameInfo.opt.flags &= ~1;
        if (g_SavedExpansionPak == 1) {
            save_options_commit();
        }
    } else if (g_SavedExpansionPak == 0) {
        g_GameInfo.opt.flags |= 1;
        save_options_commit();
    }
}

static inline void save_flush(void) {
    u8 buf[0x10];
    g_SettingsBlock.magic = 0x6C;
    g_SettingsBlock.expansionPak = g_GameInfo.expansionPak;
    g_SettingsBlock.nabooKey = g_GameInfo.nabooKey;
    if (g_eeprom_async_task == -1) {
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
    } else {
        eeprom_async_request_write();
    }
}

void save_options_commit(void) {
    u8 i;
    g_SettingsBlock.flags = g_GameInfo.opt.flags;
    g_SettingsBlock.cheatFlags = g_GameInfo.cheatFlags[0] & 0xAB;
    g_SettingsBlock.progressFlags[0] = 0;
    g_SettingsBlock.progressFlags[1] = 0;
    g_SettingsBlock.volumeMusic = g_GameInfo.vol[0];
    g_SettingsBlock.volumeEffects = g_GameInfo.vol[1];
    g_SettingsBlock.volumeSpeech = g_GameInfo.vol[2];
    g_SettingsBlock.controlScheme = g_GameInfo.controlScheme;
    g_SettingsBlock.language = g_GameInfo.language;
    for (i = 0; i < 29; i++) {
        u32 mask;
        if (g_GameInfo.progressFlags[i >> 5] & (mask = 1 << (i & 31))) {
            if (Cheat_IsSavable(i) != 0) {
                g_SettingsBlock.progressFlags[i >> 5] |= mask;
            }
        }
    }
    save_flush();
}

void save_unlock_flag_set(u8 bitIdx) {
    u8 buf[0x10];
    if (((g_SettingsBlock.seenBits[bitIdx / 8] >> (bitIdx & 7)) & 1) == 0) {
        g_SettingsBlock.seenBits[bitIdx / 8] |= 1 << (bitIdx & 7);
        if (g_eeprom_async_task != -1) {
            engine_task_destroy(g_eeprom_async_task);
        }
        g_eeprom_async_task = -1;
        g_SettingsBlock.magic = 0x6C;
        g_SettingsBlock.expansionPak = g_GameInfo.expansionPak;
        g_SettingsBlock.nabooKey = g_GameInfo.nabooKey;
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
    }
}

void audio_options_apply(void) {
    u8 music = g_GameInfo.vol[0];
    u8 effects = g_GameInfo.vol[1];
    u8 speech = g_GameInfo.vol[2];
    g_GameInfo.opt.bits.musicOff = 0;
    g_GameInfo.opt.bits.sfxOff = 0;
    g_GameInfo.opt.bits.speechOff = 0;
    if (music == 0) g_GameInfo.opt.bits.musicOff = 1;
    if (effects == 0) g_GameInfo.opt.bits.sfxOff = 1;
    if (speech == 0) g_GameInfo.opt.bits.speechOff = 1;
    sndMasterVolume(music, 0, 1, 0);
    sndMasterVolume(effects, 0, 0, 1);
    speech_set_master_volume(speech);
    sndOutputMode(g_GameInfo.opt.bits.mono ? 0x80 : 0);
}

void save_game_ctx_init(void) {
    u8 i;
    mem_fill_byte_fast(&g_GameInfo, 0, 0x30);
    mem_fill_byte_fast(&g_GameState, 0, 0x28);
    mem_fill_byte_fast(g_MissionStats, 0, 0x10);
    g_GameInfo.opt.flags = 0x10;
    g_GameInfo.eepromError = 0;
    for (i = 0; i < 1; i++) {
        g_GameInfo.cheatFlags[i] = 0x19B;
    }
    g_GameInfo.expansionPak = (get_dslot_dev_base_offset() > 0x400000U);
    g_GameInfo.opt.flags &= ~1;
    if (g_GameInfo.expansionPak) {
        g_GameInfo.opt.flags |= 1;
    }
    g_GameInfo.vol[0] = 0x7F;
    g_GameInfo.vol[1] = 0x7F;
    g_GameInfo.vol[2] = 0x7F;
    g_GameInfo.opt.flags &= ~0x80;
    g_GameInfo.opt.flags &= ~0x04;
    g_GameInfo.opt.flags &= ~0x08;
    g_GameInfo.opt.flags |= 0x10;
}

char *Cheat_GetUnlockMessage(u8 which) {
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

void save_slot_new_game(char *pilotName, s8 slotIdx) {
    u32 i;
    Save_ResetLives();
    for (i = 0; i < 1; i++) {
        g_GameState.rank[i] = 0;
        name_table_entry_walk(&g_GameInfo.pilotName[i * 4], pilotName);
        g_GameInfo.cheatFlags[i] &= 0xFF8001FF;
    }
    g_GameState.missionsCompleted = 0;
    mem_fill_byte_fast(g_GameState.medals, 0, 0x13);
    g_GameInfo.level = 0;
    g_GameInfo.saveSlot = slotIdx;
    g_GameState.isNewGame = 1;
    if (g_GameInfo.progressFlags[0] & 0x01000000) {
        g_GameInfo.cheatFlags[0] |= 0x1FE00;
    }
    g_GameState.ownerId = save_alloc_slot_uid();
    save_slot_save(slotIdx);
}

void Save_ResetMission(void) {
    u32 i;
    for (i = 0; i < 1; i++) {
        g_GameState.secondaryWeapon[i] = g_GameInfo.secondaryWeapon;
        g_GameState.secondaryAmmo[i] = Craft_GetSecondaryAmmo(g_GameInfo.craft, g_GameInfo.secondaryWeapon);
    }
    g_GameState.goalsDone = 0;
    g_GameState.goalsHidden = 0;
    g_GameState.hudNumGoals = 0;
    mem_fill_byte_fast(g_MissionStats, 0, 0x10);
}

void Save_ResetLives(void) {
    u8 i;
    for (i = 0; i < 1; i++) {
        g_GameState.lives[i] = 3;
    }
}

SaveSlot *save_slot_save(u8 slotIdx) {
    name_table_entry_walk(&g_SaveSlotScratch, g_GameInfo.pilotName);
    g_SaveSlotScratch.rank = g_GameState.rank[0];
    g_SaveSlotScratch.missionsCompleted = g_GameState.missionsCompleted;
    g_SaveSlotScratch.progressFlags = g_GameInfo.cheatFlags[0] & 0x7FFE00;
    g_SaveSlotScratch.ownerId = g_GameState.ownerId;
    save_medals_pack((SaveSlotMedalPack *)&g_SaveSlotScratch, g_GameState.medals);
    save_slot_write((SaveSlotWrite *)&g_SaveSlotScratch, slotIdx);
    return &g_SaveSlotScratch;
}

void save_medals_unpack(SaveSlotMedalUnpack *src, u8 *medals) {
    u8 i;
    for (i = 0; i < 19; i++) {
        medals[i] = (src->bits[i >> 2] >> ((i & 3) * 2)) & 3;
    }
}

void save_medals_pack(SaveSlotMedalPack *dst, u8 *medals) {
    u8 i;
    for (i = 0; i < 5; i++) {
        dst->medals[i] = 0;
    }
    for (i = 0; i < 19; i++) {
        dst->medals[i >> 2] |= (medals[i] & 3) << ((i & 3) << 1);
    }
}

s32 *save_highscores_get_ptr(void) {
    return &g_HighScoreTable;
}

u8 save_alloc_slot_uid(void) {
    u8 id;
    u8 i;
    u8 used;
    for (id = 1; id < 255; id++) {
        used = 0;
        for (i = 0; i < 3; i++) {
            if (g_SettingsBlock.slots[i].ownerId == id) {
                used = 1;
                break;
            }
        }
        for (i = 0; i < 10; i++) {
            if (g_SettingsBlock.hs.scores[i].ownerId == id) {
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
    save_game_ctx_init();
    mem_fill_byte_fast(&g_SettingsBlock, 0, 0xB0);
    save_highscore_reset_defaults();
    eeprom_write_save_ctl();
    save_options_commit();
}

void game_options_reset_defaults(void) {
    u8 i;
    for (i = 0; i < 1; i++) {
        g_GameInfo.cheatFlags[i] = 0x19B;
    }
    g_GameInfo.expansionPak = (get_dslot_dev_base_offset() > 0x400000U);
    g_GameInfo.opt.flags &= ~1;
    if (g_GameInfo.expansionPak) {
        g_GameInfo.opt.flags |= 1;
    }
}

void audio_options_reset_defaults(void) {
    GameInfoUnified *p = &g_GameInfo;
    p->vol[0] = 0x7F;
    p->vol[1] = 0x7F;
    p->vol[2] = 0x7F;
    p->opt.bits.mono = 0;
    p->opt.bits.sfxOff = 0;
    p->opt.bits.speechOff = 0;
    p->opt.bits.noSubtitles = 1;
}

s32 save_unlock_flag_get(u32 bitIdx) {
    return ((s32)g_SettingsBlock.seenBits[(bitIdx & 0xFF) >> 3] >> (bitIdx & 7)) & 1;
}

void Cheat_SaveSessionFlags(void) {
    g_SavedCheatFlags = g_PlayerCtrlFlags & 0x7FFE00;
}

void Cheat_RestoreSessionFlags(void) {
    u32 v = g_GameInfo.cheatFlags[0];
    u32 a = v & 0x007FFE00;

    a &= g_SavedCheatFlags;
    g_GameInfo.cheatFlags[0] = a | (v & 0xFF8001FF);
}

void Cheat_NoteUnlock(u8 missionIdx) {
    if (missionIdx == 4) {
        g_GameInfo.cheatFlags[0] |= 0x1000;
    }
    if (missionIdx == 9) {
        g_GameInfo.cheatFlags[0] |= 0x400;
    }
}

void *save_slot_get_ptr(u8 slotIdx) {
    SaveSlot *slot;

    slot = &g_SaveSlots.slots[slotIdx];
    if (slot->missionsCompleted >= 0x11U) {
        slot->missionsCompleted = 0x10U;
    }
    return slot;
}

void save_slot_write(SaveSlotWrite *src, u8 slotIdx) {
    if (src->missionsCompleted > 16) {
        src->missionsCompleted = 16;
    }
    if (src != (SaveSlotWrite *)&g_SettingsBlock.slots[slotIdx]) {
        c_memcpy(&g_SettingsBlock.slots[slotIdx], src, sizeof(SaveSlotWrite));
    }
    g_SettingsBlock.currentSlot = slotIdx;
    g_SettingsBlock.slotUsedMask |= 1 << slotIdx;
    eeprom_write_save_ctl();
}

void save_slot_delete(u8 slotIdx) {
    SettingsBlockUnified *settings;
    s32 idx;

    idx = slotIdx;
    mem_fill_byte_fast(&g_SaveSlots.slots[idx], 0, sizeof(SaveSlot));
    settings = (SettingsBlockUnified *)((SaveSlot *)&g_SaveSlots - 1);
    settings->slotUsedMask &= ~(1 << idx);
    eeprom_write_save_ctl();
}

void eeprom_async_task_start(u8 priority) {
    s32 taskId;

    taskId = engine_task_alloc(4, 0x800, priority, &eeprom_async_task_main);
    g_eeprom_async_task = taskId;
    engine_task_start(taskId);
    g_eeprom_async_busy = 0;
}

void eeprom_async_task_stop(void) {
    if (g_eeprom_async_task != -1) {
        engine_task_destroy(g_eeprom_async_task);
    }
    g_eeprom_async_task = -1;
}

s32 Frontend_IsLowMemory(void) {
    return (get_disk_complete_flag() & 0xFF) == 1;
}

void Demo_NextIndex(void) {
    g_GameInfo.demoIndex = (g_GameInfo.demoIndex + 1) % 6;
    if (g_GameInfo.demoIndex == 5) {
        if (g_GameInfo.demoSet < 4) {
            g_GameInfo.demoSet++;
            g_GameInfo.demoIndex = 0;
        } else {
            g_GameInfo.demoSet = 0;
        }
    }
}

s32 eeprom_format_verify_cb(s32 errCode) {
    switch (errCode) {
    case PAK_SAVE_ERR_EXISTS:
    case PAK_SAVE_ERR_IO:
        return 1;
    case PAK_SAVE_ERR_DAMAGED:
        g_eeprom_needs_format = 1;
        return 2;
    default:
        return 0;
    }
}

s32 eeprom_read_save_ctl(void) {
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
    u8 buf[0x10];
    g_SettingsBlock.magic = 0x6C;
    g_SettingsBlock.expansionPak = g_GameInfo.expansionPak;
    g_SettingsBlock.nabooKey = g_GameInfo.nabooKey;
    if (g_eeprom_async_task == -1) {
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
    } else {
        eeprom_async_request_write();
    }
}

void eeprom_async_request_write(void) {
    void *reqBuf;

    reqBuf = heap_alloc(0x14, 0);
    mem_fill_byte_fast(reqBuf, 0, 0x14);
    drive_completion_release(g_GameThreadId, g_eeprom_async_task, reqBuf, 0);
}

void eeprom_async_task_main(s32 *taskIdPtr) {
    u8 buf[0x10];
    void *msg;
    mem_fill_byte_fast(buf, 0, 0x10);
    while (1) {
        msg = drive_sync_wait_result(*taskIdPtr);
        if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
        if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, &g_SettingsBlock, 0xB0) == 0) {
            g_GameInfo.eepromError = 1;
        }
        heap_free(msg);
    }
}

s32 eeprom_save_magic_invalid(void) {
    return g_SaveMagicByte != 0x6C;
}

void save_highscore_set_entry(u8 entryIdx, u16 packedMedals, u8 mission)
{
  u8 t;
  g_SettingsBlock.hs.entries[entryIdx & 0xFF].name0 = g_GameInfo.pilotName[0];
  g_SettingsBlock.hs.entries[entryIdx & 0xFF].name1 = g_GameInfo.pilotName[1];
  t = g_GameInfo.pilotName[2];
  g_SettingsBlock.hs.entries[entryIdx & 0xFF].mission = mission;
  g_SettingsBlock.hs.entries[entryIdx & 0xFF].packedScore = packedMedals;
 do { g_SettingsBlock.hs.entries[entryIdx & 0xFF].name2 = t; } while (0);
  g_SettingsBlock.hs.entries[entryIdx & 0xFF].ownerId = g_ProfileOwnerId;
}

s32 save_highscore_weighted_score(u8 entryIdx) {
    s32 score;
    score = save_medals_weighted_score(g_SettingsBlock.hs.scores[entryIdx & 0xFF].packedScore);
    if (g_SettingsBlock.hs.scores[entryIdx & 0xFF].ownerId == g_ProfileOwnerId) {
        score += 1;
    }
    return score;
}

s32 save_medals_weighted_score(u16 packedMedals) {
    return ((packedMedals & 0x1F) + (((packedMedals & 0xFFFF) >> 4) & 0x3E) + (((packedMedals & 0xFFFF) >> 8) & 0x7C)) * 2;
}

s32 Craft_GetSecondaryAmmo(u8 craftType, u8 weaponType) {
    s32 ammo;
    u32 craft;

    craft = craftType;
    ammo = 0;
    switch (craft) {
    case CRAFT_XWING:
        ammo = 6;
        if (weaponType != 1) {
            break;
        }
        /* fallthrough */
    case CRAFT_T16:
        ammo = 0xFF;
        break;
    case CRAFT_YWING:
        ammo = 0x14;
        break;
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        ammo = 6;
        break;
    case CRAFT_FALCON:
        ammo = 0xF;
        break;
    case CRAFT_AWING:
    case CRAFT_TIE:
        ammo = 8;
        break;
    case CRAFT_NABOO:
        ammo = 0xA;
        break;
    }
    return ammo;
}
