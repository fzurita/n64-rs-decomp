typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 active;
    u8 pad1[0x253];
    f32 orient[12];
    u8 pad284[0x14];
    s32 timer;
    s32 timer2;
} Player_8004cdf0;
extern void hal_MtxIdentity(void *);
extern u8 g_PauseActive;
extern Player_8004cdf0 g_Players[1];
extern u8 g_PlayerDying;
extern u8 g_OpkgResetFlag;
extern u8 g_LoopResetFlag;
extern u8 g_LoopStateResetFlagB;
extern u8 g_PauseRequested;
extern u8 g_LoopStateResetFlagA;
void GameLoop_ResetPlayerState(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        hal_MtxIdentity(g_Players[i].orient);
        g_Players[i].active = 0;
        g_Players[i].timer = 0;
        g_Players[i].timer2 = 0;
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
