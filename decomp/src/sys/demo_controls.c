/* Merged Pure-C TU: ovl0/game/craft_shadow (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[5];
    u8 controlScheme;
    u8 pad6[6];
    s32 cheatFlags;
    s32 flags;
    u8 pad14[0xC];
    u8 volume[3];
    u8 expansionPak;
} GameInfo;
typedef struct { f32 frameDt; s16 buttons; s8 stickX; s8 stickY; } DemoHdr;
typedef struct {
    s32 frameDtRaw;
    u16 buttons;
    u8 stickX;
    u8 stickY;
} DemoFrame;
typedef struct {
    s32 x;
    s32 y;
} AxisTimers;
typedef struct {
    u8 pad0[0x298];
    s32 ctrlSlot;
    s32 ctrlConfig;
} PlayerEntry;
typedef struct {
    u16 buttons;
    s8 stick_x;
    s8 stick_y;
    u8 connected;
    u8 pad5;
} PadState;

extern s32 g_DemoFrame;
extern s32 g_DemoSavedCheatFlags;
extern u8 g_DemoSavedVolume[3];
extern s32 g_LoopEvents;
extern u8 g_MissionResult;
extern F5_PTR_CELL(u16) g_CtrlDefaultBindings[];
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
extern F5_PTR_CELL(const char) g_DemoNames[];

extern void Rand_Seed(s32);
extern void audio_options_apply(void);
extern f64 fabs(f64);
extern s32 sprintf(char *, const char *, ...);
extern void *asset_load_file(char *);

extern GameInfo g_GameInfo;
extern F5_PTR_CELL(DemoHdr) g_CurrentDemoData;
extern PadState g_PadStates[4];
extern PadState g_CtrlPrevJoystick[4];
extern u16 g_CtrlKeyLatch_ovl0[4];
extern f32 g_CtrlAxisTimers[4][2];
extern f32 g_CtrlHeldTime[4][16];

void Demo_SaveSettings(void) {
    s32 oldC = g_GameInfo.cheatFlags;
    g_GameInfo.cheatFlags = 0x11B;
    g_DemoSavedCheatFlags = oldC;
    g_DemoSavedVolume[0] = g_GameInfo.volume[0];
    g_DemoSavedVolume[1] = g_GameInfo.volume[1];
    g_DemoSavedVolume[2] = g_GameInfo.volume[2];
    if (oldC & 0x01000000) {
        g_GameInfo.cheatFlags = 0x0100011B;
    }
    g_GameInfo.flags = 0x10;
    if (g_GameInfo.expansionPak != 0) {
        g_GameInfo.flags = 0x11;
    }
    g_GameInfo.volume[0] = 0x7F;
    g_GameInfo.volume[1] = 0x7F;
    g_GameInfo.volume[2] = 0x7F;
    audio_options_apply();
    Rand_Seed(1);
    g_DemoFrame = 0;
    g_PadStates[0].stick_x = 0;
    g_PadStates[0].stick_y = 0;
    g_PadStates[0].buttons = 0;
    F5_PTR_GET(g_CurrentDemoData, DemoHdr)->stickX = 0;
    F5_PTR_GET(g_CurrentDemoData, DemoHdr)->stickY = 0;
    F5_PTR_GET(g_CurrentDemoData, DemoHdr)->buttons = 0;
    F5_PTR_GET(g_CurrentDemoData, DemoHdr)->frameDt = 0.033333335f;
}

void Demo_ReadFrame(s32 padIdx, DemoFrame *frames) {
    if (g_DemoFrame == 0x348 || (g_PadStates[padIdx].buttons != 0 && g_PadStates[padIdx].connected == 1)) {
        g_LoopEvents |= 1;
        if (g_PadStates[padIdx].buttons != 0) {
            g_MissionResult = 5;
        } else {
            g_MissionResult = 4;
        }
    }
    if (g_DemoFrame < 0x384) {
        g_PadStates[padIdx].stick_x = frames[g_DemoFrame].stickX;
        g_PadStates[padIdx].stick_y = frames[g_DemoFrame].stickY;
        g_PadStates[padIdx].buttons = frames[g_DemoFrame].buttons;
        g_DemoFrame++;
    } else {
        g_PadStates[padIdx].stick_x = 0;
        g_PadStates[padIdx].stick_y = 0;
        g_PadStates[padIdx].buttons = 0;
    }
    g_PadStates[padIdx].connected = 1;
}

void Ctrl_ResetDevice(s32 padIdx) {
    s32 i;
    u16 val;
    PadState *b0 = g_PadStates;
    PadState *p0 = &b0[padIdx];
    PadState *p1 = &g_CtrlPrevJoystick[padIdx];

    p0->stick_x = 0;
    p0->stick_y = 0;
    p0->buttons = 0;
    val = g_CtrlKeyLatch_ovl0[padIdx];
    p1->stick_x = 0;
    p1->stick_y = 0;
    p1->buttons = val;
    for (i = 0; i < 16; i++) {
        g_CtrlHeldTime[padIdx][i] = 0.0f;
    }
    g_CtrlAxisTimers[padIdx][0] = 0.0f;
    g_CtrlAxisTimers[padIdx][1] = 0.0f;
}

void shadow_system_init(void) {
    s32 i;
    s32 j;
    u16 *src;

    if ((g_GameInfo.flags & 0x60) != 0) {
        g_DemoSavedControlScheme = g_GameInfo.controlScheme;
        g_GameInfo.controlScheme = 0;
    }
    for (i = 0; i < 4; i++) {
        s32 mode = g_GameInfo.controlScheme;
        g_CtrlKeyLatch_ovl0[i] = 0;
        Ctrl_ResetDevice(i);
        src = F5_PTR_GET(g_CtrlDefaultBindings[mode], u16);
        for (j = 0; j < 18; j++) {
            g_CtrlBindings[i][j] = src[j];
        }
    }
    for (i = 0; i < 1; i++) {
        g_Players[i].ctrlSlot = 0;
        g_Players[i].ctrlConfig = 0x1D;
    }
}

static const char s_ro_demo_fmt[] = "demo/%s_DEM";

void Ctrl_Update(f32 dt) {
    s32 i;
    s32 j;

    if (g_GameInputLocked != 0 || g_LoopMode == 7) {
        g_PadStates[0].stick_x = 0;
        g_PadStates[0].stick_y = 0;
        g_PadStates[0].buttons = 0;
    }
    if ((g_GameInfoFlags & 0x20) != 0) {
        Demo_ReadFrame(0, (DemoFrame *)F5_PTR_GET(g_CurrentDemoData, DemoHdr));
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

void Ctrl_LoadDefaultBindings(s32 padIdx, s32 schemeIdx) {
    s32 i;
    u16 *src;
    g_CtrlKeyLatch_ovl0[padIdx] = 0;
    Ctrl_ResetDevice(padIdx);
    src = F5_PTR_GET(g_CtrlDefaultBindings[schemeIdx], u16);
    for (i = 0; i < 18; i++) {
        g_CtrlBindings[padIdx][i] = src[i];
    }
}

s32 Ctrl_ButtonBitIndex(u16 buttonMask) {
    s32 i;
    if (buttonMask & 0xFF) {
        i = 0;
        while (!(buttonMask & 1)) {
            buttonMask >>= 1;
            i++;
        }
    } else {
        i = 15;
        while (!(buttonMask & 0x8000)) {
            buttonMask <<= 1;
            i--;
        }
    }
    return i;
}

void Demo_UseHighRes(void) {

    s32 hiResFlag;

    if (g_GameInfo.flags & 0x60) {
        g_DemoSavedFlags = g_GameInfo.flags;
        if (g_GameInfo.expansionPak != 0) {
            g_GameInfo.flags |= 1;
        }
        hiResFlag = g_GameInfo.flags & 1;
        g_HudVariant = hiResFlag;
        g_OpkgType = hiResFlag;
    }
}

void Demo_RestoreSettings(void) {

    g_GameInfo.cheatFlags = g_DemoSavedCheatFlags;
    g_GameInfo.flags = g_DemoSavedFlags;
    g_GameInfo.controlScheme = g_DemoSavedControlScheme;
    g_GameInfo.volume[0] = g_DemoSavedVolume[0];
    g_GameInfo.volume[1] = g_DemoSavedVolume[1];
    g_GameInfo.volume[2] = g_DemoSavedVolume[2];
    audio_options_apply();
}

void Demo_Start(s32 demoIdx) {
    char buf[0x20];
    sprintf(buf, s_ro_demo_fmt, F5_PTR_GET(g_DemoNames[demoIdx], const char));
    F5_PTR_SET(g_CurrentDemoData, DemoHdr, asset_load_file(buf));
    Demo_SaveSettings();
    g_GameInfo.flags |= 0x20;
}

f32 Demo_GetFrameTime(f32 defaultDt) {
    f32 frameDt;

    frameDt = defaultDt;
    if (g_DemoFrame < 0x384) {
        frameDt = F5_PTR_GET(g_CurrentDemoData, DemoHdr)[g_DemoFrame].frameDt;
    }
    return frameDt;
}
