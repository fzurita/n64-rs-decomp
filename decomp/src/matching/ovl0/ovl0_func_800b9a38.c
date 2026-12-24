/* @rodata_f32 0x3e800000=ovl0_D_80097a24 0x3d088889=ovl0_D_80097a28 0xbf800000=ovl0_D_80097a2c 0x40a00000=ovl0_D_80097a30,ovl0_D_80097a34,ovl0_D_80097a38,ovl0_D_80097a3c 0x3f000000=ovl0_D_80097a40 */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    s16 unk0;
    u16 target_id;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    s8 unk14;
    u8 pad15[11];
} MissileMsg;

typedef struct {
    u8 pad0[0xC0];
    s32 ammo[1];
    s32 fire_mode;
    s32 homing;
    s32 homing_time[1];
    f32 max_height;
} ShipCfg;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    ShipCfg *cfg;
    s32 ai;
    u8 pad3C[0x74 - 0x3C];
    u16 barrel;
} ShipVars;

typedef struct {
    u8 pad0[4];
    ShipVars *vars;
} GameObj;

extern void func_80035cac(u16, s32, MissileMsg *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
extern void func_800564c0(Mat3x4 *, s32);
extern void func_800864bc(void *, ShipVars *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 ovl0_func_800e3340(s32, Mat3x4 *, s32, f32 *);
extern Vec3f *ovl0_func_800e4474(s32, Mat3x4 *);
extern u16 ovl0_func_800e44ec(s32);
extern f32 ovl0_func_800e48b4(s32, Mat3x4 *, s32);
extern u16 ovl0_func_800e4ab8(s32, s32, Mat3x4 *, s32, s32, f32, f32);

extern s32 ovl0_D_80097a14;
extern s32 D_801288b4;

s32 ovl0_func_800b9a38(GameObj *arg0) {
    MissileMsg msg;
    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 tmp;
    f32 dmg0;
    f32 dmg1;
    ShipVars *sv = arg0->vars;
    ShipCfg *cfg = sv->cfg;
    Vec3f *tpos = ovl0_func_800e4474(sv->ai, &m0);

    if (cfg->max_height * 0.25f < tpos->y) {
        return 0;
    }
    {
        s32 *ammo_p = &cfg->ammo[D_801288b4];
        s32 ret = 0;
        if (*ammo_p > 0) {
            u16 id0;
            u16 id1;
            s32 n = *ammo_p - ((cfg->fire_mode == 0) ? 2 : 1);
            *ammo_p = n;
            if (n <= 0) {
                ret = 1;
            }
            msg.unk0 = 0;
            id1 = 0xFFFF;
            msg.target_id = ovl0_func_800e44ec(sv->ai);
            msg.unk4 = (f32)(*(s32 *)((u32)(D_801288b4 * 4) + (u32)cfg + 0xCC)) * (1.0f / 30.0f);
            msg.unk8 = 0;
            msg.unkC = 0;
            msg.unk10 = -1.0f;
            msg.unk14 = 2;
            func_8004fbc4(sv->model, &ovl0_D_80097a14, 0, &m0, &tmp, 0);
            func_8004fbc4(sv->model, &ovl0_D_80097a14, 1, &m1, &tmp, 1);
            ovl0_func_800e48b4(sv->ai, &m0, 0);
            ovl0_func_800e48b4(sv->ai, &m1, 1);
            id0 = 0xFFFF;
            if (cfg->fire_mode == 0) {
                if (ovl0_func_800e3340(sv->ai, &m0, 0, &dmg0) == 1) {
                    id0 = ovl0_func_800e4ab8(sv->ai, 0xB, &m0, 0, 0, 5.0f, dmg0);
                    func_800564c0(&m0, 0x80);
                }
                if (ovl0_func_800e3340(sv->ai, &m1, 0, &dmg1) == 1) {
                    id1 = ovl0_func_800e4ab8(sv->ai, 0xB, &m1, 0, 0, 5.0f, dmg1);
                    func_800564c0(&m1, 0x80);
                }
            } else {
                sv->barrel ^= 1;
                if (sv->barrel != 0) {
                    if (ovl0_func_800e3340(sv->ai, &m0, 0, &dmg0) == 1) {
                        id0 = ovl0_func_800e4ab8(sv->ai, 0xB, &m0, 0, 0, 5.0f, dmg0);
                        func_800564c0(&m0, 0x80);
                    }
                } else {
                    if (ovl0_func_800e3340(sv->ai, &m1, 0, &dmg1) == 1) {
                        id0 = ovl0_func_800e4ab8(sv->ai, 0xB, &m1, 0, 0, 5.0f, dmg1);
                        func_800564c0(&m1, 0x80);
                    }
                }
            }
            if (cfg->homing != 0) {
                if (id0 != 0xFFFF) {
                    func_80035cac(id0, 0xA, &msg);
                }
                if (id1 != 0xFFFF) {
                    func_80035cac(id1, 0xA, &msg);
                }
            }
            if (id0 != 0xFFFF || id1 != 0xFFFF) {
                func_800864bc(NULL, sv, &sv->vel, 19.0f, 0.5f, 0, 0x2F, 0x7F, 0x28);
            }
        }
        return ret;
    }
}
