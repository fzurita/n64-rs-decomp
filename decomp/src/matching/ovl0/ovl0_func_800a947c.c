/* @rodata_f32 0x41480000=ovl0_D_80096be0,ovl0_D_80096be4 0x3e4ccccd=ovl0_D_80096be8 0x40000000=ovl0_D_80096bec */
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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4;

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
    u8 pad182[0x28E - 0x182];
    u16 cockpit_id;
    u8 pad290[0x29C - 0x290];
} CraftSlot;

typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot craft;
} PlayerEntry;

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
} CockpitVars;

typedef struct {
    u8 pad0[4];
    CockpitVars *vars;
} CockpitObj;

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

extern CockpitObj *func_8003750c(u16);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern s32 func_80055c10(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800a90cc(CraftSlot *, s32 *, f32);
extern u8 ovl0_func_800b8a04(Mat3x4 *, Vec3f *, CraftSlot *);
extern u8 ovl0_func_800ee2e0(s32, f32, void *, s32, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, u16, u16);
extern void ovl0_func_800f2510(s32, f32);

extern s32 ovl0_D_80096bbc;
extern s32 ovl0_D_800fb4a0;
extern Vec3f ovl0_D_800fb4d4[];
extern u16 ovl0_D_800fda08[][18];
extern PadState D_80121758[];
extern PlayerEntry D_80128988[];
extern PlayerView D_801298e8[];

static __inline__ void ywing_fire_laser(s32 *arg0, s32 gun, Vec3f *out_pos) {
    Mat3x4 mat;
    CraftSlot *c = &D_80128988[*arg0].craft;

    func_8004fbc4(c->model, &ovl0_D_80096bbc, gun & 1, &mat, 0, 0);
    if (D_801298e8[*arg0].cam->mode == 3) {
        ovl0_func_800b8a04(&mat, &ovl0_D_800fb4d4[gun & 1], c);
    }
    func_80055c10(0, c->obj_id, &mat, &ovl0_D_800fb4a0, 1, 12.5f, c->damage_scale);
    *out_pos = mat.pos;
}

void ovl0_func_800a947c(s32 *arg0, f32 arg1) {
    Vec3f muzzle;
    u16 target;
    CraftSlot *cv = &D_80128988[*arg0].craft;
    CockpitVars *cockpit = func_8003750c(D_80128988[cv->player].craft.cockpit_id)->vars;

    if ((D_80128988[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][13]) != 0) {
            if (D_80128988[*arg0].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                ywing_fire_laser(arg0, cv->gun_idx, &muzzle);
                ywing_fire_laser(arg0, cv->gun_idx + 1, &muzzle);
                cv->gun_idx ^= 2;
            } else {
                cv->refire_timer += cv->refire_delay;
                ywing_fire_laser(arg0, cv->gun_idx, &muzzle);
                cv->gun_idx = (cv->gun_idx + 1) & 1;
            }
            func_800864bc(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
        }
        if (ovl0_func_800ee2e0(0, arg1, &cv->pos, cv->model, D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][14], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(0, cv->obj_id, &cv->pos, cv->model, cv->secondary_type, cv->gun_idx, target);
            if (D_801298e8[cv->player].cam->mode == 3) {
                cockpit->unk14 = 2.0f;
            }
        }
        if (ovl0_func_800ee2e0(1, arg1, &cv->pos, cv->model, D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][17], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(1, cv->obj_id, &cv->pos, cv->model, 1, cv->gun_idx, target);
        }
        if ((D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][15]) != 0) {
            cv->gun_idx = 0;
            cv->fire_mode ^= 1;
        }
    }
    ovl0_func_800a90cc(cv, arg0, arg1);
    ovl0_func_800f2510(0, arg1);
}
