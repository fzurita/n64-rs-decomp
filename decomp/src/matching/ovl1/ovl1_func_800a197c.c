/* @rodata_f32 0xbecccccd=ovl1_D_800969f8 0x40000000=ovl1_D_800969fc 0x3e000000=ovl1_D_80096a00 0x3e99999a=ovl1_D_80096a04,ovl1_D_80096ac8 0x3f19999a=ovl1_D_80096a08 0x3e800000=ovl1_D_80096a0c 0x3ecccccd=ovl1_D_80096a10 0x41f00000=ovl1_D_80096a14 0x40400000=ovl1_D_80096a18 0x3f59999a=ovl1_D_80096a1c 0x41c00000=ovl1_D_80096a20,ovl1_D_80096a34,ovl1_D_80096a78,ovl1_D_80096a84 0x43480000=ovl1_D_80096a24,ovl1_D_80096a38,ovl1_D_80096a7c,ovl1_D_80096a88 0x3e19999a=ovl1_D_80096a28 0x4f000000=ovl1_D_80096a2c,ovl1_D_80096a3c,ovl1_D_80096a48,ovl1_D_80096a74,ovl1_D_80096a80,ovl1_D_80096a8c,ovl1_D_80096aa4,ovl1_D_80096aa8,ovl1_D_80096ab0,ovl1_D_80096ad4 0x3f666666=ovl1_D_80096a30 0x41c80000=ovl1_D_80096a40,ovl1_D_80096a6c 0x43660000=ovl1_D_80096a44,ovl1_D_80096a70 0x41500000=ovl1_D_80096a4c 0x3cf5c28f=ovl1_D_80096a50 0x41980000=ovl1_D_80096a54 0xc3200000=ovl1_D_80096a58,ovl1_D_80096a90 0xc2d20000=ovl1_D_80096a5c,ovl1_D_80096a94 0x42340000=ovl1_D_80096a60,ovl1_D_80096a98 0x42c80000=ovl1_D_80096a64 0x41700000=ovl1_D_80096a68 0x3db851ec=ovl1_D_80096a9c,ovl1_D_80096abc 0x3f4ccccd=ovl1_D_80096aa0 0x43750000=ovl1_D_80096aac 0x42800000=ovl1_D_80096ab4 0x3f000000=ovl1_D_80096ab8 0x3fb4481c=ovl1_D_80096ac0 0x3f800000=ovl1_D_80096ac4 0x3fb6db6e=ovl1_D_80096acc 0x437f0000=ovl1_D_80096ad0 */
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

typedef struct FontLayer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;

typedef struct LevelObj {
    u32 pad00;
    void *inst;
    u8 pad08[0x18];
} LevelObj;

typedef struct LightBlock {
    u8 pad00[0xD4];
    f32 color[3];
    u8 padE0[0x38];
    f32 lightY;
} LightBlock;

typedef struct ShipPos {
    s16 x;
    s16 y;
} ShipPos;

extern s16 func_80003b60(void);
extern f32 func_8002b2e0(f32);
extern void func_80050dc0(void *, void *, s32, s32);
extern void func_800590cc(void *, FontLayer *, s32);
extern f32 func_8005ad34(f32);
extern void func_800779e4(s32, s32, u8);
extern void func_8008db88(s32, s32, s32);
extern u32 ovl1_func_800bd158(u8);

extern u32 D_8012946c;
extern f32 ovl1_D_800bda44[9];
extern f32 ovl1_D_800bda68[9];
extern u8 ovl1_D_800bee18;
extern u8 ovl1_D_800bee21;
extern u8 ovl1_D_800bee24;
extern u8 ovl1_D_800bee25;
extern u8 ovl1_D_800bee27;
extern f32 ovl1_D_800bee44;
extern f32 ovl1_D_800bee50;
extern f32 ovl1_D_800bee58;
extern f32 ovl1_D_800bee64;
extern f32 ovl1_D_800bee68;
extern f32 ovl1_D_800bee74;
extern f32 ovl1_D_800bee78;
extern LightBlock ovl1_D_800bee80;
extern void *ovl1_D_800bf03c;
extern LevelObj ovl1_D_800bf050[4];
extern FontLayer *ovl1_D_800bf0d4;
extern FontLayer *ovl1_D_800bf0d8;
extern FontLayer ovl1_D_800bf110[9];
extern ShipPos ovl1_D_800bf2e0[9];

