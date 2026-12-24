typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 transfer_size;
    s32 src_addr;
    void *dst_addr;
} SrcItem;

typedef struct {
    u32 size;
    s32 src_addr;
    void *dst_addr;
    void *tail_mq;
    u8 is_tail;
    u8 pad11[3];
} DriveRelayEntry;

extern u8 func_80005a6c(void);
extern s32 func_800076a8(s32, s32, void *, s32);

extern DriveRelayEntry D_80102ea0[256];
extern s32 D_801042a0;
extern s32 D_801042a4;
extern volatile s32 D_801042a8;
extern s32 D_801042ac;

s32 func_80005dcc(SrcItem *items, s32 count, void *tail_mq) {
    u8 msg[0x18];
    s32 i;
    s32 used;

    if (D_801042a0 >= D_801042a4) {
        used = D_801042a0 - D_801042a4;
    } else {
        used = D_801042a4 - D_801042a0;
    }
    if (used + count + 1 >= 0x100) {
        return 0;
    }
    if (func_80005a6c() == 2) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        D_80102ea0[D_801042a4].size = items->transfer_size;
        D_80102ea0[D_801042a4].src_addr = items->src_addr;
        D_80102ea0[D_801042a4].dst_addr = items->dst_addr;
        D_80102ea0[D_801042a4].is_tail = 0;
        D_801042a4 = (D_801042a4 + 1) % 256;
        items++;
    }
    D_80102ea0[D_801042a4].is_tail = 1;
    D_80102ea0[D_801042a4].tail_mq = tail_mq;
    D_801042a4 = (D_801042a4 + 1) % 256;

    if (func_80005a6c() == 0) {
        if (D_801042a0 != D_801042a4 && D_801042a8 == 0) {
            func_800076a8(D_801042ac, D_801042ac, msg, 0);
        }
    }
    return 1;
}
