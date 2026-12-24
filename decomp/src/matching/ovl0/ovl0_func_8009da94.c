/* @rodata_f32 0x40200000=ovl0_D_80096334,ovl0_D_80096338 0x3e4ccccd=ovl0_D_80096348 0x3f000000=ovl0_D_80096358 0x3f7cac08=ovl0_D_8009635c 0x41480000=ovl0_D_80096360 */
/* @rodata_f64 0x3ff8000000000000=ovl0_D_80096340 0x4004ccccc0000000=ovl0_D_80096350 */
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

extern f64 fabs(f64);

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
    u16 obj_id;
    u16 pad2;
    s32 serial;
    u8 pad8[0x10];
    u8 kind;
    u8 pad19[3];
} TowMsg;

typedef struct {
    s32 player;
    u8 pad4[0x28];
    u8 towing;
    u8 slow;
    u8 wrap_said;
    u8 cables_left;
    Vec3f anchor;
    u8 pad3C[0x18];
    Vec3f anchor_vel;
    u8 pad60[0xF0 - 0x60];
    u16 leg_id;
    u16 padF2;
    u32 leg_corner;
    f32 wrap_time;
    Vec3f attach_pos;
    u8 cable_flags;
    u8 pad109;
    u8 laps;
    u8 pad10B;
    u16 aim_id;
    u16 pad10E;
    Vec3f aim_pos;
    u8 secondary_latch;
} SpeederVars;

typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x160 - 0xBC];
    f32 refire_timer;
    f32 refire_delay;
    u8 pad168[0x180 - 0x168];
    u16 status_flags;
    u8 pad182[0x1C8 - 0x182];
    s32 camera_mode;
    u8 pad1CC[0x2A0 - 0x1CC];
} CraftSlot;

typedef struct {
    u16 buttons;
    u8 pad2[4];
} PadState;

extern s32 func_80003b60(void);
extern void func_80035cac(u16, s32, TowMsg *);
extern void func_80046230(s32, s32, u8);
extern void func_80049590(s32, f32);
extern void func_8004975c(s32, u16);
extern void func_8004aa7c(s32);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_8008db88(s32, s32, s32);
extern void ovl0_func_8009d610(SpeederVars *, CraftSlot *, f32);
extern void ovl0_func_8009e6f8(Mat3x4 *, Vec3f *, f32);
extern u8 ovl0_func_8009f20c(Vec3f *, u8 *, Vec3f *, f32, u8 *);
extern s32 ovl0_func_8009f560(void);
extern void ovl0_func_8009f570(Mat3x4 *, void *, u8 *);
extern void ovl0_func_8009f600(void);
extern void ovl0_func_8009f638(void);
extern u8 ovl0_func_8009f69c(void);
extern void ovl0_func_800a54d8(CraftSlot *, s32);
extern void ovl0_func_800a55dc(s32, u16);
extern void ovl0_func_800a5640(s32, u16);
extern void ovl0_func_800a572c(s32);
extern u16 ovl0_func_800a8c18(Vec3f *, Vec3f *, u16, f32, f32, f32);
extern u16 ovl0_func_800bd6c0(f32, f32 *, Vec3f *, u32 *);
extern u8 ovl0_func_800ee2e0(s32, f32, Vec3f *, s32, s32, u16 *, u16);
extern void ovl0_func_800f2510(s32, f32);

extern s32 ovl0_D_8009632c;
extern f32 ovl0_D_800fb2a0;
extern u16 ovl0_D_800fda08[][18];
extern s32 ovl0_D_800fe60c;
extern u8 D_80121710;
extern PadState D_80121758[];
extern CraftSlot D_8012898c[];

