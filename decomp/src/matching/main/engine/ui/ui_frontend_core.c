/* Merged Pure-C TU: main/engine/ui/ui_frontend_core (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u16 f0; u8 pad2[0xA]; s32 fC; s32 f10; } Tex_8004be50;
typedef struct { Tex_8004be50 *tex; s16 numFrames; u16 flags; u32 framePos; u32 speed; } Anim_8004be50;
typedef struct { u32 f0, f4, f8, bufferSize, f10; } Lock_8004bfc0;
typedef struct { void *buf; s16 numFrames; u16 flags; u32 framePos; u32 speed; } Anim_8004bfc0;
typedef struct { s32 size; u32 hdr; u8 pad[0x1C]; s32 unk24; } Rec_8004bfc0;
typedef struct { u8 pad[6]; s16 unk6; u8 pad2[8]; } S_8004c218;
typedef struct { u8 pad[6]; u16 flags; u32 pad2; u32 speed; } Entry_8004c30c;
typedef struct { u8 pad[0xC]; u32 unkC; } Entry_8004c3a0;
typedef struct { u8 pad[4]; s16 unk4; u8 pad2[4]; } S10_8004c454;
typedef struct {
    u16 unk0;
    s8 unk2;
    s8 unk3;
    u16 flags;
    u16 rate;
    u16 accum;
} AnimSlot;
typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u16 flags;
    u16 rate;
    u16 accum;
} AnimSlot_u9;

extern s32 g_texAnimCount;
extern s32 g_data_drive;
extern s32 g_GameThreadId;

extern void hal_TexAnimUpload(Tex_8004be50 *, void *);
extern s32 hal_MaterialLockTexels(u16);
extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, void *);
extern u32 drive_entry_size_field_select(s32, char *);
extern void c_memcpy(void *, void *, u32);
extern u32 hal_TexAnimConvertFrame(void *, void **, void *, s32);
extern u8 hal_TexAnimBegin(u16, Lock_8004bfc0 *);
extern void tex_hdr_relocate(void *, void *);
extern u16 hal_TexGetPalette(u16);
extern void hal_TexRotatePalette(u16, u8, u8, s32);

void TexAnim_Tick(f32 dt) {
    extern Anim_8004be50 *tanim_tab;

    s32 n;
    Anim_8004be50 *a = tanim_tab;
    for (n = g_texAnimCount; n > 0; n--, a++) {
        if (a->flags & 0x4000) {
            u16 frame = a->framePos >> 8;
            a->framePos = (u32)((f32)a->framePos + (f32)a->speed * dt);
            if (frame != (a->framePos >> 8)) {
                Tex_8004be50 *tex;
                frame = (a->framePos >> 8) % a->numFrames;
                a->tex->f10 = hal_MaterialLockTexels(a->tex->f0);
                tex = a->tex;
                hal_TexAnimUpload(tex, (u8 *)tex + ((tex->fC * frame) + 0x14));
            }
        }
    }
}

u16 TexAnim_Load(char *matName, char *resName) {
    extern void *heap_alloc(u32, s32);
    extern void heap_free(void *);
    extern u16 hal_MaterialFind(char *);
    extern Anim_8004bfc0 *tanim_tab;

    u16 mat = hal_MaterialFind(matName);
    Lock_8004bfc0 lock;
    u16 slot;
    Anim_8004bfc0 *ta;
    u32 len, size;
    Rec_8004bfc0 *data, *rec;
    u8 *end;
    s32 res, i;
    if (mat == 0xFFFF) return 0xFFFF;
    if (!hal_TexAnimBegin(mat, &lock)) return 0xFFFF;
    slot = 0;
    while ((s32)slot < g_texAnimCount && (tanim_tab[slot].flags & 0x8000)) {
        slot++;
    }
    if ((s32)slot >= g_texAnimCount) return 0xFFFF;
    ta = &tanim_tab[slot];
    ta->flags = 0x8000;
    ta->speed = 0;
    ta->framePos = 0;
    len = drive_entry_stored_size(g_data_drive, resName);
    data = heap_alloc(len, 0);
    size = drive_entry_size_field_select(g_data_drive, resName);
    res = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, resName, 0);
    drive_ring_post_read(g_GameThreadId, 0, res, 0, size, data);
    gsys_UnloadResource(g_GameThreadId, res);
    rec = data;
    ta->numFrames = 0;
    end = (u8 *)data + size;
    while ((u32)(end - (u8 *)rec) > 0x10) {
        rec = (Rec_8004bfc0 *)(((u32)((u8 *)rec + rec->size) + 7) & ~3);
        ta->numFrames++;
    }
    ta->buf = heap_alloc(ta->numFrames * lock.bufferSize + 0x14, 0);
    c_memcpy(ta->buf, &lock, 0x14);
    rec = data;
    for (i = 0; i < ta->numFrames; i++) {
        void *dst;
        tex_hdr_relocate(&rec->hdr, &rec->hdr);
        dst = (u8 *)ta->buf + (lock.bufferSize * i + 0x14);
        hal_TexAnimConvertFrame(ta->buf, &dst, &rec->hdr, rec->unk24);
        rec = (Rec_8004bfc0 *)(((u32)((u8 *)rec + rec->size) + 7) & ~3);
    }
    heap_free(data);
    return slot;
}

void TexAnim_Init(s32 arg0) {
    extern void *heap_alloc(s32, s32);
    extern S_8004c218 *tanim_tab;

    s32 i;
    g_texAnimCount = arg0;
    tanim_tab = heap_alloc(arg0 * 0x1C, 0);
    for (i = 0; i < arg0; i++) {
        tanim_tab[i].unk6 = 0;
    }
}

void TexAnim_Shutdown(void) {
    extern s32 heap_free();
    extern s32 tanim_tab;

    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
    if (g_texAnimCount > 0) {
        do {
            temp_a0 = (var_s0 * 0x10) + tanim_tab;
            if ((*(u16 *)((s8 *)(temp_a0) + (6))) & 0x8000) {
                heap_free((*(s32 *)(temp_a0)));
            }
            var_s0 += 1;
        } while (var_s0 < g_texAnimCount);
    }
    heap_free(tanim_tab);
}

void TexAnim_Play(u16 arg0, f32 arg1, u16 arg2) {
    extern Entry_8004c30c *tanim_tab;

    if (arg0 < g_texAnimCount) {
        tanim_tab[arg0].speed = (u32)(arg1 * 256.0f);
        tanim_tab[arg0].flags = arg2 | 0xC000;
    }
}

void TexAnim_SetSpeed(u16 arg0, f32 arg1) {
    extern Entry_8004c3a0 *tanim_tab;

    if (arg0 < g_texAnimCount) {
        tanim_tab[arg0].unkC = (u32)(arg1 * 256.0f);
    }
}

u32 TexAnim_GetFrame(u16 arg0) {
    extern s32 tanim_tab;

    void *temp_a0;

    temp_a0 = (arg0 * 0x10) + tanim_tab;
    return (u32) ((u32) (*(u32 *)((s8 *)(temp_a0) + (8))) >> 8) % (u32) (*(s16 *)((s8 *)(temp_a0) + (4)));
}

void TexAnim_ClearSlots(void) {
    extern S10_8004c454 g_texAnims[8];

    s32 i;
    for (i = 7; i >= 0; i--) {
        g_texAnims[i].unk4 = 0;
    }
}

u16 TexAnim_Add(s32 arg0, s8 arg1, s8 arg2, f32 arg3, u16 arg4) {
    extern u16 hal_MaterialFind(s32);
    extern AnimSlot g_texAnims[8];

    s32 i;
    AnimSlot *slot;

    for (i = 0, slot = g_texAnims; i < 8; i++, slot++) {
        if (slot->flags == 0) {
            u16 tex = hal_MaterialFind(arg0);
            if (tex != 0xFFFF) {
                u16 h = hal_TexGetPalette(tex);
                if (h != 0xFFFF) {
                    slot->unk0 = h;
                    slot->unk2 = arg1;
                    slot->unk3 = arg2;
                    slot->rate = (u32)(arg3 * 256.0f);
                    slot->accum = 0;
                    slot->flags = arg4;
                    return i;
                }
            }
        }
    }
    return 0xFFFF;
}

void TexAnim_Update(f32 arg0) {
    extern AnimSlot_u9 g_texAnims[8];

    s32 i;
    AnimSlot_u9 *slot;

    for (i = 0, slot = g_texAnims; i < 8; i++, slot++) {
        if (slot->flags != 0) {
            u16 acc = (u32)((f32)slot->accum + arg0 * (f32)slot->rate);
            slot->accum = acc;
            if (acc & 0xFF00) {
                do {
                    slot->accum -= 0x100;
                    hal_TexRotatePalette(slot->unk0, slot->unk2, slot->unk3, (slot->flags & 1) ? 1 : -1);
                } while (slot->accum & 0xFF00);
            }
        }
    }
}
