/* Merged Pure-C TU: main/engine/fx/asset_load (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 D_801288cc;
extern s32 D_801294f0;

void *Data_LoadResourceEx(s32 arg0, u16 arg1) {
    extern void *heap_alloc(u32, u32);
    extern s32 drive_ring_post_open(s32, s32, s32, s32, s32);
    extern u8 gsys_UnloadResource(s32, s32);
    extern u32 drive_entry_stored_size(s32, s32);
    extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, void *);

    u32 sz;
    void *buf;
    s32 h;
    sz = drive_entry_stored_size(D_801288cc, arg0);
    buf = heap_alloc(sz, arg1);
    h = drive_ring_post_open(D_801294f0, 0, D_801288cc, arg0, 0);
    drive_ring_post_read(D_801294f0, 0, h, 0, sz, buf);
    gsys_UnloadResource(D_801294f0, h);
    return buf;
}

s32 asset_load_file(s32 arg0) {
    extern s32 heap_alloc();
    extern s32 drive_ring_post_open();
    extern s32 gsys_UnloadResource();
    extern s32 drive_entry_stored_size();
    extern s32 drive_ring_post_read();

    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = drive_entry_stored_size(D_801288cc, arg0);
    temp_s2 = heap_alloc(temp_v0, 0);
    temp_v0_2 = drive_ring_post_open(D_801294f0, 0, D_801288cc, arg0, 0);
    drive_ring_post_read(D_801294f0, 0, temp_v0_2, 0, temp_v0, temp_s2);
    gsys_UnloadResource(D_801294f0, temp_v0_2);
    return temp_s2;
}
