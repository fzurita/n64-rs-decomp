/* @rodata_f32 0x41f00000=ovl0_D_80096d20 */
/* @rodata_f32 0x44480000=ovl0_D_80096d24 */
/* @rodata_f32 0x43b40000=ovl0_D_80096d28 */
/* @rodata_f32 0x42c80000=ovl0_D_80096d2c */
/* @rodata_f32 0x3e4ccccd=ovl0_D_80096d30 */
/* @rodata_f32 0x41a00000=ovl0_D_80096d34 */
/* @rodata_f32 0x41f00000=ovl0_D_80096d38 */
/* @rodata_f32 0x3e4ccccd=ovl0_D_80096d3c */
/* @rodata_f32 0x41a00000=ovl0_D_80096d40 */
/* @rodata_f32 0x41a00000=ovl0_D_80096d44 */
/* @rodata_f32 0x3f7cac08=ovl0_D_80096d48 */
/* @rodata_f32 0x41480000=ovl0_D_80096d4c */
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
    void *flap_info[2];
    void *flap_node[2];
    f32 spin;
    f32 heat;
    u8 overheated;
    u8 wait_release;
    u8 shot_count;
    u8 pad1F;
    u16 aim_id;
    u16 pad22;
    Vec3f aim_pos;
} VwingVars;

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
extern void ovl0_func_800a55dc(s32, s32);
extern void ovl0_func_800a5640(s32, s32);
extern u16 ovl0_func_800a8c18(void *, Vec3f *, u16, f32, f32, f32);
extern void ovl0_func_800aac60(VwingVars *, u32, f32, u8, Vec3f *);
extern u8 ovl0_func_800ee2e0(s32, f32, void *, s32, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, u16, u16);
extern void ovl0_func_800f2510(s32, f32);

extern u16 ovl0_D_800fda08[][18];
extern u8 D_80121710;
extern PadState D_80121758[];
extern PlayerEntry D_80128988[];

static __inline__ void vwing_cool(VwingVars *arg0, f32 dt) {
    if (arg0->heat > 0.0f) {
        arg0->heat -= dt * 20.0f;
        if (arg0->heat < 0.0f) {
            arg0->heat = 0.0f;
        }
    }
}

void ovl0_func_800aafd0(VwingVars *arg0, f32 arg1) {
    Vec3f muzzle;
    u16 target;
    CraftSlot *cv = &D_80128988[arg0->craft_idx].craft;

    if ((D_80128988[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
            goto aim;
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][13]) != 0) {
            if (D_80128988[arg0->craft_idx].craft.fire_mode == 1) {
                if (arg0->heat < 30.0f || arg0->overheated == 0) {
                    arg0->overheated = 0;
                    if (arg0->wait_release == 0) {
                        cv->refire_timer += cv->refire_delay_multi;
                        ovl0_func_800aac60(arg0, 0, arg0->spin, (u8)(arg0->shot_count % 6) == 0, &muzzle);
                        arg0->shot_count++;
                        ovl0_func_800aac60(arg0, 1, -arg0->spin, (u8)(arg0->shot_count % 6) == 0, &muzzle);
                        arg0->shot_count++;
                        arg0->spin += arg1 * 800.0f;
                        if (arg0->spin > 360.0f) {
                            arg0->spin -= 360.0f;
                        }
                        arg0->heat += arg1 * 100.0f;
                        if (arg0->heat > 100.0f) {
                            arg0->overheated = 1;
                            ovl0_func_800a5640(D_80121710 != 0xF ? 0x12E : 0x212, 1);
                            ovl0_func_800a5640(D_80121710 != 0xF ? 0x12F : 0x213, 1);
                        }
                        func_800864bc(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                    }
                } else {
                    vwing_cool(arg0, arg1);
                    arg0->wait_release = 1;
                    ovl0_func_800a5640(D_80121710 != 0xF ? 0x12D : 0x211, 1);
                }
            } else {
                if (arg0->heat < 30.0f || arg0->overheated == 0) {
                    arg0->overheated = 0;
                    if (arg0->wait_release == 0) {
                        cv->refire_timer += cv->refire_delay;
                        ovl0_func_800aac60(arg0, cv->gun_idx, 0.0f, 1, &muzzle);
                        cv->gun_idx ^= 1;
                        func_800864bc(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                    }
                } else {
                    vwing_cool(arg0, arg1);
                    arg0->wait_release = 1;
                }
            }
        } else {
            vwing_cool(arg0, arg1);
            arg0->wait_release = 0;
        }
        if (ovl0_func_800ee2e0(0, arg1, &cv->pos, cv->model, D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][14], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(0, cv->obj_id, &cv->pos, cv->model, cv->secondary_type, cv->gun_idx, target);
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][15]) != 0) {
            cv->fire_mode ^= 1;
            cv->gun_idx = 0;
            arg0->spin = 0.0f;
            arg0->shot_count = 0;
            if (D_80128988[arg0->craft_idx].craft.fire_mode == 1) {
                ovl0_func_800a55dc(D_80121710 != 0xF ? 0x12C : 0x210, 9);
            }
        }
    }
aim:
    target = ovl0_func_800a8c18(&cv->pos, &arg0->aim_pos, arg0->aim_id, 10.0f, 0.987f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    ovl0_func_800f2510(0, arg1);
}
