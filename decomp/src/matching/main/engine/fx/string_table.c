/* Merged Pure-C TU: main/engine/fx/string_table (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u16 numLangs; u16 numStrings; u32 langOffset[6]; } StringTableHdr;
typedef struct { u8 pad[6]; u8 lang; } GameInfoLang;

extern s32 g_string_table_res_handle;
extern GameInfoLang g_GameInfo;
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern StringTableHdr g_string_table_hdr;
extern u16 g_string_table_count;
extern F5_PTR_CELL(u8) g_string_table_buf;
extern F5_PTR_CELL(u16) g_string_table_aux_buf;
extern u32 g_string_table_lang_offset;
extern u8 g_subtitleText[];

extern void *heap_alloc(u32, u16);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern void heap_free(void *);
extern u8 gsys_UnloadResource(s32, s32);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);

s32 string_table_load(void *path, s32 isSay) {
    s32 slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 1);
    u32 size;
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, 0x1C, &g_string_table_hdr);
    g_string_table_count = g_string_table_hdr.numStrings;
    if (g_GameInfo.lang >= g_string_table_hdr.numLangs) {
        g_GameInfo.lang = 0;
    }
    if (!(isSay & 0xFF)) {
        u8 *p;
        u8 key;
        size = g_string_table_hdr.langOffset[g_GameInfo.lang + 1] - g_string_table_hdr.langOffset[g_GameInfo.lang];
        F5_PTR_SET(g_string_table_buf, u8, heap_alloc(size, 0));
        drive_ring_post_read(g_GameThreadId, 0, slot, g_string_table_hdr.langOffset[g_GameInfo.lang], size, F5_PTR_GET(g_string_table_buf, u8));
        gsys_UnloadResource(g_GameThreadId, slot);
        p = F5_PTR_GET(g_string_table_buf, u8) + g_string_table_count * 2;
        key = 0xF5;
        size -= g_string_table_count * 2;
        for (; size != 0; size--, p++) {
            *p ^= key;
            key ^= *p;
        }
    } else {
        size = g_string_table_hdr.numStrings * 2;
        g_string_table_res_handle = slot;
        F5_PTR_SET(g_string_table_aux_buf, u16, heap_alloc(size, 0));
        drive_ring_post_read(g_GameThreadId, 0, slot, g_string_table_hdr.langOffset[g_GameInfo.lang], size, F5_PTR_GET(g_string_table_aux_buf, u16));
        g_string_table_lang_offset = g_string_table_hdr.langOffset[g_GameInfo.lang];
    }
    return 1;
}

s32 TextRes_LoadGame(void *path) {
    return string_table_load(path, 0);
}

char *string_table_get(s32 index) {
    if ((index >= 0) && (index < (s32) g_string_table_count)) {
        u16 *offs = (u16 *)F5_PTR_GET(g_string_table_buf, u8);
        return (char *)(F5_PTR_GET(g_string_table_buf, u8) + offs[index]);
    }
    return NULL;
}

void string_table_free(void) {
    if (F5_PTR_GET(g_string_table_buf, u8) != NULL) {
        heap_free(F5_PTR_GET(g_string_table_buf, u8));
    }
    if (F5_PTR_GET(g_string_table_aux_buf, u16) != NULL) {
        heap_free(F5_PTR_GET(g_string_table_aux_buf, u16));
    }
    if (g_string_table_res_handle != -1) {
        gsys_UnloadResource(g_GameThreadId, g_string_table_res_handle);
        g_string_table_res_handle = -1;
    }
    F5_PTR_SET(g_string_table_buf, u8, NULL);
    F5_PTR_SET(g_string_table_aux_buf, u16, NULL);
}

s32 TextRes_LoadSay(void *path) {
    return string_table_load(path, 1);
}

void TextRes_DecodeSay(s32 index) {
    u16 off = F5_PTR_GET(g_string_table_aux_buf, u16)[index];
    s32 len = F5_PTR_GET(g_string_table_aux_buf, u16)[index + 1] - off;
    u8 *p;
    u8 key;
    drive_ring_post_read(g_GameThreadId, 0, g_string_table_res_handle, g_string_table_lang_offset + off, len, g_subtitleText);
    p = g_subtitleText;
    key = 0xF5;
    while (1) {
        u8 c = *p ^ key;
        key ^= c;
        if (c >= 'a' && c <= 'z') {
            c -= 0x20;
        }
        *p = c;
        if (c == 0) {
            break;
        }
        p++;
    }
}

u8 *TextRes_GetSayString(u16 index) {
    return g_subtitleText;
}
