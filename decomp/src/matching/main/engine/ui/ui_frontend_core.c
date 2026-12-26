/* Merged Pure-C TU: main/engine/ui/ui_frontend_core (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u16 matIdx; u8 pad2[0xA]; s32 bufferSize; F5_PTR_CELL(void) texels; } HalTexLock;
typedef struct { F5_PTR_CELL(HalTexLock) tex; s16 numFrames; u16 flags; u32 framePos; u32 speed; } TexAnim;
typedef struct { u32 f0, f4, f8, bufferSize, f10; } HalTexLockRaw;
typedef struct { F5_PTR_CELL(void) buf; s16 numFrames; u16 flags; u32 framePos; u32 speed; } TexAnimLoadSlot;
typedef struct { s32 size; u32 hdr; u8 pad[0x1C]; F5_PTR_CELL(void) palette; } BitmapRes;
typedef struct { u8 pad[6]; s16 flags; u8 pad2[8]; } TexAnimInitSlot;
typedef struct { u8 pad[4]; s16 flags; u8 pad2[4]; } PalAnimClearSlot;
typedef struct {
    u16 tex;
    s8 first;
    s8 count;
    u16 flags;
    u16 rate;
    u16 accum;
} PalAnimSlot;
typedef struct {
    u16 tex;
    u8 first;
    u8 count;
    u16 flags;
    u16 rate;
    u16 accum;
} PalAnimUpdateSlot;

extern s32 g_texAnimCount;
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern F5_PTR_CELL(TexAnim) tanim_tab;
extern PalAnimUpdateSlot g_texAnims[8];

extern void *heap_alloc(u32, s32);
extern void heap_free(void *);
extern u16 hal_MaterialFind(const char *);

extern s32 hal_TexAnimUpload(void *, void *);
extern void *hal_MaterialLockTexels(u16);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern u32 drive_entry_size_field_select(s32, char *);
extern void c_memcpy(void *, void *, u32);
extern s32 hal_TexAnimConvertFrame(void *, void *, void *, void *);
extern u8 hal_TexAnimBegin(u16, HalTexLockRaw *);
extern void tex_hdr_relocate(void *, void *);
extern u16 hal_TexGetPalette(u16);
extern s32 hal_TexRotatePalette(u16, u8, u8, s8);

void TexAnim_Tick(f32 dt) {
    s32 n;
    TexAnim *a = F5_PTR_GET(tanim_tab, TexAnim);
    for (n = g_texAnimCount; n > 0; n--, a++) {
        if (a->flags & 0x4000) {
            u16 frame = a->framePos >> 8;
#ifdef PC_PORT
            /* PC_PORT: Guard against numFrames <= 0 and wrap framePos inside the
             * animation period so long play sessions or large dt spikes never wrap
             * u32 framePos or compute an out-of-bounds frame index. */
            if (a->numFrames <= 0) {
                continue;
            }
            {
                f32 nextPos = (f32)a->framePos + (f32)a->speed * dt;
                f32 period = (f32)((u32)a->numFrames << 8);
                while (nextPos >= period) {
                    nextPos -= period;
                }
                while (nextPos < 0.0f) {
                    nextPos += period;
                }
                a->framePos = (u32)nextPos;
            }
#else
            a->framePos = (u32)((f32)a->framePos + (f32)a->speed * dt);
#endif
            if (frame != (a->framePos >> 8)) {
                HalTexLock *tex;
                frame = (a->framePos >> 8) % a->numFrames;
                F5_PTR_SET(F5_PTR_GET(a->tex, HalTexLock)->texels, void, hal_MaterialLockTexels(F5_PTR_GET(a->tex, HalTexLock)->matIdx));
                tex = F5_PTR_GET(a->tex, HalTexLock);
                hal_TexAnimUpload(tex, (u8 *)tex + ((tex->bufferSize * frame) + 0x14));
            }
        }
    }
}

