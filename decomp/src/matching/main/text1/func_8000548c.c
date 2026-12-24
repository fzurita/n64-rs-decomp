typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 file_off;
    u32 uncomp_size;
    u32 stored_size;
    u8 flags;
} DirNode;

typedef struct {
    u8 pad0[0x4C];
    u16 read_inhibit;
    u8 active;
    u8 pad4f;
} DriveSlot;

extern DirNode *func_8000413c(s32, u8 *, s32);
extern DriveSlot D_80102670[4];

static __inline__ DirNode *find_drive_entry(s32 *drive_idx, u8 *name) {
    if (*drive_idx == -1) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (D_80102670[i].active) {
                DirNode *ent = func_8000413c(i, name, 0);
                if (ent != NULL) {
                    *drive_idx = i;
                    return ent;
                }
            }
        }
        return NULL;
    }
    return func_8000413c(*drive_idx, name, 0);
}

u32 func_8000548c(s32 drive_idx, u8 *name) {
    DirNode *ent = find_drive_entry(&drive_idx, name);
    u32 pad;
    if (ent == NULL) {
        return 0;
    }
    pad = 0;
    if (D_80102670[drive_idx].read_inhibit != 0) {
        if (ent->stored_size != 0xFFFFFFFFU) {
            pad = ((ent->flags & 0x44) == 0) << 6;
        }
    }
    if (!(ent->flags & 4)) {
        return ent->uncomp_size + pad;
    }
    return ent->stored_size + pad;
}
