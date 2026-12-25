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

extern s32 D_801298ec;
extern f32 D_8012a6b0;
extern f32 D_8012a6f8;
void sound_listener_snap_to_camera(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;

    temp_f0 = (*(f32 *)((s8 *)(D_801298ec) + (0x4C)));
    (*(f32 *)(&D_8012a6b0)) = temp_f0;
    (*(f32 *)(&D_8012a6f8)) = temp_f0;
    temp_f0_2 = (*(f32 *)((s8 *)(D_801298ec) + (0x50)));
    (*(f32 *)((s8 *)(&D_8012a6b0) + (4))) = temp_f0_2;
    (*(f32 *)((s8 *)(&D_8012a6f8) + (4))) = temp_f0_2;
    temp_f0_3 = (*(f32 *)((s8 *)(D_801298ec) + (0x54)));
    (*(f32 *)((s8 *)(&D_8012a6b0) + (8))) = temp_f0_3;
    (*(f32 *)((s8 *)(&D_8012a6f8) + (8))) = temp_f0_3;
}
