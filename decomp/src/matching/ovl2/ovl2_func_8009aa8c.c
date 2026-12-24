/* @rodata_f32 0x42820000=ovl2_D_800963cc 0x3df00000=ovl2_D_800963d0 0x42bb8000=ovl2_D_800963d4 */
#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u16 video_unk10;
    u16 video_width;
    u16 video_height;
    u16 video_unk16;
    u8 video_unk18;
    u8 pad19[3];
    s32 sound_freq;
    u8 sound_voices;
    u8 sound_unk21;
    u8 sound_channels;
    u8 pad23[5];
    u32 hal_flags28;
    u32 hal_unk2c;
    u32 hal_mem30;
    u32 hal_mem34;
    u32 hal_mem38;
    u16 hal_unk3c;
    u16 hal_unk3e;
    u16 borderTop;
    u16 borderBottom;
    u32 hal_flags44;
    u8 pad48[8];
} AppDescriptor;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} MemCfg;

typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[0xF];
    u8 flag23;
} GameState;

typedef struct {
    void *root;
    void *lights;
    void *bitmaps;
    void *backBitmaps;
    s32 width;
    s32 height;
    u32 centerX;
    u32 centerY;
    f32 fovDeg;
    f32 zNear;
    f32 zFar;
} HalView;

extern s32 func_80001ac8();
extern s32 func_80004f24();
extern u32 func_80012a50();
extern void c_memcpy();
extern s32 func_80035290();
extern s32 func_80035930();
extern s32 func_80037124();
extern void func_8004d080();
extern void func_8004d230();
extern void func_8004da40();
extern s32 func_80053e30();
extern void *func_80058fec();
extern void func_8005ae00();
extern AppDescriptor D_8002e4d0;
extern s32 ovl2_D_800963b8;
extern s32 ovl2_D_800963c0;
extern MemCfg ovl2_D_800a170c[][20];
extern AppDescriptor ovl2_D_800a1940;
extern u16 ovl2_D_800a1992;
extern u16 ovl2_D_800a1994;
extern u16 ovl2_D_800a1996;
extern u16 ovl2_D_800a1998;
extern void *ovl2_D_800a1adc;
extern void *ovl2_D_800a1ae0;
extern GameState D_80121710;
extern s32 D_801288cc;

void ovl2_func_8009aa8c(HalView *view, u8 level, u8 type) {
    AppDescriptor *app = &D_8002e4d0;

    c_memcpy(&ovl2_D_800a1940, app, sizeof(AppDescriptor));
    ovl2_D_800a1992 = 0x280;
    ovl2_D_800a1994 = 0xAA;
    ovl2_D_800a1992 = 0x140;
    ovl2_D_800a1994 = 0x154;
    ovl2_D_800a1998 = 0x46;
    if (level == 0x13) {
        ovl2_D_800a1994 = 0x1C0;
        ovl2_D_800a1998 = 0x10;
    }
    if (D_80121710.flags10 & 1) {
        ovl2_D_800a1992 = 0x190;
    }
    app->video_unk16 = 0x10;
    app->sound_voices = 0x10;
    app->sound_unk21 = 0xE;
    app->sound_channels = 7;
    app->sound_freq = 0x5622;
    app->video_unk18 = 2;
    ovl2_D_800a1996 = ovl2_D_800a1994 + ovl2_D_800a1998 * 2;
    app->borderTop = ovl2_D_800a1998;
    app->borderBottom = ovl2_D_800a1998;
    app->video_height = ovl2_D_800a1994;
    app->video_width = ovl2_D_800a1992;
    app->hal_flags44 = (ovl2_D_800a1996 >= 0xF1) ? 0x40 : 0;
    app->hal_mem34 = ovl2_D_800a170c[type][level].f6 << 10;
    app->hal_mem38 = ovl2_D_800a170c[type][level].f2 << 10;
    app->hal_mem30 = ovl2_D_800a170c[type][level].f4 << 10;
    app->hal_unk3e = ovl2_D_800a170c[type][level].f0;
    if (D_80121710.flag23 != 0) {
        app->hal_mem34 += 0x20000;
        app->hal_mem38 += 0x80000;
        app->hal_mem30 += 0x20000;
        app->hal_unk3e = 0x800;
        app->hal_unk3c = 0x800;
        app->hal_flags28 |= 0x40000;
    }
    func_80001ac8(&app->video_unk10, &app->hal_unk2c, &app->sound_freq);
    D_801288cc = func_80004f24(&ovl2_D_800963b8);
    func_80035290(2);
    func_80035930();
    func_80037124();
    func_80053e30();
    func_8005ae00();
    func_8004d080(&ovl2_D_800963c0);
    func_8004d230();
    func_8004da40(0, -4);
    view->lights = NULL;
    view->bitmaps = NULL;
    view->backBitmaps = NULL;
    view->width = ovl2_D_800a1992;
    view->height = ovl2_D_800a1994;
    view->centerX = ovl2_D_800a1992 >> 1;
    view->centerY = ovl2_D_800a1994 >> 1;
    view->fovDeg = 65.0f;
    view->zNear = 0.1171875f;
    view->zFar = 93.75f;
    func_80012a50(1);
    ovl2_D_800a1adc = func_80058fec(4);
    ovl2_D_800a1ae0 = func_80058fec(4);
}
