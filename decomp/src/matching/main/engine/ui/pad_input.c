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

extern u8 D_80121726;
extern Unk80121710 D_80121710;

extern void pad_records_pump(void);
s32 func_8006ea70(u8 arg0);
f32 func_8006ebb8(u32 arg0);
f32 func_8006ebf8(u32 arg0);

void func_8006e830(void) {
    extern s32 D_8012b4f0[];
    extern s32 D_8012b500[];

    s32 pad[2];
    u32 i;

    for (i = 0; i < 4U; i++) {
        s32 v;

        if (((i << 1) & 1U)) {
            D_8012b4f0[i] = 0;
        }
        v = func_8006ea70(i);
        D_8012b500[i] = v;
        D_8012b500[i] = v & ~D_8012b4f0[i];
        D_8012b4f0[i] = v;
    }
}

u32 func_8006e8a4(u8 arg0) {
    extern PadState D_80121758[];

    u32 res = 0;
    f32 v;
    if (D_80121758[arg0].connected == 1) {
        res = D_80121758[arg0].buttons;
    }
    v = D_80121726 ? 0.0f : func_8006ebb8(arg0);
    if (v < -0.53f) res |= 0x800000;
    v = D_80121726 ? 0.0f : func_8006ebb8(arg0);
    if (v > 0.53f) res |= 0x400000;
    v = D_80121726 ? 0.0f : func_8006ebf8(arg0);
    if (v < -0.53f) res |= 0x100000;
    v = D_80121726 ? 0.0f : func_8006ebf8(arg0);
    if (v > 0.53f) res |= 0x200000;
    return res;
}

void func_8006ea00(void) {
    extern s32 D_8012b4f0;
    extern s32 D_8012b500;

    s32 temp_v1;
    s32 var_a0;

    var_a0 = 0;
    do {
        temp_v1 = var_a0 & 0xFF;
        var_a0 += 1;
        (&D_8012b500)[temp_v1] = 0;
        (&D_8012b4f0)[temp_v1] = 0;
    } while ((u32) (var_a0 & 0xFF) < 4U);
}

s32 func_8006ea44(u32 arg0) {
    extern Pad_8006ea44 D_80121758[];

    return D_80121758[arg0 & 0xFF].f_0x4 == 1;
}

s32 func_8006ea70(u8 arg0) {
    s32 res;
    if (D_80121726 != 0) {
        res = 0;
    } else {
        res = func_8006e8a4(arg0);
    }
    return res;
}

s32 Input_GetMenuKeys(u32 arg0) {
    extern s32 D_8012b500[];

    return D_8012b500[arg0 & 0xFF];
}

void func_8006eac0(u8 arg0) {
    while (1) {
        u16 r = D_80121710.f_0x16 ? 0 : (u16)func_8006e8a4(arg0);
        if (!r) break;
        pad_records_pump();
    }
}

void func_8006eb28(u32 arg0, s32 arg1) {
    extern s32 D_8012b500[];

    D_8012b500[arg0 & 0xFF] &= ~arg1;
}

f32 func_8006eb50(u8 arg0) {
    f32 res;
    if (D_80121726 != 0) {
        res = 0.0f;
    } else {
        res = func_8006ebb8(arg0);
    }
    return res;
}

f32 func_8006eb84(u8 arg0) {
    f32 res;
    if (D_80121726 != 0) {
        res = 0.0f;
    } else {
        res = func_8006ebf8(arg0);
    }
    return res;
}

f32 func_8006ebb8(u32 arg0) {
    extern Pad_8006ebb8 D_80121758[];

    return (f32) ((f64) (f32) (s32) D_80121758[arg0 & 0xFF].f_0x2 * 0.0078125);
}

f32 func_8006ebf8(u32 arg0) {
    extern Pad_8006ebf8 D_80121758[];

    return (f32) ((f64) (f32) (s32) D_80121758[arg0 & 0xFF].f_0x3 * 0.0078125);
}
