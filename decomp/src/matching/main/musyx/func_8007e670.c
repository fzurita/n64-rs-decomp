#include "musyx_types.h"

typedef struct HW_VOICE_RS {
    u8 active;
    u8 pad_01[0x5F];
    u8 channel;
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS;

extern u16 D_80135284;
extern u32 D_80135378;
extern u32 D_8013527c;
extern u32 D_80135280;
extern u8 D_80135286;
extern u8 D_80135358;
extern u16 D_801352be;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern u32 D_801352c8[2];
extern u16 D_801352d0[2];
extern u32 D_801352d4;
extern void bzero(void *, s32);
extern void osWritebackDCache(void *, s32);

void func_8007e670(u16 count, u32 freq) {
    u16 i;

    D_80135284 = count;
    D_8013527c = D_80135280 = (u32)((void *(*)(u32, u32))D_80135378)(D_80135284 * sizeof(HW_VOICE_RS), 0);
    D_80135286 = 0;
    for (i = 0; i < D_80135284; i++) {
        ((HW_VOICE_RS *)D_80135280)[i].active = 0;
        ((HW_VOICE_RS *)D_80135280)[i].breakFlag = 0;
        ((HW_VOICE_RS *)D_80135280)[i].channel = 0xFF;
    }
    if (D_80135358 == 0) {
        D_801352be = (u16)((((f32)freq / 50.0f) / 192.0f) * 1.2f) + 1;
    } else {
        D_801352be = (u16)((((f32)freq / 25.0f) / 192.0f) * 1.2f) + 1;
    }
    D_801352c8[0] = (u32)SAL_MALLOC(msx_hw_hooks, D_801352be * 0xA10, 0);
    D_801352c8[1] = (u32)SAL_MALLOC(msx_hw_hooks, D_801352be * 0xA10, 0);
    D_801352d0[1] = 0;
    D_801352d0[0] = 0;
    D_801352d4 = (u32)SAL_MALLOC(msx_hw_hooks, 0x298, 0);
    bzero((void *)D_801352d4, 0x298);
    osWritebackDCache((void *)D_801352d4, 0x298);
}
