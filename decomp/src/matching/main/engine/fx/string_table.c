/* Merged Pure-C TU: main/engine/fx/string_table (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u16 numLangs; u16 numStrings; u32 langOffset[6]; } TextHdr_8004cea0;
typedef struct { u8 pad[6]; u8 lang; } S1710_8004cea0;

extern s32 D_80092d74;
extern S1710_8004cea0 D_80121710;
extern s32 D_801288cc;
extern s32 D_801294f0;
extern TextHdr_8004cea0 D_80129a30;
extern u16 D_80129a4c;

extern void *heap_alloc(u32, s32);
extern s32 drive_ring_post_open(s32, s32, s32, void *, s32);
extern s32 heap_free();

s32 string_table_load(void *arg0, s32 arg1) {
    extern u8 gsys_UnloadResource(s32, s32);
    extern u8 drive_ring_post_read(s32, s32, s32, u32, u32, void *);
    extern u8 *D_80092d70;
    extern void *D_80092d78;
    extern u32 D_80129a50;

    s32 slot = drive_ring_post_open(D_801294f0, 0, D_801288cc, arg0, 1);
    u32 size;
    drive_ring_post_read(D_801294f0, 0, slot, 0, 0x1C, &D_80129a30);
    D_80129a4c = D_80129a30.numStrings;
    if (D_80121710.lang >= D_80129a30.numLangs) {
        D_80121710.lang = 0;
    }
    if (!(arg1 & 0xFF)) {
        u8 *p;
        u8 key;
        size = D_80129a30.langOffset[D_80121710.lang + 1] - D_80129a30.langOffset[D_80121710.lang];
        D_80092d70 = heap_alloc(size, 0);
        drive_ring_post_read(D_801294f0, 0, slot, D_80129a30.langOffset[D_80121710.lang], size, D_80092d70);
        gsys_UnloadResource(D_801294f0, slot);
        p = D_80092d70 + D_80129a4c * 2;
        key = 0xF5;
        size -= D_80129a4c * 2;
        for (; size != 0; size--, p++) {
            *p ^= key;
            key ^= *p;
        }
    } else {
        size = D_80129a30.numStrings * 2;
        D_80092d74 = slot;
        D_80092d78 = heap_alloc(size, 0);
        drive_ring_post_read(D_801294f0, 0, slot, D_80129a30.langOffset[D_80121710.lang], size, D_80092d78);
        D_80129a50 = D_80129a30.langOffset[D_80121710.lang];
    }
    return 1;
}

s32 TextRes_LoadGame(void *arg0) {
    return string_table_load(arg0, 0);
}

s32 string_table_get(s32 arg0) {
    extern s32 D_80092d70;

    if ((arg0 >= 0) && (arg0 < (s32) D_80129a4c)) {
        return D_80092d70 + (*(u16 *)(((arg0 * 2) + D_80092d70)));
    }
    return 0;
}

void string_table_free(void) {
    extern s32 gsys_UnloadResource();
    extern s32 D_80092d70;
    extern s32 D_80092d78;

    if (D_80092d70 != 0) {
        heap_free(D_80092d70);
    }
    if (D_80092d78 != 0) {
        heap_free(D_80092d78);
    }
    if (D_80092d74 != -1) {
        gsys_UnloadResource(D_801294f0, D_80092d74);
        D_80092d74 = -1;
    }
    D_80092d70 = 0;
    D_80092d78 = 0;
}

s32 TextRes_LoadSay(void *arg0) {
    return string_table_load(arg0, 1);
}

void TextRes_DecodeSay(s32 arg0) {
    extern u8 drive_ring_post_read(s32, s32, s32, s32, s32, u8 *);
    extern u16 *D_80092d78;
    extern s32 D_80129a50;
    extern u8 D_80129a60[];

    u16 off = D_80092d78[arg0];
    s32 len = D_80092d78[arg0 + 1] - off;
    u8 *p;
    u8 key;
    drive_ring_post_read(D_801294f0, 0, D_80092d74, D_80129a50 + off, len, D_80129a60);
    p = D_80129a60;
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
    extern s32 D_80129a60;

    return &D_80129a60;
}
