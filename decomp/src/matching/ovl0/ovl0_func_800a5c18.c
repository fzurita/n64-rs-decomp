/* @rodata_f32 0x3e900000=ovl0_D_800968d4 */
/* @rodata_f32 0x3e400000=ovl0_D_800968d8 */
/* @rodata_f32 0xbdc00000=ovl0_D_800968dc */
/* @rodata_f32 0x42700000=ovl0_D_800968e0 */
/* @rodata_f32 0x40100000=ovl0_D_800968e4 */
/* @rodata_f32 0x3e400000=ovl0_D_800968e8 */
/* @rodata_f32 0x3f733333=ovl0_D_800968ec */
/* @rodata_f32 0x40280000=ovl0_D_800968f0 */
/* @rodata_f32 0x3e400000=ovl0_D_800968f4 */
/* @rodata_f32 0x40700000=ovl0_D_800968f8 */
/* @rodata_f32 0x40700000=ovl0_D_800968fc */
/* @rodata_f32 0x3ecccccd=ovl0_D_80096900 */
/* @rodata_f32 0x3f800000=ovl0_D_80096904 */
/* @rodata_f32 0x3fa3d70b=ovl0_D_80096908 */
/* @rodata_f32 0x3f800000=ovl0_D_8009690c */
/* @rodata_f32 0x3fcccccd=ovl0_D_80096910 */
/* @rodata_f32 0x3f000000=ovl0_D_80096914 */
/* @rodata_f32 0x3f800000=ovl0_D_80096918 */
/* @rodata_f32 0x41200000=ovl0_D_8009691c */
/* @rodata_f32 0x3e900000=ovl0_D_80096920 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x1C];
    f32 local[12];
} ModelNode;

typedef struct {
    s32 craft_idx;
    f32 foil_t;
    s32 foils_closed;
    ModelNode *foil_node[2];
    f32 speed_scale;
} XwingVars;

typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB8 - 0x34];
    s32 player;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 target_speed;
    f32 accel_step;
    f32 decel_step;
    f32 turn_scale;
    u8 padFC[0x120 - 0xFC];
    f32 bank_limit;
    u8 pad124[0x180 - 0x124];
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

typedef struct {
    u32 pad0;
    u16 mode;
} CamMode;

typedef struct {
    u32 pad0;
    CamMode *cam;
    u8 pad8[0x144 - 8];
} PlayerView;

extern s32 ovl0_func_800b099c(u16);
extern void ovl0_func_800a31e0(CraftSlot *, f32);
extern void func_80047084(s32, f32, f32, void *, f32, f32);
extern u8 ovl0_func_800f2c00(s32);
extern f32 ovl0_func_800f2c28(s32);
extern void ovl0_func_800f2bd8(s32, s32, f32);
extern void func_8008db88(s32, s32, s32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800a54d8(CraftSlot *, s32);
extern void ovl0_func_8009b700(void *, f32, f32, f32);

extern CraftSlot D_8012898c[];
extern PadState D_80121758[];
extern u16 ovl0_D_800fda08[][18];
extern f32 ovl0_D_800fda98[][16];
extern s32 ovl0_D_800fd870[];
extern f32 ovl0_D_800fd880[];
extern PlayerView D_801298e8[];

static __inline__ u8 is_boosting(u8 player) {
    s32 ret = 0;
    if (!(ovl0_D_800fd870[player] == 1 && ovl0_D_800fd880[player] > 0.95f)) {
        ret = 1;
    }
    return ret;
}

void ovl0_func_800a5c18(XwingVars *arg0, f32 arg1) {
    CraftSlot *cv = &D_8012898c[arg0->craft_idx];
    f32 cam_dist;

    if ((*(u16 *)((u8 *)D_8012898c + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;
        f32 angle;
        cam_dist = 0.28125f;

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0)) {
            target -= 0.1875f;
            cam_dist -= 0.375f;
        }
        cv->bank_limit = 60.0f;
        if (target < 2.25f * arg0->speed_scale) {
            target = 2.25f * arg0->speed_scale;
        }
        target += ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])] * 0.1875f;
        {
            f32 unused = ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) != 0) &&
            is_boosting((u8)arg0->craft_idx)) {
            if (ovl0_func_800f2c00(0) == 0) {
                ovl0_func_800f2bd8(0, 1, 0.0f);
            }
        } else if ((ovl0_func_800f2c00(0) == 1) && (ovl0_func_800f2c28(0) == 0.0f)) {
            ovl0_func_800f2bd8(0, 1, 0.5f);
        }

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 2.625f)) {
            target += 0.1875f;
            if (target > 2.625f * arg0->speed_scale) {
                target = 2.625f * arg0->speed_scale;
            }
        }
        if (arg0->foil_t != 0.0f) {
            target = arg0->speed_scale * 3.75f;
        }
        if (target > arg0->speed_scale * 3.75f) {
            target = arg0->speed_scale * 3.75f;
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= arg0->speed_scale * 3.75f) {
            cam_dist = 0.0f;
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

        if (arg0->foils_closed == 0) {
            if (arg0->foil_t == 0.0f) {
                if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][17]) != 0) {
                    if (D_801298e8[arg0->craft_idx].cam->mode == 3) {
                        func_8008db88(0x4C, 0x78, 0x40);
                    } else {
                        func_800864bc(NULL, &cv->pos, &cv->vel, 20.0f, 0.0f, 0, 0x1F, 0x5A, 0);
                    }
                    arg0->foil_t += arg1;
                    func_800864bc(NULL, &cv->pos, &cv->vel, 20.0f, 0.4f, 0, 0x24, 0x7A, 0);
                    ovl0_func_800a54d8(cv, 8);
                    ovl0_func_800f2bd8(0, 2, 1.5f);
                }
            } else {
                arg0->foil_t += arg1;
                if (arg0->foil_t > 1.0f) {
                    arg0->foil_t = 1.0f;
                    arg0->foils_closed = 1;
                    cv->turn_scale = 1.2800001f;
                }
            }
        } else if (arg0->foil_t == 1.0f) {
            if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][17]) != 0) ||
                ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0)) {
                if (D_801298e8[arg0->craft_idx].cam->mode == 3) {
                    func_8008db88(0x36, 0x78, 0x40);
                } else {
                    func_800864bc(NULL, &cv->pos, &cv->vel, 20.0f, 0.0f, 0, 0x1E, 0x5A, 0);
                }
                arg0->foil_t -= arg1;
            }
        } else {
            arg0->foil_t -= arg1;
            if (arg0->foil_t < 0.0f) {
                arg0->foil_t = 0.0f;
                arg0->foils_closed = 0;
                cv->turn_scale = 1.6f;
            }
        }
        arg0->speed_scale = arg0->foil_t * 0.5f + 1.0f;
        angle = (1.0f - arg0->foil_t) * 10.0f;
        ovl0_func_8009b700(arg0->foil_node[0]->local, 0.0f, 0.0f, -angle);
        ovl0_func_8009b700(arg0->foil_node[1]->local, 0.0f, 0.0f, angle);
    }
    ovl0_func_800a31e0(cv, arg1);
    cam_dist = 0.28125f;
    {
        f32 zoom = arg0->speed_scale;
        func_80047084(arg0->craft_idx, cam_dist, cam_dist, D_8012898c[arg0->craft_idx].orient, zoom, arg1);
    }
}
