/* @rodata_f32 0x3dc00000=ovl0_D_80096a60 */
/* @rodata_f32 0x40100000=ovl0_D_80096a64 */
/* @rodata_f32 0x3dc00000=ovl0_D_80096a68 */
/* @rodata_f32 0x40400000=ovl0_D_80096a6c */
/* @rodata_f32 0x3dc00000=ovl0_D_80096a70 */
/* @rodata_f32 0x40b40000=ovl0_D_80096a74 */
/* @rodata_f32 0x3e900000=ovl0_D_80096a78 */
/* @rodata_f32 0x40100000=ovl0_D_80096a7c */
/* @rodata_f32 0x3fc00000=ovl0_D_80096a80 */
/* @rodata_f32 0x40580000=ovl0_D_80096a84 */
/* @rodata_f32 0xc1a20000=ovl0_D_80096a88 */
/* @rodata_f32 0x3f000000=ovl0_D_80096a8c */
/* @rodata_f32 0xc1fc0000=ovl0_D_80096a90 */
/* @rodata_f32 0x3f000000=ovl0_D_80096a94 */
/* @rodata_f32 0xc1a20000=ovl0_D_80096a98 */
/* @rodata_f32 0x3f000000=ovl0_D_80096a9c */
/* @rodata_f32 0xc1fc0000=ovl0_D_80096aa0 */
/* @rodata_f32 0x3f000000=ovl0_D_80096aa4 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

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
    NodeAnimInfo *eng_info[2];
    ModelNode *eng_node[2];
} AwingVars;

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

extern void ovl0_func_800a31e0(CraftSlot *, f32);
extern void func_80047084(s32, f32, f32, void *, f32, f32);
extern u8 ovl0_func_800f2c00(s32);
extern f32 ovl0_func_800f2c28(s32);
extern void ovl0_func_800f2bd8(s32, s32, f32);
extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80017f78(void *, f32);
extern void func_80018768(void *, f32 *);

extern CraftSlot D_8012898c[];
extern PadState D_80121758[];
extern u16 ovl0_D_800fda08[][18];
extern f32 ovl0_D_800fd9c8[][2];

static __inline__ void anim_flap_y(ModelNode *node, NodeAnimInfo *info, f32 yaw) {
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
    func_80017f78(m, yaw);
    if ((info->flags & 9) == 9) {
        func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
    } else if ((info->flags & 1) != 0) {
        func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

void ovl0_func_800a71dc(AwingVars *arg0, f32 arg1) {
    CraftSlot *cv = &D_8012898c[arg0->craft_idx];
    f32 zoom;

    if ((*(u16 *)((u8 *)D_8012898c + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;

        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0) {
            target -= 0.09375f;
        }
        if (target < 2.25f) {
            target = 2.25f;
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) != 0) {
            target += 0.09375f;
            if (ovl0_func_800f2c00(0) == 0) {
                ovl0_func_800f2bd8(0, 1, 0.0f);
            }
        } else if ((ovl0_func_800f2c00(0) == 1) && (ovl0_func_800f2c28(0) == 0.0f)) {
            ovl0_func_800f2bd8(0, 1, 0.5f);
        }

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.09375f;
            if (target > 3.0f) {
                target = 3.0f;
            }
        }
        if (target > 5.625f) {
            target = 5.625f;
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
    zoom = (cv->speed - 2.25f) / 3.375f + 1.5f;
    func_80047084(arg0->craft_idx, 0.28125f, 0.28125f, D_8012898c[arg0->craft_idx].orient, zoom, arg1);
    if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][3]) == 0) &&
        ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][16]) == 0)) {
        anim_flap_y(arg0->flap_node[0], arg0->flap_info[0], (ovl0_D_800fd9c8[cv->player][0] * -20.25f) * 0.5f);
        anim_flap_y(arg0->eng_node[0], arg0->eng_info[0], (ovl0_D_800fd9c8[cv->player][0] * -31.5f) * 0.5f);
        anim_flap_y(arg0->flap_node[1], arg0->flap_info[1], (ovl0_D_800fd9c8[cv->player][0] * -20.25f) * 0.5f);
        anim_flap_y(arg0->eng_node[1], arg0->eng_info[1], (ovl0_D_800fd9c8[cv->player][0] * -31.5f) * 0.5f);
    }
}
