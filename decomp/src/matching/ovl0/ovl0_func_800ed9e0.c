/* @rodata_f32 0x3f800000=ovl0_D_8009a3f8 */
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

typedef struct {
    u8 pad0[8];
    s16 cols;
    s16 rows;
    u16 *tiles;
    u8 pad10[4];
    s32 flags;
    u8 pad18[8];
    s32 fog;
    u8 pad24[8];
    u8 rgba[4];
} HudSprite_800ed9e0;

typedef struct {
    u8 type;
    u8 unk1;
    u8 ammo;
    u8 initialAmmo;
    u8 upgraded;
    u8 cheat100;
    u8 fireOnRelease;
    u8 pad7[3];
    u16 mid[10];
    u8 pad1E[6];
    f32 unk24;
    HudSprite_800ed9e0 hudSprites[10];
    u8 unk208[8];
    u8 unk210;
    u8 unk211;
    u8 pad212[0x62];
    u8 emitterActive;
    u8 pad275[3];
} SecondarySlot_800ed9e0;

extern u16 func_8004ccd8(void *, s32, s32);
extern s32 func_80061370(s32);
extern u8 ovl0_func_800a6eec(s32);
extern void *ovl0_D_800fd014[];
extern u32 ovl0_D_800fe60c;
extern SecondarySlot_800ed9e0 ovl0_D_800fe620[];
extern u32 D_8012171c;

u8 ovl0_func_800ed9e0(u8 slot, u8 type, u8 ammo, u8 upgraded) {
    SecondarySlot_800ed9e0 *l = &ovl0_D_800fe620[slot];
    u32 i;

    l->type = type;
    l->ammo = ammo;
    l->initialAmmo = ammo;
    l->upgraded = upgraded;
    l->cheat100 = (D_8012171c & 0x80) != 0;
    l->fireOnRelease = (ovl0_D_800fe60c & 0x400) != 0;
    for (i = 0; i < 10; i++) {
        l->mid[i] = func_8004ccd8(ovl0_D_800fd014[i], 0, 0x2000);
    }
    l->hudSprites[0].cols = 1;
    l->hudSprites[0].rows = 1;
    l->hudSprites[0].flags = 3;
    l->hudSprites[0].fog = 0;
    l->hudSprites[0].tiles = &l->mid[0];
    l->hudSprites[1] = l->hudSprites[0];
    l->hudSprites[1].tiles = &l->mid[1];
    l->hudSprites[8] = l->hudSprites[0];
    l->hudSprites[8].tiles = &l->mid[8];
    l->hudSprites[8].rgba[0] = 0xFF;
    l->hudSprites[8].rgba[1] = 0xD2;
    l->hudSprites[8].rgba[2] = 0;
    l->hudSprites[9] = l->hudSprites[8];
    l->hudSprites[9].tiles = &l->mid[9];
    l->hudSprites[2].cols = 1;
    l->hudSprites[2].rows = 1;
    l->hudSprites[2].flags = 3;
    l->hudSprites[2].rgba[0] = 0xFF;
    l->hudSprites[2].rgba[1] = 0xD2;
    l->hudSprites[2].fog = 0;
    l->hudSprites[2].rgba[2] = 0;
    l->hudSprites[2].tiles = &l->mid[2];
    for (i = 0; i < 5; i++) {
        l->hudSprites[3 + i].cols = 1;
        l->hudSprites[3 + i].rows = 1;
        l->hudSprites[3 + i].fog = 0;
        l->hudSprites[3 + i].flags = 3;
        l->hudSprites[3 + i].rgba[0] = 0xFF;
        l->hudSprites[3 + i].rgba[1] = 0;
        l->hudSprites[3 + i].rgba[2] = 0;
        l->hudSprites[3 + i].rgba[3] = 0xBE;
        l->hudSprites[3 + i].tiles = &l->mid[3 + i];
    }
    switch (l->type) {
    case 3:
    case 8:
        l->unk1 = 0;
        l->unk210 = 0;
        l->unk211 = 0;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        l->unk1 = 0;
        break;
    }
    if (func_80061370(0) == 0 && ovl0_func_800a6eec(0) == 0) {
        l->unk24 = 0.0f;
    } else {
        l->unk24 = 1.0f;
    }
    for (i = 0; i < 2; i++) {
        ovl0_D_800fe620[i].emitterActive = 0;
    }
    return l->type;
}
