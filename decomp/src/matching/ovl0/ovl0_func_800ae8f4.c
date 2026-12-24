/* @rodata_f32 0x41480000=ovl0_D_800970a8 */
/* @rodata_f32 0x3f333333=ovl0_D_800970ac */
/* @rodata_f32 0x3e4ccccd=ovl0_D_800970b0 */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    u8 pad1C[0x04];
} Msg58;

typedef struct {
    s32 model;
    u8 body[0x24];
    f32 vel[3];
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x158 - 0xBC];
    u16 gun_idx;
    u16 pad15A;
    s32 fire_mode;
    f32 refire_timer;
    f32 refire_delay;
    u8 pad168[4];
    f32 damage_scale;
    u8 pad170[8];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u8 pad182[0x29C - 0x182];
} CraftSlot;

typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;

extern void func_80035cac(u16, s32, Msg58 *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern u16 func_80055c10(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern u8 ovl0_func_800ee2e0(s32, f32, void *, s32, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, u16, u16);
extern void ovl0_func_800f2510(s32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);

extern s32 ovl0_D_800970a4;
extern s32 ovl0_D_800fb638;
extern u16 ovl0_D_800fda08[][18];
extern PadState D_80121758[];
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot craft;
} PlayerEntry;

extern PlayerEntry D_80128988[];

static __inline__ void fire_gun(s32 *arg0, s32 gun) {
    Mat3x4 mat;
    Msg58 msg;
    CraftSlot *c = &D_80128988[*arg0].craft;
    u16 id;

    func_8004fbc4(c->model, &ovl0_D_800970a4, gun & 1, &mat, 0, 0);
    id = func_80055c10(0, c->obj_id, &mat, &ovl0_D_800fb638, 1, 12.5f, c->damage_scale);
    msg.f0 = 1;
    msg.f18 = 0.7f;
    func_80035cac(id, 10, &msg);
    func_800864bc(NULL, &mat, c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}

void ovl0_func_800ae8f4(s32 *arg0, f32 arg1) {
    u16 target;
    CraftSlot *cv = &D_80128988[*arg0].craft;

    if ((D_80128988[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][13]) != 0) {
            cv->refire_timer += cv->refire_delay;
            fire_gun(arg0, cv->gun_idx);
            cv->gun_idx ^= 1;
        }
        if (ovl0_func_800ee2e0(0, arg1, cv->body, cv->model, D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][14], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(0, cv->obj_id, cv->body, cv->model, cv->secondary_type, cv->gun_idx, target);
        }
        if ((D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][15]) != 0) {
            cv->gun_idx = 0;
            cv->fire_mode = (cv->fire_mode + 1) & 3;
        }
    }
    ovl0_func_800f2510(0, arg1);
}
