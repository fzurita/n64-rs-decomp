typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 name[0x18];
    s32 entry_state;
    u32 blob_off;
} DriveDirEntry;

typedef struct {
    u8 f0[0x20];
    u8 f20[0x20];
    void *image_buf;
    u32 blob_base;
    u32 node_count;
    u16 read_inhibit;
    u8 active;
    u8 pad4f;
} DriveSlot;

extern s32 func_80007e08(u8 *, u8 *);
extern void *func_800020c0(u32, s32);
extern s32 func_80003bb0(u32, void *, u32);
extern void func_80003d68(s32);
extern void func_8000227c(void *);

extern s32 D_80102930;
extern DriveDirEntry *D_80102664;
extern DriveSlot D_80102670[4];
extern u32 D_80102934;

s32 func_80004f24(u8 *arg0) {
    s32 i;
    s32 slot;
    u32 off;
    u32 *hdr;
    u32 d_off;
    u32 d_sz;
    void *buf;
    s32 req;
    u32 base;
    DriveSlot *ds;

    for (i = 0; i < D_80102930; i++) {
        if (func_80007e08(D_80102664[i].name, arg0) == 0) {
            break;
        }
    }
    off = D_80102664[i].blob_off;
    for (slot = 0; slot < 4; slot++) {
        if (D_80102670[slot].active == 0) {
            break;
        }
    }
    hdr = (u32 *)func_800020c0(8, 9);
    ds = &D_80102670[slot];
    if (D_80102664[i].entry_state == 0) {
        req = func_80003bb0(D_80102934 + off, hdr, 8);
        func_80003d68(req);
        d_off = hdr[0];
        d_sz = hdr[1] & 0x7FFFFFFF;
        func_8000227c(hdr);
        ds->image_buf = func_800020c0(d_sz, 9);
        ds->active = 1;
        ds->blob_base = D_80102934 + off;
        ds->f0[0] = 0;
        ds->f20[0] = 0;
        ds->node_count = d_sz >> 5;
        ds->read_inhibit = 0;
        req = func_80003bb0(D_80102934 + off + d_off, ds->image_buf, d_sz);
        func_80003d68(req);
    }
    return slot;
}
