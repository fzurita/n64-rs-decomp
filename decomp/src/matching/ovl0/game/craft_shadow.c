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

extern s32 ovl0_D_800fb6d0;
extern s32 ovl0_D_800fd894;
extern u8 ovl0_D_800fd8a0[3];
extern s32 ovl0_D_800fe5d0;
extern u8 D_801216e4;
extern u16 *ovl0_D_800fb6c0[];
extern u8 ovl0_D_800fd89c;
extern u16 ovl0_D_800fda08[][18];
extern PlayerEntry D_80128988[];
extern u8 D_80121726;
extern s32 ovl0_D_800fe610;
extern u32 D_80121720;
extern f32 ovl0_D_800fd9c8[4][2];
extern s32 ovl0_D_800fd898;
extern s16 D_801288d0;
extern u16 D_80128c2c;
extern const char *ovl0_D_800fb6d4[];

extern void func_80003b90(s32);
extern void func_80062ef4(void);
extern f64 fabs(f64);
extern s32 sprintf(char *, const char *, ...);
extern void *func_800592ac(char *);

void ovl0_func_800b02a0(void) {
    extern DemoHdr *ovl0_D_800fd890;
    extern S_121710 D_80121710;
    extern Pad4 D_80121758;

    s32 oldC = D_80121710.fC;
    D_80121710.fC = 0x11B;
    ovl0_D_800fd894 = oldC;
    ovl0_D_800fd8a0[0] = D_80121710.f20[0];
    ovl0_D_800fd8a0[1] = D_80121710.f20[1];
    ovl0_D_800fd8a0[2] = D_80121710.f20[2];
    if (oldC & 0x01000000) {
        D_80121710.fC = 0x0100011B;
    }
    D_80121710.f10 = 0x10;
    if (D_80121710.f23 != 0) {
        D_80121710.f10 = 0x11;
    }
    D_80121710.f20[0] = 0x7F;
    D_80121710.f20[1] = 0x7F;
    D_80121710.f20[2] = 0x7F;
    func_80062ef4();
    func_80003b90(1);
    ovl0_D_800fb6d0 = 0;
    D_80121758.f2 = 0;
    D_80121758.f3 = 0;
    D_80121758.f0 = 0;
    ovl0_D_800fd890->f6 = 0;
    ovl0_D_800fd890->f7 = 0;
    ovl0_D_800fd890->f4 = 0;
    ovl0_D_800fd890->f0 = 0.033333335f;
}

void ovl0_func_800b037c(s32 arg0, DemoFrame *arg1) {
    extern Struct6 D_80121758[];

    if (ovl0_D_800fb6d0 == 0x348 || (D_80121758[arg0].f0 != 0 && D_80121758[arg0].f4 == 1)) {
        ovl0_D_800fe5d0 |= 1;
        if (D_80121758[arg0].f0 != 0) {
            D_801216e4 = 5;
        } else {
            D_801216e4 = 4;
        }
    }
    if (ovl0_D_800fb6d0 < 0x384) {
        D_80121758[arg0].f2 = arg1[ovl0_D_800fb6d0].f6;
        D_80121758[arg0].f3 = arg1[ovl0_D_800fb6d0].f7;
        D_80121758[arg0].f0 = arg1[ovl0_D_800fb6d0].f4;
        ovl0_D_800fb6d0++;
    } else {
        D_80121758[arg0].f2 = 0;
        D_80121758[arg0].f3 = 0;
        D_80121758[arg0].f0 = 0;
    }
    D_80121758[arg0].f4 = 1;
}

void ovl0_func_800b04b8(s32 arg0) {
    extern Struct8 ovl0_D_800fd9e8[];
    extern s32 ovl0_D_800fda98[][16];
    extern u16 ovl0_D_800fdb98[];
    extern Struct6_u2 ovl0_D_800fdba0[];
    extern Struct6_u2 D_80121758[];

    s32 i;
    u16 val;
    Struct6_u2 *b0 = D_80121758;
    Struct6_u2 *p0 = &b0[arg0];
    Struct6_u2 *p1 = &ovl0_D_800fdba0[arg0];

    p0->f2 = 0;
    p0->f3 = 0;
    p0->f0 = 0;
    val = ovl0_D_800fdb98[arg0];
    p1->f2 = 0;
    p1->f3 = 0;
    p1->f0 = val;
    for (i = 0; i < 16; i++) {
        ovl0_D_800fda98[arg0][i] = 0;
    }
    ovl0_D_800fd9e8[arg0].a = 0;
    ovl0_D_800fd9e8[arg0].b = 0;
}

void ovl0_func_800b054c(void) {
    extern u16 ovl0_D_800fdb98[];
    extern GameCfg D_80121710;

    s32 i;
    s32 j;
    u16 *src;

    if ((D_80121710.flags & 0x60) != 0) {
        ovl0_D_800fd89c = D_80121710.ctrl_mode;
        D_80121710.ctrl_mode = 0;
    }
    for (i = 0; i < 4; i++) {
        s32 mode = D_80121710.ctrl_mode;
        ovl0_D_800fdb98[i] = 0;
        ovl0_func_800b04b8(i);
        src = ovl0_D_800fb6c0[mode];
        for (j = 0; j < 18; j++) {
            ovl0_D_800fda08[i][j] = src[j];
        }
    }
    for (i = 0; i < 1; i++) {
        D_80128988[i].f298 = 0;
        D_80128988[i].f29C = 0x1D;
    }
}

