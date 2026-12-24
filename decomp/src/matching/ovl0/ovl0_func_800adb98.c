/* @rodata_f64 0x3ff8000000000000=ovl0_D_80096fb0 */
/* @rodata_f32 0x3f7df3b6=ovl0_D_80096fb8 */
/* @rodata_f32 0x41480000=ovl0_D_80096fbc */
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
    s32 craft_idx;
    s32 pad4;
    u16 aim_id;
    u16 padA;
    Vec3f aim_pos;
} CraftObjVars;

typedef struct {
    s32 model;
    u8 body[0xB2];
    u16 obj_id;
    s32 player;
    u8 padBC[0x158 - 0xBC];
    u16 gun_idx;
    u16 pad15A;
    s32 fire_mode;
    f32 refire_timer;
    f32 refire_delay;
    f32 refire_delay_multi;
    f32 damage_scale;
    u8 pad170[8];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u8 pad182[0x29C - 0x182];
} CraftSlot;

typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot craft;
} PlayerEntry;

typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;

extern u16 ovl0_func_800a8c18(void *, Vec3f *, u16, f32, f32, f32);
extern void ovl0_func_800ad930(CraftObjVars *, u32);
extern u8 ovl0_func_800ee2e0(s32, f32, void *, s32, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, u16, u16);
extern void ovl0_func_800f2510(s32, f32);

extern u16 ovl0_D_800fda08[][18];
extern PadState D_80121758[];
extern PlayerEntry D_80128988[];

void ovl0_func_800adb98(CraftObjVars *arg0, f32 arg1) {
    u16 target;
    CraftSlot *cv = &D_80128988[arg0->craft_idx].craft;

    if ((D_80128988[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][13]) != 0) {
            if (D_80128988[arg0->craft_idx].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                ovl0_func_800ad930(arg0, cv->gun_idx);
                ovl0_func_800ad930(arg0, cv->gun_idx + 1);
                cv->gun_idx ^= 2;
            } else if (D_80128988[arg0->craft_idx].craft.fire_mode == 2) {
                cv->refire_timer = (f32)(cv->refire_timer + cv->refire_delay_multi * 1.5);
                ovl0_func_800ad930(arg0, 0);
                ovl0_func_800ad930(arg0, 1);
                ovl0_func_800ad930(arg0, 2);
                ovl0_func_800ad930(arg0, 3);
            } else {
                cv->refire_timer += cv->refire_delay;
                ovl0_func_800ad930(arg0, cv->gun_idx);
                cv->gun_idx = (cv->gun_idx + 1) & 3;
            }
        }
        if (ovl0_func_800ee2e0(0, arg1, cv->body, cv->model, D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][14], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(0, cv->obj_id, cv->body, cv->model, cv->secondary_type, cv->gun_idx, target);
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][15]) != 0) {
            cv->fire_mode++;
            if (cv->fire_mode >= 3) {
                cv->fire_mode = 0;
            }
            cv->gun_idx = 0;
        }
    }
    target = ovl0_func_800a8c18(cv->body, &arg0->aim_pos, arg0->aim_id, 8.0f, 0.992f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    ovl0_func_800f2510(0, arg1);
}
