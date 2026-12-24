typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 raw[0x18];
} MsgQ;

extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void osWritebackDCache(void *, u32);
extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);
extern u8 func_80005ff0(s32);
extern void func_800079dc(s32);

extern MsgQ D_801023d0[8];
extern MsgQ D_801024b0[8];
extern s32 D_80102580;
extern s32 D_80102598;
extern s32 D_8010259c;
extern u8 *D_801025a0[8];
extern u32 D_801025c0[8];
extern u32 D_801025e0[8];
extern u32 D_80102600[8];
extern u32 D_80102620[8];
extern u32 D_80102640[8];
extern volatile u8 D_80102660;
extern s32 D_80102944;
extern u32 D_80102e44;

static __inline__ u32 min_u32(u32 a, u32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

s32 func_80003bb0(u32 rom_addr, u8 *buf, u32 len) {
    s32 slot;
    u32 chunk;

    osRecvMesg(&D_80102580, NULL, 1);
    slot = D_80102598;
    D_80102598 = (slot + 1) % 8;
    D_801025a0[slot] = buf;
    D_801025c0[slot] = len;
    D_801025e0[slot] = rom_addr;
    D_80102620[slot] = len;
    D_80102600[slot] = 0;
    if (len <= D_80102e44) {
        chunk = len;
    } else {
        chunk = D_80102e44;
    }
    D_80102640[slot] = chunk;
    while (func_80005ff0(0) == 1) {
        func_800079dc(D_80102944);
    }
    D_80102660 = 0;
    osWritebackDCache(buf, chunk);
    osPiStartDma(&D_801023d0[slot], 0, 0, rom_addr, buf, chunk, &D_801024b0[slot]);
    D_80102660 = 1;
    D_8010259c--;
    osSendMesg(&D_80102580, (void *)1, 1);
    return slot;
}
