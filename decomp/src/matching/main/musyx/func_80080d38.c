#include "musyx_types.h"

extern u8 D_80135278;
extern u8 D_80135358;
extern u8 D_80135200;
extern u8 D_801351d0[];
extern u8 D_801351f0[];
extern u32 D_80135274;
extern u32 D_80135378;
extern u32 D_801351c0;
extern u8 D_80135010[];

extern void func_80081458(void);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(u32, void *, void *);
extern u32 func_80023ef0(u32);
extern void func_8007e280(void *);
extern void osCreateThread(void *, s32, DAEMON_FN_N64, void *, void *, s32);
extern void osStartThread(void *);
extern void func_80080ae4(u32 *, u16, u16, u8);

static __inline__ void hwSpawnDaemon_rs(u32 *frq) {
    D_80135200 = 1;
    osCreateMesgQueue(D_801351d0, D_801351f0, 4);
    osSetEventMesg(6, D_801351d0, &D_80135200);
    *frq = D_80135274 = func_80023ef0(*frq);
    D_801351c0 = (u32)((void *(*)(u32, u32))D_80135378)(0x400, 0x80);
    osCreateThread(D_80135010, 0, func_8007e280, NULL, (u8 *)D_801351c0 + 0x400, 122);
    osStartThread(D_80135010);
}

s32 func_80080d38(u32 *frq, u16 voices, u16 flags, u32 mode) {
    u8 n;

    D_80135278 = 0;
    func_80081458();
    D_80135358 = (mode >> 20) & 1;
    hwSpawnDaemon_rs(frq);
    if (mode & 0x10000) {
        n = 2;
    } else if (mode & 0x20000) {
        n = 3;
    } else if (mode & 0x40000) {
        n = 4;
    } else if (mode & 0x80000) {
        n = 0;
    } else {
        n = 1;
    }
    func_80080ae4(frq, voices, flags, n);
    return 0;
}
