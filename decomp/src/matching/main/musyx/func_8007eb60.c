#include "musyx_types.h"

extern u16 *D_801352c4;
extern void *D_801352c0;
extern OSTASK_N64 D_80134fd0;
extern u8 func_8007a010[];
extern u8 func_8007a0e0[];
extern u8 aspF5MusyxTextStart[];
extern u8 D_80095ea0[];
extern void osWritebackDCache(void *, s32);
extern SAL_HOOKS_N64 msx_hw_hooks;
extern u8 D_801352bd;

void func_8007eb60(void) {
    u16 cnt = *D_801352c4;
    void *tbl = D_801352c0;
    if (cnt != 0) {
        D_80134fd0.type = 2;
        D_80134fd0.flags = 0;
        D_80134fd0.ucode_boot = (u32)func_8007a010;
        D_80134fd0.ucode_boot_size = (u32)(func_8007a0e0 - func_8007a010);
        D_80134fd0.ucode = (u32)aspF5MusyxTextStart;
        D_80134fd0.ucode_size = 0x1000;
        D_80134fd0.ucode_data = (u32)D_80095ea0;
        D_80134fd0.ucode_data_size = 0x800;
        D_80134fd0.data_ptr = (u32)tbl;
        D_80134fd0.data_size = cnt;
        osWritebackDCache(tbl, cnt * 2576);
        SAL_START_TASK(msx_hw_hooks, &D_80134fd0);
        D_801352bd = 1;
    }
}
