#include "musyx_types.h"

extern SAL_HOOKS_N64 msx_hw_hooks;
extern u32 D_801352e8;
extern u32 D_801352ec;
extern u32 audio_node_list_head_pp;
extern u32 audio_node_alloc_cursor_pp;
extern u32 D_801352f0;
extern void osInvalDCache(void *, s32);

void func_8007ef84(s32 count) {
    s32 i;
    D_801352e8 = (u32)SAL_MALLOC(msx_hw_hooks, count * sizeof(SAMPLE_BLK_N64), 0);
    D_801352ec = (u32)SAL_MALLOC(msx_hw_hooks, count * 0x100, 0);
    osInvalDCache((u8 *)D_801352ec, count * 0x100);
    audio_node_list_head_pp = 0;
    audio_node_alloc_cursor_pp = D_801352e8;
    ((SAMPLE_BLK_N64 *)D_801352e8)[0].buf = (F5Ptr32)D_801352ec;
    ((SAMPLE_BLK_N64 *)D_801352e8)[0].prev = (F5Ptr32)0;
    for (i = 1; i < count; ++i) {
        ((SAMPLE_BLK_N64 *)D_801352e8)[i].prev = (F5Ptr32)&((SAMPLE_BLK_N64 *)D_801352e8)[i - 1];
        ((SAMPLE_BLK_N64 *)D_801352e8)[i - 1].next = (F5Ptr32)&((SAMPLE_BLK_N64 *)D_801352e8)[i];
        ((SAMPLE_BLK_N64 *)D_801352e8)[i].buf = (F5Ptr32)((u8 *)D_801352ec + i * 0x100);
    }
    D_801352f0 = 0;
    ((SAMPLE_BLK_N64 *)D_801352e8)[i - 1].next = (F5Ptr32)0;
}
