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
extern u8 *g_string_table_buf;
extern u16 *g_string_table_aux_buf;
extern u32 g_string_table_lang_offset;
extern u8 g_subtitleText[];

extern void *heap_alloc(u32, u16);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern void heap_free(void *);
extern u8 gsys_UnloadResource(s32, s32);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);

s32 string_table_load(void *arg0, s32 arg1) {
    s32 slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, arg0, 1);
    u32 size;
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, 0x1C, &g_string_table_hdr);
    g_string_table_count = g_string_table_hdr.numStrings;
    if (g_GameInfo.lang >= g_string_table_hdr.numLangs) {
        g_GameInfo.lang = 0;
    }
    if (!(arg1 & 0xFF)) {
        u8 *p;
        u8 key;
        size = g_string_table_hdr.langOffset[g_GameInfo.lang + 1] - g_string_table_hdr.langOffset[g_GameInfo.lang];
        g_string_table_buf = heap_alloc(size, 0);
        drive_ring_post_read(g_GameThreadId, 0, slot, g_string_table_hdr.langOffset[g_GameInfo.lang], size, g_string_table_buf);
        gsys_UnloadResource(g_GameThreadId, slot);
        p = g_string_table_buf + g_string_table_count * 2;
        key = 0xF5;
        size -= g_string_table_count * 2;
        for (; size != 0; size--, p++) {
            *p ^= key;
            key ^= *p;
        }
    } else {
        size = g_string_table_hdr.numStrings * 2;
        g_string_table_res_handle = slot;
        g_string_table_aux_buf = heap_alloc(size, 0);
        drive_ring_post_read(g_GameThreadId, 0, slot, g_string_table_hdr.langOffset[g_GameInfo.lang], size, g_string_table_aux_buf);
        g_string_table_lang_offset = g_string_table_hdr.langOffset[g_GameInfo.lang];
    }
    return 1;
}

s32 TextRes_LoadGame(void *arg0) {
    return string_table_load(arg0, 0);
}

char *string_table_get(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < (s32) g_string_table_count)) {
        u16 *offs = (u16 *)g_string_table_buf;
        return (char *)(g_string_table_buf + offs[arg0]);
    }
    return NULL;
}

void string_table_free(void) {
    if (g_string_table_buf != NULL) {
        heap_free(g_string_table_buf);
    }
    if (g_string_table_aux_buf != NULL) {
        heap_free(g_string_table_aux_buf);
    }
    if (g_string_table_res_handle != -1) {
        gsys_UnloadResource(g_GameThreadId, g_string_table_res_handle);
        g_string_table_res_handle = -1;
    }
    g_string_table_buf = NULL;
    g_string_table_aux_buf = NULL;
}

s32 TextRes_LoadSay(void *arg0) {
    return string_table_load(arg0, 1);
}

void TextRes_DecodeSay(s32 arg0) {
    u16 off = g_string_table_aux_buf[arg0];
    s32 len = g_string_table_aux_buf[arg0 + 1] - off;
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

u8 *TextRes_GetSayString(u16 arg0) {
    return g_subtitleText;
}
