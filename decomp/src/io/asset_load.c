/* Merged Pure-C TU: main/engine/fx/asset_load (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_data_drive;
extern s32 g_GameThreadId;

extern void *heap_alloc(u32, u16);
extern s32 drive_ring_post_open(s32, void *, s32, const char *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, const char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);

void *Data_LoadResourceEx(const char *path, u16 allocFlags) {
    u32 sz;
    void *buf;
    s32 h;
    sz = drive_entry_stored_size(g_data_drive, path);
    buf = heap_alloc(sz, allocFlags);
    h = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
    drive_ring_post_read(g_GameThreadId, 0, h, 0, sz, buf);
    gsys_UnloadResource(g_GameThreadId, h);
    return buf;
}

void *asset_load_file(const char *path) {
    void *buf;
    u32 size;
    s32 handle;

    size = drive_entry_stored_size(g_data_drive, path);
    buf = heap_alloc(size, 0);
    handle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
    drive_ring_post_read(g_GameThreadId, 0, handle, 0, size, buf);
    gsys_UnloadResource(g_GameThreadId, handle);
    return buf;
}
