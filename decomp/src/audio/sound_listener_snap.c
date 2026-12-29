#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad_00[0x4C];
    Vec3f pos;
} ListenerCam;

extern F5_PTR_CELL(ListenerCam) g_ViewCamera;
extern Vec3f g_listener_prev_pos;
extern Vec3f g_listener_pos;

void sound_listener_snap_to_camera(void) {
    f32 x;
    f32 y;
    f32 z;

    x = F5_PTR_GET(g_ViewCamera, ListenerCam)->pos.x;
    g_listener_prev_pos.x = x;
    g_listener_pos.x = x;
    y = F5_PTR_GET(g_ViewCamera, ListenerCam)->pos.y;
    g_listener_prev_pos.y = y;
    g_listener_pos.y = y;
    z = F5_PTR_GET(g_ViewCamera, ListenerCam)->pos.z;
    g_listener_prev_pos.z = z;
    g_listener_pos.z = z;
}
