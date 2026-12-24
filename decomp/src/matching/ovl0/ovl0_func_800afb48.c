/* @rodata_f32 0x3e4ccccd=ovl0_D_800971b4 */
/* @rodata_f32 0x3e4ccccd=ovl0_D_800971b8 */
/* @rodata_f32 0x3f7df3b6=ovl0_D_800971bc */
/* @rodata_f32 0x41700000=ovl0_D_800971c0 */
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
    s32 craft_idx;
    u8 pad4;
    u8 pad5;
    u16 aim_id;
    Vec3f aim_pos;
} CraftObjVars;

typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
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

extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern u16 ovl0_func_800a8c18(void *, Vec3f *, u16, f32, f32, f32);
extern void ovl0_func_800af8c8(CraftObjVars *, u32, Vec3f *);
extern u8 ovl0_func_800ee2e0(s32, f32, void *, s32, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, u16, u16);
extern void ovl0_func_800f2510(s32, f32);

extern u16 ovl0_D_800fda08[][18];
extern PadState D_80121758[];
extern PlayerEntry D_80128988[];

void ovl0_func_800afb48(CraftObjVars *arg0, f32 arg1) {
    Vec3f muzzle;
    u16 target;
    CraftSlot *cv = &D_80128988[arg0->craft_idx].craft;

    if ((D_80128988[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][13]) != 0) {
            if (D_80128988[arg0->craft_idx].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                ovl0_func_800af8c8(arg0, cv->gun_idx, NULL);
                ovl0_func_800af8c8(arg0, cv->gun_idx + 1, NULL);
                func_800864bc(NULL, &cv->pos, &cv->vel, 20.0f, 0.2f, 0, 0x70, 0x5A, 0x28);
            } else {
                cv->refire_timer += cv->refire_delay;
                ovl0_func_800af8c8(arg0, cv->gun_idx, &muzzle);
                cv->gun_idx ^= 1;
                func_800864bc(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 0x70, 0x5A, 0x28);
            }
        }
        if (ovl0_func_800ee2e0(0, arg1, &cv->pos, cv->model, D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][14], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(0, cv->obj_id, &cv->pos, cv->model, cv->secondary_type, arg0->pad4, target);
            arg0->pad4 ^= 1;
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][15]) != 0) {
            cv->fire_mode ^= 1;
            cv->gun_idx = 0;
        }
    }
    target = ovl0_func_800a8c18(&cv->pos, &arg0->aim_pos, arg0->aim_id, 8.0f, 0.992f, 15.0f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    ovl0_func_800f2510(0, arg1);
}
