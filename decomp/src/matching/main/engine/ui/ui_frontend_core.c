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

extern s32 D_80128850;
extern s32 D_801288cc;
extern s32 D_801294f0;

extern void func_8001d520(Tex_8004be50 *, void *);
extern s32 func_8001d728(u16);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern u32 drive_entry_size_field_select(s32, char *);
extern void c_memcpy(void *, void *, u32);
extern u32 func_8001cf94(void *, void **, void *, s32);
extern u8 func_8001d474(u16, Lock_8004bfc0 *);
extern void func_8004cc88(void *, void *);
extern u16 func_8001d794(u16);
extern void func_8001d62c(u16, u8, u8, s32);

void func_8004be50(f32 dt) {
    extern Anim_8004be50 *D_80128854;

    s32 n;
    Anim_8004be50 *a = D_80128854;
    for (n = D_80128850; n > 0; n--, a++) {
        if (a->flags & 0x4000) {
            u16 frame = a->framePos >> 8;
            a->framePos = (u32)((f32)a->framePos + (f32)a->speed * dt);
            if (frame != (a->framePos >> 8)) {
                Tex_8004be50 *tex;
                frame = (a->framePos >> 8) % a->numFrames;
                a->tex->f10 = func_8001d728(a->tex->f0);
                tex = a->tex;
                func_8001d520(tex, (u8 *)tex + ((tex->fC * frame) + 0x14));
            }
        }
    }
}

u16 func_8004bfc0(char *matName, char *resName) {
    extern void *func_800020c0(u32, s32);
    extern void heap_free(void *);
    extern u16 func_8001cda4(char *);
    extern Anim_8004bfc0 *D_80128854;

    u16 mat = func_8001cda4(matName);
    Lock_8004bfc0 lock;
    u16 slot;
    Anim_8004bfc0 *ta;
    u32 len, size;
    Rec_8004bfc0 *data, *rec;
    u8 *end;
    s32 res, i;
    if (mat == 0xFFFF) return 0xFFFF;
    if (!func_8001d474(mat, &lock)) return 0xFFFF;
    slot = 0;
    while ((s32)slot < D_80128850 && (D_80128854[slot].flags & 0x8000)) {
        slot++;
    }
    if ((s32)slot >= D_80128850) return 0xFFFF;
    ta = &D_80128854[slot];
    ta->flags = 0x8000;
    ta->speed = 0;
    ta->framePos = 0;
    len = drive_entry_stored_size(D_801288cc, resName);
    data = func_800020c0(len, 0);
    size = drive_entry_size_field_select(D_801288cc, resName);
    res = func_800051dc(D_801294f0, 0, D_801288cc, resName, 0);
    func_800055a0(D_801294f0, 0, res, 0, size, data);
    gsys_UnloadResource(D_801294f0, res);
    rec = data;
    ta->numFrames = 0;
    end = (u8 *)data + size;
    while ((u32)(end - (u8 *)rec) > 0x10) {
        rec = (Rec_8004bfc0 *)(((u32)((u8 *)rec + rec->size) + 7) & ~3);
        ta->numFrames++;
    }
    ta->buf = func_800020c0(ta->numFrames * lock.bufferSize + 0x14, 0);
    c_memcpy(ta->buf, &lock, 0x14);
    rec = data;
    for (i = 0; i < ta->numFrames; i++) {
        void *dst;
        func_8004cc88(&rec->hdr, &rec->hdr);
        dst = (u8 *)ta->buf + (lock.bufferSize * i + 0x14);
        func_8001cf94(ta->buf, &dst, &rec->hdr, rec->unk24);
        rec = (Rec_8004bfc0 *)(((u32)((u8 *)rec + rec->size) + 7) & ~3);
    }
    heap_free(data);
    return slot;
}

void func_8004c218(s32 arg0) {
    extern void *func_800020c0(s32, s32);
    extern S_8004c218 *D_80128854;

    s32 i;
    D_80128850 = arg0;
    D_80128854 = func_800020c0(arg0 * 0x1C, 0);
    for (i = 0; i < arg0; i++) {
        D_80128854[i].unk6 = 0;
    }
}

void func_8004c27c(void) {
    extern s32 heap_free();
    extern s32 D_80128854;

    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
    if (D_80128850 > 0) {
        do {
            temp_a0 = (var_s0 * 0x10) + D_80128854;
            if ((*(u16 *)((s8 *)(temp_a0) + (6))) & 0x8000) {
                heap_free((*(s32 *)(temp_a0)));
            }
            var_s0 += 1;
        } while (var_s0 < D_80128850);
    }
    heap_free(D_80128854);
}

void func_8004c30c(u16 arg0, f32 arg1, u16 arg2) {
    extern Entry_8004c30c *D_80128854;

    if (arg0 < D_80128850) {
        D_80128854[arg0].speed = (u32)(arg1 * 256.0f);
        D_80128854[arg0].flags = arg2 | 0xC000;
    }
}

void func_8004c3a0(u16 arg0, f32 arg1) {
    extern Entry_8004c3a0 *D_80128854;

    if (arg0 < D_80128850) {
        D_80128854[arg0].unkC = (u32)(arg1 * 256.0f);
    }
}

u32 func_8004c418(u16 arg0) {
    extern s32 D_80128854;

    void *temp_a0;

    temp_a0 = (arg0 * 0x10) + D_80128854;
    return (u32) ((u32) (*(u32 *)((s8 *)(temp_a0) + (8))) >> 8) % (u32) (*(s16 *)((s8 *)(temp_a0) + (4)));
}

void func_8004c454(void) {
    extern S10_8004c454 D_80128860[8];

    s32 i;
    for (i = 7; i >= 0; i--) {
        D_80128860[i].unk4 = 0;
    }
}

u16 func_8004c47c(s32 arg0, s8 arg1, s8 arg2, f32 arg3, u16 arg4) {
    extern u16 func_8001cda4(s32);
    extern AnimSlot D_80128860[8];

    s32 i;
    AnimSlot *slot;

    for (i = 0, slot = D_80128860; i < 8; i++, slot++) {
        if (slot->flags == 0) {
            u16 tex = func_8001cda4(arg0);
            if (tex != 0xFFFF) {
                u16 h = func_8001d794(tex);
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

void func_8004c5c8(f32 arg0) {
    extern AnimSlot_u9 D_80128860[8];

    s32 i;
    AnimSlot_u9 *slot;

    for (i = 0, slot = D_80128860; i < 8; i++, slot++) {
        if (slot->flags != 0) {
            u16 acc = (u32)((f32)slot->accum + arg0 * (f32)slot->rate);
            slot->accum = acc;
            if (acc & 0xFF00) {
                do {
                    slot->accum -= 0x100;
                    func_8001d62c(slot->unk0, slot->unk2, slot->unk3, (slot->flags & 1) ? 1 : -1);
                } while (slot->accum & 0xFF00);
            }
        }
    }
}
