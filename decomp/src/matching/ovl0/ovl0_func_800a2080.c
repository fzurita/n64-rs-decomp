/* @rodata_f32 0x3e800000=ovl0_D_8009662c 0x3f000000=ovl0_D_80096630,ovl0_D_80096634 0x3f8147ae=ovl0_D_80096638 0x3e4ccccd=ovl0_D_8009663c,ovl0_D_80096640,ovl0_D_80096648,ovl0_D_8009664c 0x3f800000=ovl0_D_80096644,ovl0_D_80096650 0x40000000=ovl0_D_80096654,ovl0_D_8009665c 0x43340000=ovl0_D_80096658 0xc3340000=ovl0_D_80096660 */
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
    f32 q[4];
} Quat;

typedef struct {
    s32 model;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0xB4 - 0x34];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    u8 padBC[0xCC - 0xBC];
    Vec3f eul;
    u8 padD8[0xE8 - 0xD8];
    f32 speed;
    u8 padEC[0x140 - 0xEC];
    f32 roll_rate;
    u8 pad144[0x18C - 0x144];
    f32 timer;
} CraftObj;

typedef struct {
    f32 m[9];
    Vec3f pos;
    u8 pad30[0x2A0 - 0x30];
} OrientSlot;

typedef struct {
    Vec3f unk0;
    u8 padC[0x2A0 - 0xC];
} Vec3fSlot;

extern void func_80013c14(OrientSlot *, Mat3x4 *, s32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern f32 func_800188d0(Vec3f *);
extern void func_800513b0(OrientSlot *, Vec3f *, f32);
extern void func_80051578(Vec3f *, OrientSlot *);
extern void func_80051770(Vec3f *);
extern s32 func_8005e338(f32, f32, s32 *);
extern void func_80061124(Vec3f *, f32, f32, s32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_8009ae20(OrientSlot *, Vec3f *, Vec3f *);
extern void ovl0_func_8009b62c(Vec3f *);
extern void ovl0_func_8009b6bc(Vec3f *, Vec3f *, f32, Vec3f *);
extern void ovl0_func_8009ffd8(CraftObj *, f32);
extern void ovl0_func_800a1638(CraftObj *, u8);
extern u8 ovl0_func_800f0ad0(CraftObj *, f32, f32 *, f32 *, f32 *, u8 *);

extern OrientSlot D_80128bdc[];
extern Vec3fSlot D_80128c0c[];
extern s32 D_80128c28;

static __inline__ void set_sc(Mat3x4 *m, f32 s) {
    func_800180f0(m, s, s, s);
}

void ovl0_func_800a2080(CraftObj *arg0, f32 arg1) {
    Quat q;
    Vec3f tmp_eul;
    Mat3x4 scale;
    u8 hit_ground;
    OrientSlot *orient = &D_80128bdc[arg0->player];
    OrientSlot *o2;

    if (arg0->fwd.y < 0.0f) {
        arg0->fwd.y += arg1 * 0.5f;
    } else {
        arg0->fwd.y += arg1 * 0.25f;
    }
    if (arg0->fwd.y > 0.5f) {
        arg0->fwd.y = 0.5f;
    }
    ovl0_func_8009b62c(&arg0->fwd);
    func_800183d4(&q, &arg0->fwd, arg0->roll_rate * arg1);
    func_8001721c(&q, &arg0->up, &arg0->up);
    ovl0_func_8009b62c(&arg0->up);
    func_80051770(&arg0->pos);
    func_800513b0(orient, &arg0->pos, 1.0f);
    arg0->vel.x = arg0->speed * arg0->fwd.x;
    arg0->vel.y = arg0->speed * arg0->fwd.y;
    arg0->vel.z = arg0->speed * arg0->fwd.z;
    arg0->speed *= 1.01f;
    ovl0_func_8009b6bc(&arg0->pos, &arg0->pos, arg1, &arg0->vel);
    orient->pos.x = arg0->pos.x;
    orient->pos.y = arg0->pos.y;
    orient->pos.z = arg0->pos.z;
    ovl0_func_8009ae20(orient, &tmp_eul, &arg0->eul);
    func_80051578(&arg0->pos, orient);
    if (arg0->timer > 0.0f) {
        arg0->timer -= arg1;
        if (arg0->timer < 0.0f) {
            arg0->timer = 0.0f;
            ovl0_func_800a1638(arg0, 0);
        }
    }
    ovl0_func_8009ffd8(arg0, arg1);
    switch (ovl0_func_800f0ad0(arg0, arg1, &arg0->eul.x, &arg0->eul.y, &arg0->eul.z, &hit_ground)) {
    case 1:
        if (hit_ground == 0) {
            func_800864bc(NULL, &arg0->pos, &arg0->vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
        } else {
            func_800864bc(NULL, &arg0->pos, &arg0->vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            if (func_8005e338(arg0->pos.x, arg0->pos.z, &D_80128c28) != 1) {
                arg0->fwd.y = 0.0f;
                func_800188d0(&arg0->fwd);
                arg0->up.x = 0.0f;
                arg0->up.y = 1.0f;
                arg0->up.z = 0.0f;
                func_80051770(&arg0->pos);
                func_800513b0(&D_80128bdc[arg0->player], &arg0->pos, 1.0f);
                func_80061124(&arg0->pos, 0.375f, 0.46875f, 0xC);
            }
        }
        ovl0_func_800a1638(arg0, hit_ground);
        break;
    case 2:
        if (hit_ground == 0) {
            func_800864bc(NULL, &arg0->pos, &arg0->vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
        } else {
            func_800864bc(NULL, &arg0->pos, &arg0->vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            if (func_8005e338(arg0->pos.x, arg0->pos.z, &D_80128c28) != 1) {
                arg0->fwd.y = 0.0f;
                func_800188d0(&arg0->fwd);
                arg0->up.x = 0.0f;
                arg0->up.y = 1.0f;
                arg0->up.z = 0.0f;
                func_80051770(&arg0->pos);
                func_800513b0(&D_80128bdc[arg0->player], &arg0->pos, 1.0f);
                func_80061124(&arg0->pos, 0.375f, 0.46875f, 0xC);
            }
        }
        ovl0_func_800a1638(arg0, hit_ground);
        func_80051770(&arg0->pos);
        break;
    default:
        if (arg0->roll_rate > 0.0f) {
            arg0->roll_rate += 2.0f;
            if (arg0->roll_rate > 180.0f) {
                arg0->roll_rate = 180.0f;
            }
        } else {
            arg0->roll_rate -= 2.0f;
            if (arg0->roll_rate < -180.0f) {
                arg0->roll_rate = -180.0f;
            }
        }
        break;
    }
    func_80051770(&arg0->pos);
    func_800513b0(orient, &arg0->pos, 1.0f);
    o2 = &D_80128bdc[arg0->player];
    o2->pos.x = arg0->pos.x;
    o2->pos.y = arg0->pos.y;
    o2->pos.z = arg0->pos.z;
    if (arg0->craft_type == 5) {
        set_sc(&scale, 0.021875f);
    } else {
        set_sc(&scale, 0.0125f);
    }
    func_80013c14(o2, &scale, arg0->model + 0x28);
    D_80128c0c[arg0->player].unk0 = arg0->eul;
}