static const char s_ro_demo_fmt[] = "demo/%s_DEM";

void ovl0_func_800b065c(f32 dt) {
    extern s32 ovl0_D_800fd890;
    extern PadState D_80121758[4];
    extern PadState ovl0_D_800fdba0[4];
    extern u16 ovl0_D_800fdb98[4];
    extern f32 ovl0_D_800fd9e8[4][2];
    extern f32 ovl0_D_800fda98[4][16];

    s32 i;
    s32 j;

    if (D_80121726 != 0 || ovl0_D_800fe610 == 7) {
        D_80121758[0].stick_x = 0;
        D_80121758[0].stick_y = 0;
        D_80121758[0].buttons = 0;
    }
    if ((D_80121720 & 0x20) != 0) {
        ovl0_func_800b037c(0, ovl0_D_800fd890);
    }

    for (i = 0; i < 4; i++) {
        if (D_80121758[i].connected == 1) {
            u16 raw = D_80121758[i].buttons;
            D_80121758[i].buttons = raw & ~(ovl0_D_800fdba0[i].buttons & ovl0_D_800fdb98[i]);
            ovl0_D_800fdba0[i].buttons = raw;
            ovl0_D_800fdba0[i].stick_x = D_80121758[i].stick_x;
            ovl0_D_800fdba0[i].stick_y = D_80121758[i].stick_y;

            ovl0_D_800fd9c8[i][0] = (f32)D_80121758[i].stick_x / 75.0f;
            if (ovl0_D_800fd9c8[i][0] > 1.0f) {
                ovl0_D_800fd9c8[i][0] = 1.0f;
            }
            if (ovl0_D_800fd9c8[i][0] < -1.0f) {
                ovl0_D_800fd9c8[i][0] = -1.0f;
            }
            if (fabs((f64)ovl0_D_800fd9c8[i][0]) < (f64)0.015f) {
                ovl0_D_800fd9c8[i][0] = 0.0f;
            }

            ovl0_D_800fd9c8[i][1] = (f32)D_80121758[i].stick_y / 80.0f;
            if (ovl0_D_800fd9c8[i][1] > 1.0f) {
                ovl0_D_800fd9c8[i][1] = 1.0f;
            }
            if (ovl0_D_800fd9c8[i][1] < -1.0f) {
                ovl0_D_800fd9c8[i][1] = -1.0f;
            }
            if (fabs((f64)ovl0_D_800fd9c8[i][1]) < (f64)0.015f) {
                ovl0_D_800fd9c8[i][1] = 0.0f;
            }

            if (ovl0_D_800fd9e8[i][0] > 0.0f) {
                ovl0_D_800fd9e8[i][0] -= dt;
            }
            if (ovl0_D_800fd9e8[i][1] > 0.0f) {
                ovl0_D_800fd9e8[i][1] -= dt;
            }

            for (j = 0; j < 16; j++) {
                if (((raw >> j) & 1) != 0) {
                    ovl0_D_800fda98[i][j] += dt;
                } else {
                    ovl0_D_800fda98[i][j] = 0.0f;
                }
            }
        } else {
            ovl0_func_800b04b8(i);
        }
    }
}

void ovl0_func_800b090c(s32 arg0, s32 arg1) {
    extern u16 ovl0_D_800fdb98[];

    s32 i;
    u16 *src;
    ovl0_D_800fdb98[arg0] = 0;
    ovl0_func_800b04b8(arg0);
    src = ovl0_D_800fb6c0[arg1];
    for (i = 0; i < 18; i++) {
        ovl0_D_800fda08[arg0][i] = src[i];
    }
}

s32 ovl0_func_800b099c(u16 arg0) {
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

void ovl0_func_800b0a00(void) {
    extern S_80121710 D_80121710;

    s32 temp_v0;

    if (D_80121710.f10 & 0x60) {
        ovl0_D_800fd898 = D_80121710.f10;
        if (D_80121710.f23 != 0) {
            D_80121710.f10 |= 1;
        }
        temp_v0 = D_80121710.f10 & 1;
        D_801288d0 = temp_v0;
        D_80128c2c = temp_v0;
    }
}

void ovl0_func_800b0a4c(void) {
    extern S_121710_u8 D_80121710;

    D_80121710.fC = ovl0_D_800fd894;
    D_80121710.f10 = ovl0_D_800fd898;
    D_80121710.f5 = ovl0_D_800fd89c;
    D_80121710.f20[0] = ovl0_D_800fd8a0[0];
    D_80121710.f20[1] = ovl0_D_800fd8a0[1];
    D_80121710.f20[2] = ovl0_D_800fd8a0[2];
    func_80062ef4();
}

void ovl0_func_800b0ab0(s32 arg0) {
    extern void *ovl0_D_800fd890;
    extern S_121710_u9 D_80121710;

    char buf[0x20];
    sprintf(buf, s_ro_demo_fmt, ovl0_D_800fb6d4[arg0]);
    ovl0_D_800fd890 = func_800592ac(buf);
    ovl0_func_800b02a0();
    D_80121710.f10 |= 0x20;
}

f32 ovl0_func_800b0b10(f32 arg0) {
    extern s32 ovl0_D_800fd890;

    f32 var_f0;

    var_f0 = arg0;
    if (ovl0_D_800fb6d0 < 0x384) {
        var_f0 = (*(f32 *)(((ovl0_D_800fb6d0 * 8) + ovl0_D_800fd890)));
    }
    return var_f0;
}
