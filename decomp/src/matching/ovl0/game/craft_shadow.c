/* Merged Pure-C TU: ovl0/game/craft_shadow (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    u8 f20[3];
    u8 f23;
} S_121710;
typedef struct { u16 f0; s8 f2; s8 f3; } Pad4;
typedef struct { f32 f0; s16 f4; s8 f6; s8 f7; } DemoHdr;
typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Struct6;
typedef struct {
    s32 f0;
    u16 f4;
    u8 f6;
    u8 f7;
} DemoFrame;
typedef struct {
    u16 f0;
    s8 f2;
    s8 f3;
    u16 f4;
} Struct6_u2;
typedef struct {
    s32 a;
    s32 b;
} Struct8;
typedef struct {
    u8 pad0[5];
    u8 ctrl_mode;
    u8 pad6[0x10 - 6];
    s32 flags;
} GameCfg;
typedef struct {
    u8 pad0[0x298];
    s32 f298;
    s32 f29C;
} PlayerEntry;
typedef struct {
    u16 buttons;
    s8 stick_x;
    s8 stick_y;
    u8 connected;
    u8 pad5;
} PadState;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0xF];
    u8 f23;
} S_80121710;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[6];
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    u8 f20[3];
} S_121710_u8;
typedef struct { u8 pad[0x10]; s32 f10; } S_121710_u9;

extern s32 g_DemoFrame;
extern s32 g_DemoSavedCheatFlags;
extern u8 g_DemoSavedVolume[3];
extern s32 g_LoopEvents;
extern u8 g_MissionResult;
extern u16 *g_CtrlDefaultBindings[];
extern u8 g_DemoSavedControlScheme;
extern u16 g_CtrlBindings[][18];
extern PlayerEntry g_Players[];
extern u8 g_GameInputLocked;
extern s32 g_LoopMode;
extern u32 g_GameInfoFlags;
extern f32 g_CtrlAxes[4][2];
extern s32 g_DemoSavedFlags;
extern s16 g_HudVariant;
extern u16 g_OpkgType;
extern const char *g_DemoNames[];

extern void Rand_Seed(s32);
extern void audio_options_apply(void);
extern f64 fabs(f64);
extern s32 sprintf(char *, const char *, ...);
extern void *asset_load_file(char *);

void Demo_SaveSettings(void) {
    extern DemoHdr *g_CurrentDemoData;
    extern S_121710 g_GameInfo;
    extern Pad4 g_PadStates;

    s32 oldC = g_GameInfo.fC;
    g_GameInfo.fC = 0x11B;
    g_DemoSavedCheatFlags = oldC;
    g_DemoSavedVolume[0] = g_GameInfo.f20[0];
    g_DemoSavedVolume[1] = g_GameInfo.f20[1];
    g_DemoSavedVolume[2] = g_GameInfo.f20[2];
    if (oldC & 0x01000000) {
        g_GameInfo.fC = 0x0100011B;
    }
    g_GameInfo.f10 = 0x10;
    if (g_GameInfo.f23 != 0) {
        g_GameInfo.f10 = 0x11;
    }
    g_GameInfo.f20[0] = 0x7F;
    g_GameInfo.f20[1] = 0x7F;
    g_GameInfo.f20[2] = 0x7F;
    audio_options_apply();
    Rand_Seed(1);
    g_DemoFrame = 0;
    g_PadStates.f2 = 0;
    g_PadStates.f3 = 0;
    g_PadStates.f0 = 0;
    g_CurrentDemoData->f6 = 0;
    g_CurrentDemoData->f7 = 0;
    g_CurrentDemoData->f4 = 0;
    g_CurrentDemoData->f0 = 0.033333335f;
}

void Demo_ReadFrame(s32 arg0, DemoFrame *arg1) {
    extern Struct6 g_PadStates[];

    if (g_DemoFrame == 0x348 || (g_PadStates[arg0].f0 != 0 && g_PadStates[arg0].f4 == 1)) {
        g_LoopEvents |= 1;
        if (g_PadStates[arg0].f0 != 0) {
            g_MissionResult = 5;
        } else {
            g_MissionResult = 4;
        }
    }
    if (g_DemoFrame < 0x384) {
        g_PadStates[arg0].f2 = arg1[g_DemoFrame].f6;
        g_PadStates[arg0].f3 = arg1[g_DemoFrame].f7;
        g_PadStates[arg0].f0 = arg1[g_DemoFrame].f4;
        g_DemoFrame++;
    } else {
        g_PadStates[arg0].f2 = 0;
        g_PadStates[arg0].f3 = 0;
        g_PadStates[arg0].f0 = 0;
    }
    g_PadStates[arg0].f4 = 1;
}

void Ctrl_ResetDevice(s32 arg0) {
    extern Struct8 g_CtrlAxisTimers[];
    extern s32 g_CtrlHeldTime[][16];
    extern u16 g_CtrlKeyLatch_ovl0[];
    extern Struct6_u2 g_CtrlPrevJoystick[];
    extern Struct6_u2 g_PadStates[];

    s32 i;
    u16 val;
    Struct6_u2 *b0 = g_PadStates;
    Struct6_u2 *p0 = &b0[arg0];
    Struct6_u2 *p1 = &g_CtrlPrevJoystick[arg0];

    p0->f2 = 0;
    p0->f3 = 0;
    p0->f0 = 0;
    val = g_CtrlKeyLatch_ovl0[arg0];
    p1->f2 = 0;
    p1->f3 = 0;
    p1->f0 = val;
    for (i = 0; i < 16; i++) {
        g_CtrlHeldTime[arg0][i] = 0;
    }
    g_CtrlAxisTimers[arg0].a = 0;
    g_CtrlAxisTimers[arg0].b = 0;
}

void shadow_system_init(void) {
    extern u16 g_CtrlKeyLatch_ovl0[];
    extern GameCfg g_GameInfo;

    s32 i;
    s32 j;
    u16 *src;

    if ((g_GameInfo.flags & 0x60) != 0) {
        g_DemoSavedControlScheme = g_GameInfo.ctrl_mode;
        g_GameInfo.ctrl_mode = 0;
    }
    for (i = 0; i < 4; i++) {
        s32 mode = g_GameInfo.ctrl_mode;
        g_CtrlKeyLatch_ovl0[i] = 0;
        Ctrl_ResetDevice(i);
        src = g_CtrlDefaultBindings[mode];
        for (j = 0; j < 18; j++) {
            g_CtrlBindings[i][j] = src[j];
        }
    }
    for (i = 0; i < 1; i++) {
        g_Players[i].f298 = 0;
        g_Players[i].f29C = 0x1D;
    }
}

static const char s_ro_demo_fmt[] = "demo/%s_DEM";

void Ctrl_Update(f32 dt) {
    extern s32 g_CurrentDemoData;
    extern PadState g_PadStates[4];
    extern PadState g_CtrlPrevJoystick[4];
    extern u16 g_CtrlKeyLatch_ovl0[4];
    extern f32 g_CtrlAxisTimers[4][2];
    extern f32 g_CtrlHeldTime[4][16];

    s32 i;
    s32 j;

    if (g_GameInputLocked != 0 || g_LoopMode == 7) {
        g_PadStates[0].stick_x = 0;
        g_PadStates[0].stick_y = 0;
        g_PadStates[0].buttons = 0;
    }
    if ((g_GameInfoFlags & 0x20) != 0) {
        Demo_ReadFrame(0, g_CurrentDemoData);
    }

    for (i = 0; i < 4; i++) {
        if (g_PadStates[i].connected == 1) {
            u16 raw = g_PadStates[i].buttons;
            g_PadStates[i].buttons = raw & ~(g_CtrlPrevJoystick[i].buttons & g_CtrlKeyLatch_ovl0[i]);
            g_CtrlPrevJoystick[i].buttons = raw;
            g_CtrlPrevJoystick[i].stick_x = g_PadStates[i].stick_x;
            g_CtrlPrevJoystick[i].stick_y = g_PadStates[i].stick_y;

            g_CtrlAxes[i][0] = (f32)g_PadStates[i].stick_x / 75.0f;
            if (g_CtrlAxes[i][0] > 1.0f) {
                g_CtrlAxes[i][0] = 1.0f;
            }
            if (g_CtrlAxes[i][0] < -1.0f) {
                g_CtrlAxes[i][0] = -1.0f;
            }
            if (fabs((f64)g_CtrlAxes[i][0]) < (f64)0.015f) {
                g_CtrlAxes[i][0] = 0.0f;
            }

            g_CtrlAxes[i][1] = (f32)g_PadStates[i].stick_y / 80.0f;
            if (g_CtrlAxes[i][1] > 1.0f) {
                g_CtrlAxes[i][1] = 1.0f;
            }
            if (g_CtrlAxes[i][1] < -1.0f) {
                g_CtrlAxes[i][1] = -1.0f;
            }
            if (fabs((f64)g_CtrlAxes[i][1]) < (f64)0.015f) {
                g_CtrlAxes[i][1] = 0.0f;
            }

            if (g_CtrlAxisTimers[i][0] > 0.0f) {
                g_CtrlAxisTimers[i][0] -= dt;
            }
            if (g_CtrlAxisTimers[i][1] > 0.0f) {
                g_CtrlAxisTimers[i][1] -= dt;
            }

            for (j = 0; j < 16; j++) {
                if (((raw >> j) & 1) != 0) {
                    g_CtrlHeldTime[i][j] += dt;
                } else {
                    g_CtrlHeldTime[i][j] = 0.0f;
                }
            }
        } else {
            Ctrl_ResetDevice(i);
        }
    }
}

void Ctrl_LoadDefaultBindings(s32 arg0, s32 arg1) {
    extern u16 g_CtrlKeyLatch_ovl0[];

    s32 i;
    u16 *src;
    g_CtrlKeyLatch_ovl0[arg0] = 0;
    Ctrl_ResetDevice(arg0);
    src = g_CtrlDefaultBindings[arg1];
    for (i = 0; i < 18; i++) {
        g_CtrlBindings[arg0][i] = src[i];
    }
}

s32 Ctrl_ButtonBitIndex(u16 arg0) {
    s32 i;
    if (arg0 & 0xFF) {
        i = 0;
        while (!(arg0 & 1)) {
            arg0 >>= 1;
            i++;
        }
    } else {
        i = 15;
        while (!(arg0 & 0x8000)) {
            arg0 <<= 1;
            i--;
        }
    }
    return i;
}

void Demo_UseHighRes(void) {
    extern S_80121710 g_GameInfo;

    s32 temp_v0;

    if (g_GameInfo.f10 & 0x60) {
        g_DemoSavedFlags = g_GameInfo.f10;
        if (g_GameInfo.f23 != 0) {
            g_GameInfo.f10 |= 1;
        }
        temp_v0 = g_GameInfo.f10 & 1;
        g_HudVariant = temp_v0;
        g_OpkgType = temp_v0;
    }
}

void Demo_RestoreSettings(void) {
    extern S_121710_u8 g_GameInfo;

    g_GameInfo.fC = g_DemoSavedCheatFlags;
    g_GameInfo.f10 = g_DemoSavedFlags;
    g_GameInfo.f5 = g_DemoSavedControlScheme;
    g_GameInfo.f20[0] = g_DemoSavedVolume[0];
    g_GameInfo.f20[1] = g_DemoSavedVolume[1];
    g_GameInfo.f20[2] = g_DemoSavedVolume[2];
    audio_options_apply();
}

void Demo_Start(s32 arg0) {
    extern void *g_CurrentDemoData;
    extern S_121710_u9 g_GameInfo;

    char buf[0x20];
    sprintf(buf, s_ro_demo_fmt, g_DemoNames[arg0]);
    g_CurrentDemoData = asset_load_file(buf);
    Demo_SaveSettings();
    g_GameInfo.f10 |= 0x20;
}

f32 Demo_GetFrameTime(f32 arg0) {
    extern s32 g_CurrentDemoData;

    f32 var_f0;

    var_f0 = arg0;
    if (g_DemoFrame < 0x384) {
        var_f0 = (*(f32 *)(((g_DemoFrame * 8) + g_CurrentDemoData)));
    }
    return var_f0;
}
