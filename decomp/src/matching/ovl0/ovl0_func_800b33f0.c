/* @rodata_f32 0x3ecccccd=ovl0_D_80097634 */
/* @rodata_f32 0xbecccccd=ovl0_D_80097638 */
/* @rodata_f32 0xbecccccd=ovl0_D_8009763c */
/* @rodata_f32 0x3ecccccd=ovl0_D_80097640 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;

extern PadState D_80121758[];
extern f32 ovl0_D_800fd9c8[][2];

u32 ovl0_func_800b33f0(s32 player, u32 action) {
    u32 res = 0;

    switch (action) {
        case 0:
            res = (ovl0_D_800fd9c8[player][1] > 0.4f) | (D_80121758[player].buttons & 0x800);
            break;
        case 1:
            res = (ovl0_D_800fd9c8[player][1] < -0.4f) | (D_80121758[player].buttons & 0x400);
            break;
        case 2:
            res = (ovl0_D_800fd9c8[player][0] < -0.4f) | (D_80121758[player].buttons & 0x200);
            break;
        case 3:
            res = (ovl0_D_800fd9c8[player][0] > 0.4f) | (D_80121758[player].buttons & 0x100);
            break;
        case 4:
            res = D_80121758[player].buttons & 0x4000;
            break;
        case 5:
            res = D_80121758[player].buttons & 0x1000;
            break;
        case 6:
            res = D_80121758[player].buttons & 0x8000;
            break;
    }
    return res != 0;
}
