typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct ResMsg {
    u16 type;
    u8 pad2[0xE];
    u16 *reply;
    s32 task;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} ResMsg;
extern u16 *func_80007654(s32);
extern s32 func_800076a8(s32, s32, ResMsg *, s32);
extern s32 func_800077a0(s32, u16 *);
extern void func_800079dc(s32);
extern u8 func_80007a9c(u16 *);
extern s32 D_80102944;
extern ResMsg D_80102cf0[];
extern s32 D_80102e38;
extern s32 D_80102e40;
s32 func_800055a0(s32 arg0, u16 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 reply[10];
    s32 idx;
    u16 *recv;

    idx = D_80102e38;
    D_80102e38 = (D_80102e38 + 1) % 8;
    D_80102e40--;
    (&D_80102cf0[idx])->type = 0x8002;
    (&D_80102cf0[idx])->task = arg0;
    (&D_80102cf0[idx])->f18 = arg2;
    (&D_80102cf0[idx])->f1c = arg3;
    (&D_80102cf0[idx])->f20 = arg4;
    (&D_80102cf0[idx])->f24 = arg5;
    if (arg1 == NULL) {
        (&D_80102cf0[idx])->reply = reply;
        reply[0] = 0x80FF;
        func_800076a8(arg0, D_80102944, &D_80102cf0[idx], 1);
        do {
            recv = func_80007654(arg0);
            if (*recv == 0x80FF) {
                break;
            }
            func_800077a0(arg0, recv);
        } while (*recv != 0x80FF);
        func_800079dc(arg0);
        return func_80007a9c(recv);
    }
    {
        s32 dst = D_80102944;
        *arg1 = 0xFFFF;
        (&D_80102cf0[idx])->reply = arg1;
        func_800076a8(arg0, dst, &D_80102cf0[idx], 1);
    }
    return 0;
}
