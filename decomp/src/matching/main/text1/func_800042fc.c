typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0;
    u8 kind;
} TaskArg;

typedef struct {
    u8 kind;
    u8 active;
    u16 seq;
    TaskArg *req;
    u16 flags;
    u8 padA[0x3E];
    u32 buf48;
    u8 pad4c[0x28];
} DriveRingSlot;

extern s32 D_80102e34;
extern s32 D_80102e3c;
extern DriveRingSlot D_80102950[8];

s32 func_800042fc(TaskArg *arg0) {
    s32 idx = D_80102e34;

    D_80102e34 = (D_80102e34 + 1) % 8;
    D_80102e3c--;
    D_80102950[idx].seq = 0;
    D_80102950[idx].req = arg0;
    D_80102950[idx].active = 1;
    switch (arg0->kind) {
    case 0:
        D_80102950[idx].kind = 0;
        break;
    case 1:
        D_80102950[idx].kind = 1;
        break;
    case 2:
        D_80102950[idx].kind = 2;
        D_80102950[idx].flags = 0;
        D_80102950[idx].buf48 = 0;
        break;
    }
    return 1;
}
