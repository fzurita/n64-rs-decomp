/* @rodata_f32 0xbf800000=ovl0_D_80096cbc */
/* @rodata_f32 0x3f800000=ovl0_D_80096cc0 */
/* @rodata_f32 0x42b40000=ovl0_D_80096cc4 */
/* @rodata_f32 0x42480000=ovl0_D_80096cc8 */
/* @rodata_f32 0x41f00000=ovl0_D_80096ccc */
/* @rodata_f32 0x40100000=ovl0_D_80096cd0 */
/* @rodata_f32 0x3ee66666=ovl0_D_80096cd4 */
/* @rodata_f32 0x40400000=ovl0_D_80096cd8 */
/* @rodata_f32 0x3f800000=ovl0_D_80096cdc */
/* @rodata_f32 0x40900000=ovl0_D_80096ce0 */
/* @rodata_f32 0x40c00000=ovl0_D_80096ce4 */
/* @rodata_f32 0x40400000=ovl0_D_80096ce8 */
/* @rodata_f32 0x41400000=ovl0_D_80096cec */
/* @rodata_f32 0xbf800000=ovl0_D_80096cf0 */
/* @rodata_f32 0x41a00000=ovl0_D_80096cf4 */
/* @rodata_f32 0x3f800000=ovl0_D_80096cf8 */
/* @rodata_f32 0x42340000=ovl0_D_80096cfc */
/* @rodata_f32 0xc2340000=ovl0_D_80096d00 */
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
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeAnimInfo;

typedef struct {
    s32 craft_idx;
    NodeAnimInfo *flap_info[2];
    ModelNode *flap_node[2];
} VwingVars;

typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 target_speed;
    f32 accel_step;
    f32 decel_step;
    u8 padF8[0x118 - 0xF8];
    f32 yaw_gain;
    u8 pad11C[0x180 - 0x11C];
    u16 status_flags;
    u8 pad182[0x190 - 0x182];
    f32 boost_timer;
    u8 pad194[0x250 - 0x194];
    f32 orient[12];
    u8 pad280[0x2A0 - 0x280];
} CraftSlot;

typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;

extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80013e38(f32 *, Vec3f *, Vec3f *);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800a5640(s32, s32);
extern void ovl0_func_800a54d8(CraftSlot *, s32);
extern u8 ovl0_func_800f2c00(s32);
extern f32 ovl0_func_800f2c28(s32);
extern void ovl0_func_800f2bd8(s32, s32, f32);
extern void ovl0_func_800a31e0(CraftSlot *, f32);
extern void func_80047084(s32, f32, f32, void *, f32, f32);
extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_80018768(void *, f32 *);

extern CraftSlot D_8012898c[];
extern PadState D_80121758[];
extern u16 ovl0_D_800fda08[][18];
extern f32 ovl0_D_800fd9c8[][2];
extern u8 D_80121710;

static __inline__ void anim_flap_x(ModelNode *node, NodeAnimInfo *info, f32 pitch) {
    f32 *m = node->local;
    func_80017e0c(m);
    if ((info->flags & 1) != 0) {
        func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if ((info->flags & 2) != 0) {
        func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if ((info->flags & 4) != 0) {
        func_80018768(m, info->rot);
    }
    func_80017edc(m, pitch);
    if ((info->flags & 9) == 9) {
        func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
    } else if ((info->flags & 1) != 0) {
        func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

void ovl0_func_800aa2b0(VwingVars *arg0, f32 arg1) {
    CraftSlot *cv = &D_8012898c[arg0->craft_idx]; f32 cam_dist = 0.375f;

    if ((*(u16 *)((u8 *)D_8012898c + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        Vec3f pos;
        Vec3f v;
        Vec3f side;
        Vec3f up;
        f32 target = cv->target_speed;

        f32 *ob = D_8012898c[0].orient; side.x = ((f32 *)((u8 *)ob + cv->player * sizeof(CraftSlot)))[0];
        side.y = ((f32 *)((u8 *)ob + cv->player * sizeof(CraftSlot)))[3];
        side.z = ((f32 *)((u8 *)ob + cv->player * sizeof(CraftSlot)))[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        func_80018960(&side, &up);

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->boost_timer == 0.0f)) {
            target -= 1.0f;
            cv->yaw_gain = 90.0f;
        } else {
            cv->yaw_gain = 50.0f;
        }
        if (cv->boost_timer > 0.0f) {
            cv->yaw_gain = 30.0f;
        }
        if (target < 2.25f) {
            target = 2.25f;
        }
        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) != 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            (cv->boost_timer == 0.0f)) {
            target += 0.45f;
        }
        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) != 0) &&
            (cv->boost_timer == 0.0f)) {
            if (ovl0_func_800f2c00(0) == 0) {
                ovl0_func_800f2bd8(0, 1, 0.0f);
            }
        } else if ((ovl0_func_800f2c00(0) == 1) && (ovl0_func_800f2c28(0) == 0.0f)) {
            ovl0_func_800f2bd8(0, 1, 0.5f);
        }

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f) &&
            (cv->boost_timer == 0.0f)) {
            target += 1.0f;
            if (target > 3.0f) {
                target = 3.0f;
            }
        }
        if (target > 4.5f) {
            target = 4.5f;
        }

        if (cv->boost_timer > 0.0f) {
            if (cv->boost_timer > 6.0f) {
                target = 6.0f;
            } else if (target > 3.0f) {
                target = 3.0f;
            }
            cv->boost_timer -= arg1;
            if (cv->boost_timer < 0.0f) {
                cv->boost_timer = 0.0f;
            }
            if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][17]) != 0) {
                ovl0_func_800a5640(D_80121710 != 0xF ? 0x130 : 0x214, 9);
            }
        } else if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][17]) != 0) {
            f32 *m;
            cv->boost_timer = 12.0f;

            m = D_8012898c[arg0->craft_idx].orient;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.0f;
            func_80013e38(m, &v, &pos);
            v.x = m[2];
            v.y = m[5];
            v.z = m[8];
            func_800864bc(NULL, &pos, &v, 20.0f, 0.0f, 0, 0x24, 0x78, 0);

            m = D_8012898c[arg0->craft_idx].orient;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.0f;
            func_80013e38(m, &v, &pos);
            v.x = m[2];
            v.y = m[5];
            v.z = m[8];
            func_800864bc(NULL, &pos, &v, 20.0f, 0.0f, 0, 0x24, 0x78, 0);

            ovl0_func_800a5640(D_80121710 != 0xF ? 0x12B : 0x20F, 9);
            ovl0_func_800a54d8(cv, 8);
            ovl0_func_800f2bd8(0, 2, 10.799999f);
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
    }
    ovl0_func_800a31e0(cv, arg1);
    {
        f32 zoom = 1.0f;
        func_80047084(arg0->craft_idx, cam_dist, 0.375f, D_8012898c[arg0->craft_idx].orient, zoom, arg1);
    }
    anim_flap_x(arg0->flap_node[0], arg0->flap_info[0], ovl0_D_800fd9c8[cv->player][0] * 45.0f);
    anim_flap_x(arg0->flap_node[1], arg0->flap_info[1], ovl0_D_800fd9c8[cv->player][0] * -45.0f);
}
