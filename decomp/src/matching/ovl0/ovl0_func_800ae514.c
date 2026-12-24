/* @rodata_f32 0x3ec00000=ovl0_D_80097074 */
/* @rodata_f32 0x3e99999a=ovl0_D_80097078 */
/* @rodata_f32 0x3ff00000=ovl0_D_8009707c */
/* @rodata_f32 0x3f19999a=ovl0_D_80097080 */
/* @rodata_f32 0x40400000=ovl0_D_80097084 */
/* @rodata_f32 0x3e99999a=ovl0_D_80097088 */
/* @rodata_f32 0x40c00000=ovl0_D_8009708c */
/* @rodata_f32 0x3f800000=ovl0_D_80097090 */
/* @rodata_f32 0x3ff00000=ovl0_D_80097094 */
/* @rodata_f32 0x40840000=ovl0_D_80097098 */
/* @rodata_f32 0x3ec00000=ovl0_D_8009709c */
/* @rodata_f32 0x3f800000=ovl0_D_800970a0 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    s32 craft_idx;
    f32 speed_scale;
} CtrlVars;

typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 target_speed;
    f32 accel_step;
    f32 decel_step;
    u8 padF8[0x180 - 0xF8];
    u16 status_flags;
    u8 pad182[0x250 - 0x182];
    u8 orient[0x50];
} CraftSlot;

typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;

extern s32 ovl0_func_800b099c(u16);
extern void ovl0_func_800a31e0(CraftSlot *, f32);
extern void func_80047084(s32, f32, f32, void *, f32, f32);
extern u8 ovl0_func_800f2c00(s32);
extern f32 ovl0_func_800f2c28(s32);
extern void ovl0_func_800f2bd8(s32, s32, f32);

extern CraftSlot D_8012898c[];
extern PadState D_80121758[];
extern u16 ovl0_D_800fda08[][18];
extern f32 ovl0_D_800fda98[][16];

void ovl0_func_800ae514(CtrlVars *arg0, f32 arg1) {
    CraftSlot *cv = &D_8012898c[arg0->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(u16 *)((u8 *)D_8012898c + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;
        cam_dist = 0.375f;

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0)) {
            target -= 0.3f;
            cam_dist -= 0.375f;
        }
        if (target < 1.875f * arg0->speed_scale) {
            target = 1.875f * arg0->speed_scale;
        }
        target += ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])] * 0.6f;
        {
            f32 unused = ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) != 0) {
            if (ovl0_func_800f2c00(0) == 0) {
                ovl0_func_800f2bd8(0, 1, 0.0f);
            }
        } else if ((ovl0_func_800f2c00(0) == 1) && (ovl0_func_800f2c28(0) == 0.0f)) {
            ovl0_func_800f2bd8(0, 1, 0.5f);
        }

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.3f;
            if (target > 3.0f * arg0->speed_scale) {
                target = 3.0f * arg0->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= arg0->speed_scale * 6.0f) {
            cam_dist = 0.0f;
        }
        if (target > arg0->speed_scale * 6.0f) {
            target = arg0->speed_scale * 6.0f;
        }
        cv->target_speed = target;
        if (target - cv->speed > cv->accel_step) {
            cv->speed = cv->speed + cv->accel_step;
        } else {
            cv->speed = target;
        }
        if (-cv->decel_step > target - cv->speed) {
            cv->speed = cv->speed - cv->decel_step;
        } else {
            cv->speed = target;
        }
        arg0->speed_scale = 1.0f;
    }
    ovl0_func_800a31e0(cv, arg1);
    zoom = (cv->speed - 1.875f * arg0->speed_scale) / (4.125f * arg0->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    func_80047084(arg0->craft_idx, cam_dist, cam_dist, D_8012898c[arg0->craft_idx].orient, zoom, arg1);
}
