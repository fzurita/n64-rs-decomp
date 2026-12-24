typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 active;
    u8 pad1[3];
    u32 file;
    u32 f8;
    u16 flags;
    u16 pad_e;
    u32 slot_idx;
    u32 f14;
} DriveHandle;

typedef struct {
    u8 pad0[0x18];
    u32 entry;
    u32 drive_idx;
    u16 flags;
} DriveRingReq;

typedef struct {
    u8 pad0[4];
    DriveRingReq *req;
    u8 pad8[0x6C];
} DriveRingSlot;

extern DriveHandle D_801027b0[16];
extern DriveRingSlot D_80102950[8];
extern s32 D_80102e30;

s32 func_800043c8(s32 *arg0) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_801027b0[i].active == 0) {
            break;
        }
    }
    if (D_801027b0[i].active == 0) {
        D_801027b0[i].active = 1;
        D_801027b0[i].file = D_80102950[D_80102e30].req->entry;
        D_801027b0[i].flags = D_80102950[D_80102e30].req->flags;
        D_801027b0[i].f8 = 0;
        D_801027b0[i].slot_idx = D_80102950[D_80102e30].req->drive_idx;
        D_801027b0[i].f14 = 0;
        *arg0 = i;
    }
    return 1;
}
