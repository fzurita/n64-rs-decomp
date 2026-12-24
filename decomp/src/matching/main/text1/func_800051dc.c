typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x4E];
    u8 active;
    u8 pad4f;
} DriveSlot;

typedef struct {
    u16 op;
    u8 pad2[0xE];
    void *reply;
    s32 task;
    void *entry;
    s32 drive_idx;
    u16 flags;
    u16 pad22;
    u32 pad24;
} ResMsg;

typedef struct {
    u16 status;
    u16 pad2;
    u32 pad4;
    u32 pad8;
    s32 result;
    u32 pad10;
} DriveReply;

extern void *func_8000413c(s32, u8 *, s32);
extern DriveReply *func_80007654(s32);
extern s32 func_800076a8(s32, s32, ResMsg *, s32);
extern s32 func_800077a0(s32, DriveReply *);

extern DriveSlot D_80102670[4];
extern s32 D_80102944;
extern ResMsg D_80102cf0[];
extern s32 D_80102e38;
extern s32 D_80102e40;

static __inline__ void *find_drive_entry(s32 *drive_idx, u8 *name) {
    if (*drive_idx == -1) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (D_80102670[i].active) {
                void *ent = func_8000413c(i, name, 0);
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

s32 func_800051dc(s32 arg0, DriveReply *arg1, s32 arg2, u8 *arg3, u16 arg4) {
    DriveReply reply;
    void *ent;
    s32 idx;
    DriveReply *recv;

    ent = find_drive_entry(&arg2, arg3);
    if (ent == NULL) {
        return 0;
    }
    idx = D_80102e38;
    D_80102e38 = (D_80102e38 + 1) % 8;
    D_80102e40--;
    (&D_80102cf0[idx])->op = 0x8000;
    (&D_80102cf0[idx])->task = arg0;
    (&D_80102cf0[idx])->entry = ent;
    (&D_80102cf0[idx])->flags = arg4;
    (&D_80102cf0[idx])->drive_idx = arg2;
    if (arg1 == NULL) {
        (&D_80102cf0[idx])->reply = &reply;
        reply.status = 0x80FF;
        func_800076a8(arg0, D_80102944, &D_80102cf0[idx], 1);
        do {
            recv = func_80007654(arg0);
            if (recv->status == 0x80FF) {
                break;
            }
            func_800077a0(arg0, recv);
        } while (recv->status != 0x80FF);
        return recv->result;
    }
    arg1->status = 0xFFFF;
    (&D_80102cf0[idx])->reply = arg1;
    func_800076a8(arg0, D_80102944, &D_80102cf0[idx], 1);
    return -1;
}
