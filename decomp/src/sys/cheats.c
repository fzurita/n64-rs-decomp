/* Merged Pure-C TU: main/text2/frontend/cheats (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum CheatApplyMode {
    CHEAT_MODE_ENABLE  = 0,
    CHEAT_MODE_DISABLE = 1
} CheatApplyMode;

typedef struct {
    u8 pad_0[0x18];
    s32 progressFlags[2];
} GameInfo;

extern GameInfo g_GameInfo;
extern s32 g_CheatCodeCrc[];
extern u8 g_CheatSavableList[];

extern void heap_free(void *);
extern u32 *heap_alloc(u32, s32);
u8 Cheat_IsSavable(u8 cheatIdx);
u32 crc32_hash_8bytes(u32 *table, u8 *data, u32 len);
u32 *crc32_table_build(void);

static inline s32 is_eq(s32 a, s32 b) { return a == b; }

s32 Cheat_Apply(s32 codePtr, u8 mode, u8 *outSavable) {
    void *tbl;
    s32 hash;
    u8 i;
    u8 enabled = 0;
    u8 found = 0;
    s32 ret;

    tbl = crc32_table_build();
    hash = crc32_hash_8bytes(tbl, F5_PTR(u8, codePtr), 8);
    for (i = 0; i < 29; i++) {
        if (is_eq(g_CheatCodeCrc[i], hash) == 1) {
            s32 bit;
            switch (mode) {
            case CHEAT_MODE_ENABLE:
                g_GameInfo.progressFlags[i >> 5] |= 1 << (i & 31);
                break;
            case CHEAT_MODE_DISABLE:
                g_GameInfo.progressFlags[i >> 5] &= ~(1 << (i & 31));
                break;
            default:
                break;
            }
            found = 1;
            bit = g_GameInfo.progressFlags[i >> 5] & (1 << (i & 31));
            enabled = (bit != 0);
            if (bit != 0 && i >= 7 && i < 19) {
                u8 j;
                for (j = 7; j < 19; j++) {
                    g_GameInfo.progressFlags[j >> 5] &= ~(1 << (j & 31));
                }
                g_GameInfo.progressFlags[i >> 5] |= 1 << (i & 31);
            }
            break;
        }
    }
    heap_free(tbl);
    *outSavable = 0;
    if (found) {
        if (Cheat_IsSavable(i) != 0) {
            *outSavable = 1;
        }
        if (i == 4) {
            found = 0;
        }
    }
    if (found) {
        if (enabled) {
            ret = 1;
        } else {
            ret = 2;
        }
    } else {
        ret = 0;
    }
    return ret;
}

u8 Cheat_IsSavable(u8 cheatIdx) {
    u8 i = 0;
    while (1) {
        u8 c = g_CheatSavableList[i];
        if (c == 0xFF) {
            return 0;
        }
        if (c == cheatIdx) {
            return 1;
        }
        i++;
    }
}

u32 crc32_hash_8bytes(u32 *table, u8 *data, u32 len) {
    u32 crc = 0xFAC5FAC5;
    u32 idx;
    for (idx = 0; idx < len; idx++) {
        crc = table[(crc ^ data[idx]) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}

u32 *crc32_table_build(void) {
    u32 *tbl = heap_alloc(0x400, 0);
    u32 i, j;
    for (i = 0; i < 256; i++) {
        u32 c = i;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c >>= 1;
            }
        }
        tbl[i] = c;
    }
    return tbl;
}