void ovl1_func_800a197c(f32 dt) {
    f32 pulse;
    f32 c;
    f32 base;
    f32 sx;
    f32 sy;
    f32 fadeT;
    f32 v;
    f32 w;
    u32 i;

    ovl1_D_800bf0d4->rgba[3] = 0xD2;
    ovl1_D_800bf0d8->rgba[3] = 0x8C;

    if (ovl1_D_800bee24 == 2 || ovl1_D_800bee24 == 3) {
        ovl1_D_800bee58 -= dt;
        if (ovl1_D_800bee58 < 0.0f) {
            if (ovl1_D_800bee58 + dt >= 0.0f) {
                func_8008db88(0x2C, 0x50, 0x40);
            }
            ovl1_D_800bf0d8->rgba[3] = (u8)((func_80003b60() % 63) + 0x50);
            if (ovl1_D_800bee58 < -0.4f) {
                ovl1_D_800bee58 = (f32)(func_80003b60() & 7) + 2.0f;
            }
        }
    }

    pulse = func_8002b2e0(ovl1_D_800bee78 / 8.0f) * 0.3f + 0.6f;
    if ((ovl1_D_800bee25 == 1 || ovl1_D_800bee25 == 3) && ovl1_D_800bee24 != 4) {
        pulse *= ovl1_D_800bee50;
    }
    ovl1_D_800bee80.color[2] = pulse;
    ovl1_D_800bee80.lightY = ovl1_D_800bee44;
    ovl1_D_800bee80.color[0] = pulse * 0.25f;
    ovl1_D_800bee80.color[1] = pulse * 0.4f;

    if (ovl1_D_800bee25 != 2 && ovl1_D_800bee24 != 4) {
        if ((D_8012946c & 1) == 0 || D_8012946c < 2 || ovl1_D_800bee18 == 0) {
            func_80050dc0(ovl1_D_800bf050[0].inst, NULL, 0x20, 0x100000);
            func_80050dc0(ovl1_D_800bf050[1].inst, NULL, 0x20, 0x100000);
        }
        if ((D_8012946c & 1) != 0 || D_8012946c < 2 || ovl1_D_800bee18 == 0) {
            func_80050dc0(ovl1_D_800bf050[2].inst, NULL, 0x20, 0x100000);
            func_80050dc0(ovl1_D_800bf050[3].inst, NULL, 0x20, 0x100000);
        }
        ovl1_D_800bee78 += dt * 30.0f;
    } else {
        func_80050dc0(ovl1_D_800bf050[0].inst, NULL, 0, 0x20);
        func_80050dc0(ovl1_D_800bf050[1].inst, NULL, 0, 0x20);
        func_80050dc0(ovl1_D_800bf050[2].inst, NULL, 0, 0x20);
        func_80050dc0(ovl1_D_800bf050[3].inst, NULL, 0, 0x20);
    }

    c = func_8002b2e0(ovl1_D_800bee74 / 3.0f);
    base = (func_8005ad34(ovl1_D_800bee50) * 0.85f + 0.15f) * 0.9f;
    ovl1_D_800bf0d4->rgba[0] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d4->rgba[1] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d4->rgba[2] = (u8)(u32)(c * 25.0f + 230.0f);

    sx = func_8002b2e0(ovl1_D_800bee74 / 13.0f) * 0.03f + base;
    sy = func_8002b2e0(ovl1_D_800bee74 / 19.0f) * 0.03f + base;
    ovl1_D_800bf0d4->scaleX = sx;
    ovl1_D_800bf0d4->x = sx * -160.0f;
    ovl1_D_800bf0d4->scaleY = sy;
    ovl1_D_800bf0d4->y = sy * -105.0f - 45.0f;

    if (ovl1_D_800bee58 < 0.0f) {
        sx += (f32)(func_80003b60() & 0xF) / 100.0f;
        sy += (f32)(func_80003b60() & 0xF) / 100.0f;
        c = (f32)(func_80003b60() & 0xF) / 15.0f;
    }

    ovl1_D_800bf0d8->rgba[0] = (u8)(u32)(c * 25.0f + 230.0f);
    ovl1_D_800bf0d8->rgba[2] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d8->rgba[1] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d8->x = sx * -160.0f + (f32)(func_80003b60() & 3);
    ovl1_D_800bf0d8->y = sy * -105.0f - 45.0f + (f32)(func_80003b60() & 1);
    ovl1_D_800bf0d8->scaleX = sx;
    ovl1_D_800bf0d8->scaleY = sy;

    if (ovl1_D_800bee27 == 1) {
        if (ovl1_D_800bee68 > 0.09f) {
            ovl1_D_800bee68 -= dt;
            if (ovl1_D_800bee68 < 0.09f) {
                ovl1_D_800bee68 = 0.09f;
            }
        }
    } else if (ovl1_D_800bee68 < 0.8f) {
        ovl1_D_800bee68 += dt;
        if (ovl1_D_800bee68 > 0.8f) {
            ovl1_D_800bee68 = 0.8f;
        }
    }

    fadeT = ovl1_D_800bee68;
    ovl1_D_800bf0d4->rgba[3] = (u8)(u32)((f32)ovl1_D_800bf0d4->rgba[3] * ovl1_D_800bee50 * func_8005ad34(ovl1_D_800bee64) * fadeT);
    ovl1_D_800bf0d8->rgba[3] = (u8)(u32)((f32)ovl1_D_800bf0d8->rgba[3] * ovl1_D_800bee50 * func_8005ad34(ovl1_D_800bee64) * fadeT);

    pulse = ovl1_D_800bee64;
    if (ovl1_D_800bee27 != 1) {
        c = 0.0f;
    } else {
        c = ovl1_D_800bee50 * 245.0f * pulse;
        if (ovl1_D_800bee58 < 0.0f) {
            c = ovl1_D_800bee50 * (f32)((s16)(func_80003b60() % 63) + 0x50);
        }
    }

    for (i = 0; i < 9; i++) {
        u32 mask = ovl1_func_800bd158(ovl1_D_800bee21);
        u32 bit = (1 << i) & ~0x100;
        if (mask & bit) {
            ovl1_D_800bf110[i].rgba[3] = (u8)(u32)c;
            ovl1_D_800bf110[i].scaleX = sx * ovl1_D_800bda44[i];
            ovl1_D_800bf110[i].scaleY = sy * ovl1_D_800bda68[i];
            ovl1_D_800bf110[i].x = (f32)ovl1_D_800bf2e0[i].x - ((ovl1_D_800bf110[i].scaleX * 64.0f - 64.0f) * 0.5f);
            ovl1_D_800bf110[i].y = (f32)ovl1_D_800bf2e0[i].y - ((ovl1_D_800bf110[i].scaleY * 64.0f - 64.0f) * 0.5f);
            func_800590cc(ovl1_D_800bf03c, &ovl1_D_800bf110[i], c != 0.0f);
        }
    }

    v = 1.0f - (ovl1_D_800bee68 - 0.09f) * 1.4084506f;
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    if (ovl1_D_800bee24 == 4) {
        v *= ovl1_D_800bee50;
    }
    w = (ovl1_D_800bee64 - 0.3f) * 1.4285715f;
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (w > 1.0f) {
        w = 1.0f;
    }
    v *= w;
    func_800779e4(2, 1, (u8)(u32)(v * 255.0f));
}