u16 TexAnim_Load(char *matName, char *resName) {
    u16 mat = hal_MaterialFind(matName);
    HalTexLockRaw lock;
    u16 slot;
    TexAnim *ta;
    u32 len, size;
    BitmapRes *data, *rec;
    u8 *end;
    s32 res, i;
    if (mat == 0xFFFF) return 0xFFFF;
    if (!hal_TexAnimBegin(mat, &lock)) return 0xFFFF;
    slot = 0;
    while ((s32)slot < g_texAnimCount && (F5_PTR_GET(tanim_tab, TexAnim)[slot].flags & 0x8000)) {
        slot++;
    }
    if ((s32)slot >= g_texAnimCount) return 0xFFFF;
    ta = &F5_PTR_GET(tanim_tab, TexAnim)[slot];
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
        rec = F5_PTR(BitmapRes, (F5_PTR_ADDR((u8 *)rec + rec->size) + 7) & ~3);
        ta->numFrames++;
    }
    F5_PTR_SET(ta->tex, HalTexLock, heap_alloc(ta->numFrames * lock.bufferSize + 0x14, 0));
    c_memcpy(F5_PTR_GET(ta->tex, HalTexLock), &lock, 0x14);
    rec = data;
    for (i = 0; i < ta->numFrames; i++) {
        void *dst;
        tex_hdr_relocate(&rec->hdr, &rec->hdr);
        dst = (u8 *)F5_PTR_GET(ta->tex, HalTexLock) + (lock.bufferSize * i + 0x14);
        hal_TexAnimConvertFrame(F5_PTR_GET(ta->tex, HalTexLock), &dst, &rec->hdr, F5_PTR_GET(rec->palette, void));
        rec = F5_PTR(BitmapRes, (F5_PTR_ADDR((u8 *)rec + rec->size) + 7) & ~3);
    }
    heap_free(data);
    return slot;
}

void TexAnim_Init(s32 arg0) {
    s32 i;
    g_texAnimCount = arg0;
    F5_PTR_SET(tanim_tab, TexAnim, heap_alloc(arg0 * 0x1C, 0));
    for (i = 0; i < arg0; i++) {
        F5_PTR_GET(tanim_tab, TexAnim)[i].flags = 0;
    }
}

void TexAnim_Shutdown(void) {
    s32 var_s0;

    var_s0 = 0;
    if (g_texAnimCount > 0) {
        do {
            if (F5_PTR_GET(tanim_tab, TexAnim)[var_s0].flags & 0x8000) {
                heap_free(F5_PTR_GET(F5_PTR_GET(tanim_tab, TexAnim)[var_s0].tex, HalTexLock));
            }
            var_s0 += 1;
        } while (var_s0 < g_texAnimCount);
    }
    heap_free(F5_PTR_GET(tanim_tab, TexAnim));
}

void TexAnim_Play(u16 arg0, f32 arg1, u16 arg2) {
    if (arg0 < g_texAnimCount) {
        F5_PTR_GET(tanim_tab, TexAnim)[arg0].speed = (u32)(arg1 * 256.0f);
        F5_PTR_GET(tanim_tab, TexAnim)[arg0].flags = arg2 | 0xC000;
    }
}

void TexAnim_SetSpeed(u16 arg0, f32 arg1) {
    if (arg0 < g_texAnimCount) {
        F5_PTR_GET(tanim_tab, TexAnim)[arg0].speed = (u32)(arg1 * 256.0f);
    }
}

u32 TexAnim_GetFrame(u16 arg0) {
    TexAnim *ta = F5_PTR(TexAnim, (arg0 * sizeof(TexAnim)) + F5_PTR_ADDR(F5_PTR_GET(tanim_tab, TexAnim)));
#ifdef PC_PORT
    /* PC_PORT: Prevent OOB slot lookup or divide-by-zero if numFrames == 0. */
    if ((s32)arg0 >= g_texAnimCount || ta->numFrames <= 0) {
        return 0;
    }
#endif
    return (u32)(ta->framePos >> 8) % (u32)ta->numFrames;
}

void TexAnim_ClearSlots(void) {
    s32 i;
    for (i = 7; i >= 0; i--) {
        g_texAnims[i].flags = 0;
    }
}

u16 TexAnim_Add(const char *arg0, s8 arg1, s8 arg2, f32 arg3, u16 arg4) {
    s32 i;
    PalAnimSlot *slot;

    for (i = 0, slot = (PalAnimSlot *)g_texAnims; i < 8; i++, slot++) {
        if (slot->flags == 0) {
            u16 tex = hal_MaterialFind(arg0);
            if (tex != 0xFFFF) {
                u16 h = hal_TexGetPalette(tex);
                if (h != 0xFFFF) {
                    slot->tex = h;
                    slot->first = arg1;
                    slot->count = arg2;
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
    s32 i;
    PalAnimUpdateSlot *slot;

    for (i = 0, slot = g_texAnims; i < 8; i++, slot++) {
        if (slot->flags != 0) {
            u16 acc = (u32)((f32)slot->accum + arg0 * (f32)slot->rate);
            slot->accum = acc;
            if (acc & 0xFF00) {
                do {
                    slot->accum -= 0x100;
                    hal_TexRotatePalette(slot->tex, slot->first, slot->count, (slot->flags & 1) ? 1 : -1);
                } while (slot->accum & 0xFF00);
            }
        }
    }
}
