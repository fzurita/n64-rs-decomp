/* Merged Pure-C TU: main/engine/ui/pad_input (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 buttons;
    u8 pad_2[2];
    u8 connected;
    u8 pad_5;
} PadState;
typedef struct { u8 pad_0[0x4]; u8 f_0x4; u8 pad_end[0x1]; } Pad_8006ea44;
typedef struct {
    u8 f_0x0;
    u8 pad_1[0xf];
    s32 f_0x10;
    u8 pad_14[2];
    u8 f_0x16;
    u8 pad_17[0xc];
    u8 f_0x23;
} Unk80121710;
typedef struct { u8 pad_0[0x2]; s8 f_0x2; u8 pad_end[0x3]; } Pad_8006ebb8;
typedef struct { u8 pad_0[0x3]; s8 f_0x3; u8 pad_end[0x2]; } Pad_8006ebf8;

extern u8 g_GameInputLocked;
extern Unk80121710 g_GameInfo;

extern void pad_records_pump(void);
s32 pad_read_buttons(u8 arg0);
f32 pad_stick_x_normalized(u32 arg0);
f32 pad_stick_y_normalized(u32 arg0);

void pad_button_states_update(void) {
    extern s32 g_pad_prev_buttons[];
    extern s32 g_pad_pressed_buttons[];

    s32 pad[2];
    u32 i;

    for (i = 0; i < 4U; i++) {
        s32 v;

        if (((i << 1) & 1U)) {
            g_pad_prev_buttons[i] = 0;
        }
        v = pad_read_buttons(i);
        g_pad_pressed_buttons[i] = v;
        g_pad_pressed_buttons[i] = v & ~g_pad_prev_buttons[i];
        g_pad_prev_buttons[i] = v;
    }
}

u32 pad_buttons_and_sticks_read(u8 arg0) {
    extern PadState g_PadStates[];

    u32 res = 0;
    f32 v;
    if (g_PadStates[arg0].connected == 1) {
        res = g_PadStates[arg0].buttons;
    }
    v = g_GameInputLocked ? 0.0f : pad_stick_x_normalized(arg0);
    if (v < -0.53f) res |= 0x800000;
    v = g_GameInputLocked ? 0.0f : pad_stick_x_normalized(arg0);
    if (v > 0.53f) res |= 0x400000;
    v = g_GameInputLocked ? 0.0f : pad_stick_y_normalized(arg0);
    if (v < -0.53f) res |= 0x100000;
    v = g_GameInputLocked ? 0.0f : pad_stick_y_normalized(arg0);
    if (v > 0.53f) res |= 0x200000;
    return res;
}

void pad_button_states_reset(void) {
    extern s32 g_pad_prev_buttons;
    extern s32 g_pad_pressed_buttons;

    s32 temp_v1;
    s32 var_a0;

    var_a0 = 0;
    do {
        temp_v1 = var_a0 & 0xFF;
        var_a0 += 1;
        (&g_pad_pressed_buttons)[temp_v1] = 0;
        (&g_pad_prev_buttons)[temp_v1] = 0;
    } while ((u32) (var_a0 & 0xFF) < 4U);
}

s32 pad_is_connected(u32 arg0) {
    extern Pad_8006ea44 g_PadStates[];

    return g_PadStates[arg0 & 0xFF].f_0x4 == 1;
}

s32 pad_read_buttons(u8 arg0) {
    s32 res;
    if (g_GameInputLocked != 0) {
        res = 0;
    } else {
        res = pad_buttons_and_sticks_read(arg0);
    }
    return res;
}

s32 Input_GetMenuKeys(u32 arg0) {
    extern s32 g_pad_pressed_buttons[];

    return g_pad_pressed_buttons[arg0 & 0xFF];
}

void pad_wait_all_released(u8 arg0) {
    while (1) {
        u16 r = g_GameInfo.f_0x16 ? 0 : (u16)pad_buttons_and_sticks_read(arg0);
        if (!r) break;
        pad_records_pump();
    }
}

void pad_button_states_clear(u32 arg0, s32 arg1) {
    extern s32 g_pad_pressed_buttons[];

    g_pad_pressed_buttons[arg0 & 0xFF] &= ~arg1;
}

f32 pad_stick_x_read(u8 arg0) {
    f32 res;
    if (g_GameInputLocked != 0) {
        res = 0.0f;
    } else {
        res = pad_stick_x_normalized(arg0);
    }
    return res;
}

f32 pad_stick_y_read(u8 arg0) {
    f32 res;
    if (g_GameInputLocked != 0) {
        res = 0.0f;
    } else {
        res = pad_stick_y_normalized(arg0);
    }
    return res;
}

f32 pad_stick_x_normalized(u32 arg0) {
    extern Pad_8006ebb8 g_PadStates[];

    return (f32) ((f64) (f32) (s32) g_PadStates[arg0 & 0xFF].f_0x2 * 0.0078125);
}

f32 pad_stick_y_normalized(u32 arg0) {
    extern Pad_8006ebf8 g_PadStates[];

    return (f32) ((f64) (f32) (s32) g_PadStates[arg0 & 0xFF].f_0x3 * 0.0078125);
}
