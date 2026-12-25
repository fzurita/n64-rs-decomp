/* Merged Pure-C TU: main/engine/fx/string_table (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u16 numLangs; u16 numStrings; u32 langOffset[6]; } TextHdr_8004cea0;
typedef struct { u8 pad[6]; u8 lang; } S1710_8004cea0;

extern s32 g_string_table_res_handle;
extern S1710_8004cea0 g_GameInfo;
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern TextHdr_8004cea0 g_string_table_hdr;
extern u16 g_string_table_count;

extern void *heap_alloc(u32, s32);
extern s32 drive_ring_post_open(s32, s32, s32, void *, s32);
extern s32 heap_free();

s32 string_table_load(void *arg0, s32 arg1) {
    extern u8 gsys_UnloadResource(s32, s32);
    extern u8 drive_ring_post_read(s32, s32, s32, u32, u32, void *);
    extern u8 *g_string_table_buf;
    extern void *g_string_table_aux_buf;
    extern u32 g_string_table_lang_offset;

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

s32 string_table_get(s32 arg0) {
    extern s32 g_string_table_buf;

    if ((arg0 >= 0) && (arg0 < (s32) g_string_table_count)) {
        return g_string_table_buf + (*(u16 *)(((arg0 * 2) + g_string_table_buf)));
    }
    return 0;
}

void string_table_free(void) {
    extern s32 gsys_UnloadResource();
    extern s32 g_string_table_buf;
    extern s32 g_string_table_aux_buf;

    if (g_string_table_buf != 0) {
        heap_free(g_string_table_buf);
    }
    if (g_string_table_aux_buf != 0) {
        heap_free(g_string_table_aux_buf);
    }
    if (g_string_table_res_handle != -1) {
        gsys_UnloadResource(g_GameThreadId, g_string_table_res_handle);
        g_string_table_res_handle = -1;
    }
    g_string_table_buf = 0;
    g_string_table_aux_buf = 0;
}

s32 TextRes_LoadSay(void *arg0) {
    return string_table_load(arg0, 1);
}

void TextRes_DecodeSay(s32 arg0) {
    extern u8 drive_ring_post_read(s32, s32, s32, s32, s32, u8 *);
    extern u16 *g_string_table_aux_buf;
    extern s32 g_string_table_lang_offset;
    extern u8 g_subtitleText[];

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

s32 *TextRes_GetSayString(void) {
    extern s32 g_subtitleText;

    return &g_subtitleText;
}
