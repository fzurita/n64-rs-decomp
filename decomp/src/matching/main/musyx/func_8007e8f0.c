#include "musyx_types.h"

extern u8 D_80135358;
extern u16 D_80135290;
extern u32 D_80135294;
extern u32 D_80135378;
extern u32 voice_rt_tbl_pp;
extern u8 D_801352a0[];
extern u8 D_801352b8[];
extern volatile u8 D_801352bc;
extern u16 D_80095020[];
extern void osCreateMesgQueue(void *, void *, s32);
extern void func_8007ef84(s32);
extern void hwInitStreamCache(u16);

void func_8007e8f0(u16 unit_scale, u32 norm_input, u8 table_idx) {
    if (D_80135358 == 0) {
        D_80135290 = unit_scale * ((u16)(u32)((((f32)norm_input / 50.0f) * 1.2f) / 192.0f) + 1);
    } else {
        D_80135290 = unit_scale * ((u16)(u32)((((f32)norm_input / 25.0f) * 1.2f) / 192.0f) + 1);
    }
    D_80135294 = 0x310;
    D_80135294 = (u32)((f32)(D_80135290 * D_80135294) * 0.9f);
    D_80135294 = ((((D_80135294 + 0x3F) >> 6) * 40) + 0xF) & 0xFFF0;
    voice_rt_tbl_pp = (u32)((void *(*)(u32, u32))D_80135378)(D_80135290 * 0x18, 0);
    osCreateMesgQueue(D_801352a0, D_801352b8, 1);
    D_801352bc = 0;
    func_8007ef84(D_80135290);
    hwInitStreamCache(D_80095020[table_idx] * unit_scale);
}
