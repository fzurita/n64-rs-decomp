/* @rodata_f32 0x3ec00000=ovl0_D_80096f68 */
/* @rodata_f32 0x3e666666=ovl0_D_80096f6c */
/* @rodata_f32 0x40100000=ovl0_D_80096f70 */
/* @rodata_f32 0x3ee66666=ovl0_D_80096f74 */
/* @rodata_f32 0x40580000=ovl0_D_80096f78 */
/* @rodata_f32 0x3e666666=ovl0_D_80096f7c */
/* @rodata_f32 0x40900000=ovl0_D_80096f80 */
/* @rodata_f32 0x3f800000=ovl0_D_80096f84 */
/* @rodata_f32 0x40100000=ovl0_D_80096f88 */
/* @rodata_f32 0x3ec00000=ovl0_D_80096f8c */
/* @rodata_f32 0x3f800000=ovl0_D_80096f90 */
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

extern CraftSlot D_8012898c[];
extern PadState D_80121758[];
extern u16 ovl0_D_800fda08[][18];
extern f32 ovl0_D_800fda98[][16];

void ovl0_func_800ad60c(CtrlVars *arg0, f32 arg1) {
    CraftSlot *cv = &D_8012898c[arg0->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(u16 *)((u8 *)D_8012898c + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;
        cam_dist = 0.375f;

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0)) {
            target -= 0.225f;
            cam_dist -= 0.375f;
        }
        if (target < 2.25f * arg0->speed_scale) {
            target = 2.25f * arg0->speed_scale;
        }
        target += ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])] * 0.45f;
        {
            f32 unused = ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.375f)) {
            target += 0.225f;
            if (target > 3.375f * arg0->speed_scale) {
                target = 3.375f * arg0->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= arg0->speed_scale * 4.5f) {
            cam_dist = 0.0f;
        }
        if (target > arg0->speed_scale * 4.5f) {
            target = arg0->speed_scale * 4.5f;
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
    zoom = (cv->speed - 2.25f * arg0->speed_scale) / (2.25f * arg0->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    func_80047084(arg0->craft_idx, cam_dist, cam_dist, D_8012898c[arg0->craft_idx].orient, zoom, arg1);
}