void ovl0_func_8009da94(SpeederVars *arg0, f32 arg1) {
    Mat3x4 hook;
    TowMsg msg;
    f32 dist;
    u16 target;
    CraftSlot *cv = &D_8012898c[arg0->player];

    if ((*(u16 *)((u32)D_8012898c + (u32)(cv->player * 0x2A0) + 0x180) & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[arg0->player].buttons & ovl0_D_800fda08[arg0->player][13]) != 0) {
            cv->refire_timer += cv->refire_delay;
            ovl0_func_8009d610(arg0, cv, cv->refire_delay);
        }
        func_8004fbc4(cv->model, &ovl0_D_8009632c, 0, &hook, 0, 0);
        if (arg0->towing == 0 && ovl0_D_800fb2a0 <= 0.0f) {
            arg0->leg_id = ovl0_func_800bd6c0(2.5f, &dist, &arg0->anchor, &arg0->leg_corner);
            if (arg0->leg_id != 0xFFFF) {
                ovl0_func_800a5640(D_80121710 != 0xF ? 0x125 : 0x209, 9);
            } else {
                ovl0_func_800a572c(D_80121710 != 0xF ? 0x125 : 0x209);
            }
        }

        if ((D_80121758[arg0->player].buttons & ovl0_D_800fda08[arg0->player][14]) != 0) {
            if (arg0->secondary_latch == 0) {
                arg0->secondary_latch = 1;
                if (arg0->towing == 0 && ovl0_func_8009f69c() != 0) {
                    if (arg0->cables_left != 0) {
                        arg0->leg_id = ovl0_func_800bd6c0(2.5f, &dist, &arg0->anchor, &arg0->leg_corner);
                        if (arg0->leg_id != 0xFFFF && fabs((f64)(arg0->anchor.y - cv->pos.y)) <= 1.5) {
                            ovl0_func_8009f570(&hook, NULL, &arg0->cable_flags);
                            arg0->towing = 1;
                            arg0->slow = 1;
                            arg0->wrap_said = 0;
                            arg0->wrap_time = 0.0f;
                            arg0->laps = 0;
                            arg0->attach_pos = cv->pos;
                            func_800864bc(NULL, &arg0->anchor, &arg0->anchor_vel, 20.0f, 0.2f, 0, 0x69, 0x78, 0x3C);
                            ovl0_func_800a54d8(cv, 9);
                            func_8004975c(cv->player, arg0->leg_id);
                            msg.kind = 0xC;
                            func_80035cac(arg0->leg_id, 9, &msg);
                            if (arg0->cables_left != 0xFF) {
                                arg0->cables_left--;
                            }
                        } else {
                            arg0->slow = 0;
                        }
                    }
                    func_8008db88(0x66, 0x5A, 0xFF);
                } else if (arg0->towing != 0) {
                    goto release;
                }
            }
        } else {
            arg0->secondary_latch = 0;
        }

        if (0) {
        release:
            if (arg0->slow != 0) {
                msg.kind = 0xD;
                func_80035cac(arg0->leg_id, 9, &msg);
                ovl0_func_800a54d8(cv, 0xA);
            }
            ovl0_func_8009f600();
            arg0->towing = 0;
            arg0->slow = 0;
            func_80046230(cv->player, cv->camera_mode, 1);
            ovl0_D_800fe60c &= ~0x100;
        }
        if (arg0->towing != 0) {
            func_80049590(cv->player, arg1);
        }
        ovl0_func_8009e6f8(&hook, &arg0->anchor, arg1);
        if (arg0->slow != 0) {
            if (ovl0_func_8009f20c(&cv->pos, &arg0->cable_flags, &arg0->anchor, 3.2f, &arg0->laps) == 0 ||
                fabs((f64)(arg0->attach_pos.y - cv->pos.y)) > (f64)2.6f) {
                goto release;
            }
            if (arg0->laps >= 3) {
                arg0->wrap_time += arg1;
            }
            if (arg0->laps == 2 && arg0->wrap_said == 0) {
                arg0->wrap_said = 1;
                ovl0_func_800a55dc(D_80121710 != 0xF ? 0x12A : 0x20E, 9);
            }
            if (arg0->wrap_time > 0.5f) {
                msg.kind = 0xE;
                msg.obj_id = cv->obj_id;
                msg.serial = ovl0_func_8009f560();
                func_80035cac(arg0->leg_id, 9, &msg);
                ovl0_func_8009f638();
                arg0->towing = 0;
                arg0->slow = 0;
                if ((func_80003b60() & 7) == 0) {
                    ovl0_func_800a55dc(D_80121710 != 0xF ? 0x128 : 0x20C, 9);
                } else {
                    ovl0_func_800a55dc(D_80121710 != 0xF ? 0x128 : 0x20C, 9);
                }
                ovl0_func_800a54d8(cv, 0xA);
                func_8004aa7c(cv->player);
                ovl0_D_800fe60c &= ~0x100;
            }
        }
    }
    ovl0_func_800ee2e0(0, arg1, &cv->pos, cv->model, 0, &target, cv->obj_id);
    target = ovl0_func_800a8c18(&cv->pos, &arg0->aim_pos, arg0->aim_id, 10.0f, 0.987f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    ovl0_func_800f2510(0, arg1);
}
