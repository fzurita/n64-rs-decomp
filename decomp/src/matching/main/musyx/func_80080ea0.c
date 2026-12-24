#include "musyx_types.h"

extern u8 D_80095660;
extern u16 D_8013527a;
extern volatile s16 D_80135312;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern void func_80080604(void);
extern u8 D_801352bd;
extern void osYieldThread(void);
extern u32 D_801352d8;
extern u32 D_801352e0;
extern volatile u8 D_801352bc;
extern u32 voice_rt_tbl_pp;
extern u32 D_801352ec;
extern u32 D_801352e8;
extern u32 msx_strm_blk_tbl;
extern u32 msx_strm_blk_buf;
extern u32 D_801352c8[2];
extern u32 D_80135280;
extern u32 D_801352d4;
extern u8 D_801351d0[];
extern void osSendMesg(void *, void *, s32);
extern u32 D_80135210;
extern u32 D_801351c0;

static __inline__ void hwFrameDone_rs(void) {
    D_80135312 = D_8013527a;
    while (D_80135312 > 0) {
    }
    SAL_FRAME_CB(msx_hw_hooks, func_80080604);
}

static __inline__ void hwYieldWait_rs(void) {
    if (D_801352bd != 0) {
        ((void (*)(void))msx_hw_hooks.pad_04[0])();
        osYieldThread();
        D_801352bd = 0;
    }
}

void func_80080ea0(void) {
    u8 exitMsg;

    if (D_80095660 != 0) {
        hwFrameDone_rs();
        hwYieldWait_rs();
        if (D_801352d8 != 0) {
            SAL_FREE(msx_hw_hooks, (void *)D_801352d8);
            D_801352d8 = 0;
        }
        if (D_801352e0 != 0) {
            SAL_FREE(msx_hw_hooks, (void *)D_801352e0);
        }
        while (D_801352bc != 0) {
        }
        SAL_FREE(msx_hw_hooks, (void *)voice_rt_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)D_801352ec);
        SAL_FREE(msx_hw_hooks, (void *)D_801352e8);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_tbl);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_buf);
        SAL_FREE(msx_hw_hooks, (void *)D_801352c8[0]);
        SAL_FREE(msx_hw_hooks, (void *)D_801352c8[1]);
        SAL_FREE(msx_hw_hooks, (void *)D_80135280);
        SAL_FREE(msx_hw_hooks, (void *)D_801352d4);
        exitMsg = 0xFF;
        osSendMesg(D_801351d0, &exitMsg, 1);
        SAL_FREE(msx_hw_hooks, (void *)D_80135210);
        SAL_FREE(msx_hw_hooks, (void *)D_801351c0);
    }
}
