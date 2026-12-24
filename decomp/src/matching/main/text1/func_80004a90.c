typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0xC];
    s32 result;
} DriveReply;

typedef struct {
    u8 pad0[0x10];
    DriveReply *reply;
    s32 task;
    s32 handle_idx;
} DriveRingReq;

typedef struct {
    u8 kind;
    u8 active;
    u16 seq;
    DriveRingReq *req;
    u8 pad8[0x40];
    void *buf48;
    u8 pad4c[0x28];
} DriveRingSlot;

typedef struct {
    u8 active;
    u8 pad1[0x17];
} DriveHandle;

extern void *func_80007654(s32);
extern void *func_800075f4(s32);
extern void func_800042fc(void *);
extern s32 func_800043c8(s32 *);
extern s32 func_80004494(u8 *);
extern void func_8000227c(void *);
extern s32 func_800076a8(s32, s32, DriveReply *, s32);
extern void func_800079dc(s32);

extern DriveRingSlot D_80102950[8];
extern DriveHandle D_801027b0[16];
extern s32 D_80102944;
extern s32 D_80102e30;
extern s32 D_80102e34;
extern s32 D_80102e38;
extern s32 D_80102e3c;
extern s32 D_80102e40;

void func_80004a90(s32 *arg0) {
    s32 i;
    u8 busy;
    s32 done;
    s32 open_handle;
    u8 read_status;

    for (i = 7; i >= 0; i--) {
        D_80102950[i].active = 0;
    }
    busy = 0;
    D_80102e34 = 0;
    D_80102e38 = 0;
    D_80102e40 = 8;
    D_80102e3c = 8;
    D_80102e30 = 0;

    while (1) {
        if (!busy) {
            busy = 1;
            func_800042fc(func_80007654(*arg0));
        } else {
            void *msg = func_800075f4(*arg0);
            if (msg != 0) {
                func_800042fc(msg);
                busy = 1;
            }
            {
                DriveRingSlot *slot = &D_80102950[D_80102e30];
                if (slot->active == 1) {
                    switch (slot->kind) {
                    case 0:
                        done = func_800043c8(&open_handle);
                        if ((u8)done == 1) {
                            slot->req->reply->result = open_handle;
                        }
                        break;
                    case 1:
                        done = 1;
                        D_801027b0[slot->req->handle_idx].active = 0;
                        break;
                    case 2:
                        done = func_80004494(&read_status);
                        if ((u8)done == 1) {
                            func_8000227c(slot->buf48);
                            slot->req->reply->result = read_status;
                        }
                        break;
                    }
                    if ((u8)done == 1) {
                        func_800076a8(D_80102944, slot->req->task, slot->req->reply, 1);
                        D_80102950[D_80102e30].active = 0;
                        D_80102e30 = (D_80102e30 + 1) % 8;
                        D_80102e40++;
                        D_80102e3c++;
                    }
                    if (D_80102950[D_80102e30].active == 0) {
                        busy = 0;
                    }
                }
            }
            func_800079dc(D_80102944);
        }
    }
}
