#include "types.h"

extern s32 g_ViewCamera;
extern f32 g_listener_prev_pos;
extern f32 g_listener_pos;
void sound_listener_snap_to_camera(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;

    temp_f0 = (*(f32 *)(F5_PTR(s8, g_ViewCamera) + (0x4C)));
    (*(f32 *)(&g_listener_prev_pos)) = temp_f0;
    (*(f32 *)(&g_listener_pos)) = temp_f0;
    temp_f0_2 = (*(f32 *)(F5_PTR(s8, g_ViewCamera) + (0x50)));
    (*(f32 *)((s8 *)(&g_listener_prev_pos) + (4))) = temp_f0_2;
    (*(f32 *)((s8 *)(&g_listener_pos) + (4))) = temp_f0_2;
    temp_f0_3 = (*(f32 *)(F5_PTR(s8, g_ViewCamera) + (0x54)));
    (*(f32 *)((s8 *)(&g_listener_prev_pos) + (8))) = temp_f0_3;
    (*(f32 *)((s8 *)(&g_listener_pos) + (8))) = temp_f0_3;
}
