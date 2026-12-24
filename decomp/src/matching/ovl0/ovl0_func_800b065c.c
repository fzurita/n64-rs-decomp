/* @rodata_f32 0x3f800000=ovl0_D_80097250 */
/* @rodata_f32 0xbf800000=ovl0_D_80097254 */
/* @rodata_f64 0x3f8eb851e0000000=ovl0_D_80097258 */
/* @rodata_f32 0x42960000=ovl0_D_80097260 */
/* @rodata_f32 0x42a00000=ovl0_D_80097264 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    u16 buttons;
    s8 stick_x;
    s8 stick_y;
    u8 connected;
    u8 pad5;
} PadState;

extern f64 fabs(f64);
extern void ovl0_func_800b037c(s32, s32);
extern void ovl0_func_800b04b8(s32);

extern u8 D_80121726;
extern s32 ovl0_D_800fe610;
extern u32 D_80121720;
extern s32 ovl0_D_800fd890;
extern PadState D_80121758[4];
extern PadState ovl0_D_800fdba0[4];
extern u16 ovl0_D_800fdb98[4];
extern f32 ovl0_D_800fd9c8[4][2];
extern f32 ovl0_D_800fd9e8[4][2];
extern f32 ovl0_D_800fda98[4][16];

void ovl0_func_800b065c(f32 dt) {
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
