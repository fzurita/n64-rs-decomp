#include "types.h"
#include "rs_types.h"

extern void hal_MtxIdentity(void *);
extern u8 g_PauseActive;
extern PlayerEntry g_Players[1];
extern u8 g_PlayerDying;
extern u8 g_OpkgResetFlag;
extern u8 g_LoopResetFlag;
extern u8 g_LoopStateResetFlagB;
extern u8 g_PauseRequested;
extern u8 g_LoopStateResetFlagA;

void GameLoop_ResetPlayerState(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        hal_MtxIdentity((u8 *)&g_Players[i] + ((u8 *)&g_Players[0].craft.orient - (u8 *)&g_Players[0]));
        g_Players[i].active = 0;
        g_Players[i].craft.ctrlSlot = 0;
        g_Players[i].craft.ctrlConfig = 0;
    }
    g_Players[0].active = 1;
    g_PauseActive = 0;
    g_LoopResetFlag = 0;
    g_PauseRequested = 0;
    g_PlayerDying = 0;
    g_OpkgResetFlag = 0;
    g_LoopStateResetFlagA = 0;
    g_LoopStateResetFlagB = 0;
}
