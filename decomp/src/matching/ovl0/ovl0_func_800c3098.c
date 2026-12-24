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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 q[4];
} Quat;

typedef struct {
    f32 x;
    f32 y;
} StickXY;

typedef struct {
    u8 pad0[0x12];
    u16 btn_aim;
    u8 pad14[4];
    u16 btn_run;
    u16 btn_fire;
    u8 pad1C[8];
} InputCfg;

typedef struct {
    u16 held;
    u16 pad2;
    u16 pad4;
} PadState;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[0x18];
    f32 yaw;
    f32 pitch;
    f32 recoil_t;
    f32 recoil_z;
    f32 fire_cd;
    u8 fire_side;
    u8 pad5D[3];
    f32 speed;
    f32 aim_cd;
    f32 target_yaw;
    f32 target_pitch;
    u8 pad70[0x10];
    s32 anim_inst;
    s32 anim_f84;
    f32 anim_t;
    f32 anim_rate;
    f32 inv_scale;
    u8 pad94[0xE];
    u8 blk_fwd;
    u8 blk_back;
    u8 padA4[6];
    u8 step_a;
    u8 step_b;
    u8 padAC[2];
    u8 auto_step;
} AtstData;

extern f64 fabs(f64);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern void func_800517d0(AtstData *);
extern f32 func_8005c7e0(f32, f32, s32 *, s32);
extern void func_8007aa48(s32, f32);
extern void func_8007ac98(s32, f32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800c2bac(AtstData *, u8);
extern u8 ovl0_func_800c2ee0(AtstData *, f32);

extern StickXY ovl0_D_800fd9c8[];
extern InputCfg ovl0_D_800fda08[];
extern PadState D_80121758[];
extern u8 D_80121762;
extern s32 D_80128c28;

void ovl0_func_800c3098(AtstData *arg0, f32 arg1) {
    s32 fire_pad = 0;

    u16 held = D_80121758[0].held;
    if (!(held & ovl0_D_800fda08[0].btn_aim)) {
        f32 sy = ovl0_D_800fd9c8[0].y;
        f32 sx = ovl0_D_800fd9c8[0].x;
        if (arg0->aim_cd == 0.0f) {
            if (((u32)arg0 << 1) & 1U) {
                arg0->speed = sx - arg1;
            }
            {
                f64 lim;
                do { lim = (f64)0.1f; } while (0);
                if (fabs((f64)sy) < lim) {
                    sy = 0.0f;
                }
            }
            arg0->speed = sy * ((held & ovl0_D_800fda08[0].btn_run) ? 5.0f : 3.0f);
        } else {
            arg0->aim_cd -= arg1;
            if (arg0->aim_cd < 0.0f) {
                arg0->aim_cd = 0.0f;
            }
        }
        if (arg0->blk_fwd != 0 && arg0->speed > 0.0f) {
            *(s32 *)&arg0->speed = 0;
        } else if (arg0->blk_back != 0 && arg0->speed < 0.0f) {
            *(s32 *)&arg0->speed = 0;
        } else if (arg0->speed > 0.0f && arg0->blk_back != 0) {
            arg0->blk_back = 0;
        } else if (arg0->speed < 0.0f && arg0->blk_fwd != 0) {
            arg0->blk_fwd = 0;
        }
        if (ovl0_func_800c2ee0(arg0, arg1)) {
            if (arg0->speed > 0.0f) {
                arg0->blk_fwd = 1;
            } else if (arg0->speed < 0.0f) {
                arg0->blk_back = 1;
            }
            arg0->speed = 0.0f;
        }
        if (fabs((f64)arg0->speed) > 0.05000000074505805) {
            Quat q;
            func_800184c0(&q, &arg0->up, ovl0_D_800fd9c8[0].x * sy);
            func_8001721c(&q, &arg0->fwd, &arg0->fwd);
            func_8001721c(&q, &arg0->up, &arg0->up);
            func_800517d0(arg0);
        }
        if (D_80121762 != 1) {
            arg0->target_yaw = 0.0f;
            arg0->target_pitch = 0.0f;
        } else {
            arg0->target_yaw = ovl0_D_800fd9c8[1].x * 80.0f;
            arg0->target_pitch = ovl0_D_800fd9c8[1].y * -30.0f;
            fire_pad = 1;
        }
    } else {
        if (arg0->blk_fwd != 0 && arg0->speed > 0.0f) {
            *(s32 *)&arg0->speed = 0;
        } else if (arg0->blk_back != 0 && arg0->speed < 0.0f) {
            *(s32 *)&arg0->speed = 0;
        } else if (arg0->speed > 0.0f && arg0->blk_back != 0) {
            arg0->blk_back = 0;
        } else if (arg0->speed < 0.0f && arg0->blk_fwd != 0) {
            arg0->blk_fwd = 0;
        }
        if (ovl0_func_800c2ee0(arg0, arg1)) {
            if (arg0->speed > 0.0f) {
                arg0->blk_fwd = 1;
            } else if (arg0->speed < 0.0f) {
                arg0->blk_back = 1;
            }
            arg0->speed = 0.0f;
        }
        if (arg0->auto_step != 0) {
            arg0->speed = 0.0f;
        }
        arg0->target_yaw = ovl0_D_800fd9c8[fire_pad].x * 80.0f;
        arg0->target_pitch = ovl0_D_800fd9c8[fire_pad].y * -30.0f;
        arg0->aim_cd = 0.06f;
    }

    if (arg0->speed == 0.0f) {
        arg0->auto_step = 0;
        arg0->aim_cd = 0.0f;
        if (arg0->anim_t > 0.83f || arg0->anim_t < 0.36f) {
            if (arg0->anim_t > 0.13f && arg0->anim_t < 0.36f) {
                arg0->speed = -2.0f;
                arg0->auto_step = 1;
            } else if (arg0->anim_t > 0.83f) {
                arg0->speed = 2.0f;
                arg0->auto_step = 1;
            }
        } else {
            if (arg0->anim_t <= 0.83f && arg0->anim_t > 0.6f) {
                arg0->speed = -2.0f;
                arg0->auto_step = 1;
            } else if (arg0->anim_t < 0.53f) {
                arg0->speed = 2.0f;
                arg0->auto_step = 1;
            }
        }
    }

    if (arg0->speed > 0.5f) {
        if (arg0->anim_t >= 0.0176f && arg0->anim_t < 0.16f && arg0->step_b == 0) {
            arg0->step_b = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        } else if (arg0->anim_t >= 0.16f && arg0->anim_t < 0.545f && arg0->step_a == 0) {
            arg0->step_a = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        } else if (arg0->anim_t >= 0.545f && arg0->anim_t < 0.625f && arg0->step_b == 0) {
            arg0->step_b = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        } else if (arg0->anim_t >= 0.625f && arg0->anim_t < 1.0f && arg0->step_a == 0) {
            arg0->step_a = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        }
    } else if (arg0->speed < -0.5f) {
        if (arg0->anim_t < 1.0f && arg0->anim_t > 0.625f && arg0->step_a == 0) {
            arg0->step_a = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        } else if (arg0->anim_t < 0.59f && arg0->anim_t > 0.545f && arg0->step_b == 0) {
            arg0->step_b = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        } else if (arg0->anim_t < 0.53f && arg0->anim_t > 0.16f && arg0->step_a == 0) {
            arg0->step_a = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        } else if (arg0->anim_t < 0.12f && arg0->anim_t > 0.0176f && arg0->step_b == 0) {
            arg0->step_b = 1;
            func_800864bc(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        }
    }

    if (arg0->yaw != arg0->target_yaw) {
        arg0->yaw += (arg0->target_yaw - arg0->yaw) * arg1 * 3.0f;
    }
    if (arg0->pitch != arg0->target_pitch) {
        arg0->pitch += (arg0->target_pitch - arg0->pitch) * arg1 * 3.0f;
    }

    if (arg0->speed > 0.0f) {
        arg0->anim_rate = 1.0f / (arg0->speed * arg0->inv_scale);
        func_8007ac98(arg0->anim_inst, arg0->anim_rate);
        arg0->anim_t += arg1 / arg0->anim_rate;
        if (arg0->anim_t > 1.0f) {
            arg0->anim_t -= 1.0f;
        }
        func_8007aa48(arg0->anim_inst, arg0->anim_t * arg0->anim_rate);
    } else if (arg0->speed < 0.0f) {
        arg0->anim_rate = -1.0f / (arg0->speed * arg0->inv_scale);
        func_8007ac98(arg0->anim_inst, arg0->anim_rate);
        arg0->anim_t -= arg1 / arg0->anim_rate;
        if (arg0->anim_t < 0.0f) {
            arg0->anim_t += 1.0f;
        }
        func_8007aa48(arg0->anim_inst, arg0->anim_t * arg0->anim_rate);
    }

    arg0->vel.x = arg0->fwd.x * arg0->speed * 0.1f;
    arg0->vel.y = arg0->fwd.y * arg0->speed * 0.1f;
    arg0->vel.z = arg0->fwd.z * arg0->speed * 0.1f;
    arg0->pos.x += arg0->vel.x * arg1;
    arg0->pos.z += arg0->vel.z * arg1;
    arg0->pos.y = func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, 0);

    if (arg0->fire_cd != 0.0f) {
        arg0->fire_cd -= arg1;
        if (arg0->fire_cd < 0.0f) {
            arg0->fire_cd = 0.0f;
        }
    }
    if (arg0->fire_cd == 0.0f && ((D_80121758[fire_pad].held & ovl0_D_800fda08[fire_pad].btn_fire) || arg0->fire_side == 1)) {
        ovl0_func_800c2bac(arg0, arg0->fire_side);
        arg0->fire_side ^= 1;
        arg0->fire_cd = (arg0->fire_side != 0) ? 0.1f : 0.4f;
    }

    if (arg0->recoil_t < 1.0f) {
        arg0->recoil_t += arg1 * 5.0f;
        if (arg0->recoil_t > 1.0f) {
            arg0->recoil_t = 1.0f;
            arg0->recoil_z = 0.0f;
            return;
        }
        if (arg0->recoil_t < 0.2f) {
            arg0->recoil_z = arg0->recoil_t * 5.0f;
        } else {
            arg0->recoil_z = 1.0f - (arg0->recoil_t - 0.2f) * 1.25f;
        }
    }
}
