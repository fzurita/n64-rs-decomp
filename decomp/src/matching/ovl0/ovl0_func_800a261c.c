/* @rodata_f32 0x41a00000=ovl0_D_80096664 0x3e000000=ovl0_D_80096668,ovl0_D_80096670 0x3ccccccd=ovl0_D_8009666c 0x3f000000=ovl0_D_80096674,ovl0_D_80096678 */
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
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x28 - 0xC];
} GroundInfo;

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
    u8 padBC[4];
    f32 speed;
    u8 padC4[0xCC - 0xC4];
    Vec3f unkCC;
    u8 padD8[0xE8 - 0xD8];
    f32 unkE8;
    u8 padEC[0x180 - 0xEC];
    u16 status_flags;
    u16 pad182;
    f32 timer;
} CraftObj;

typedef struct {
    f32 m[9];
    Vec3f pos;
    Vec3f unk30;
    u8 pad3C[0x2A0 - 0x3C];
} OrientSlot;

typedef struct {
    u8 pad0[4];
    u16 mode;
    u8 pad6[0xD8 - 6];
    f32 unkD8;
} CamState;

typedef struct {
    u32 pad0;
    CamState *cam;
    u8 pad8[0x144 - 8];
} PlayerView;

extern void func_80013c14(OrientSlot *, Mat3x4 *, s32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern void func_800513b0(OrientSlot *, Vec3f *, f32);
extern void func_80051770(Vec3f *);
extern f32 func_8005c7e0(f32, f32, s32 *, GroundInfo *);
extern void ovl0_func_8009b62c(Vec3f *);
extern void ovl0_func_8009b690(Vec3f *, f32, Vec3f *);

typedef struct {
    Vec3f unk0;
    u8 padC[0x2A0 - 0xC];
} Vec3fSlot;

extern s32 ovl0_D_800fe5d0;
extern u8 ovl0_D_800fe608;
extern s32 ovl0_D_800fe610;
extern OrientSlot D_80128bdc[];
extern Vec3fSlot D_80128c0c[];
extern s32 D_80128c28;
extern PlayerView D_801298e8[];

static __inline__ void set_sc(Mat3x4 *m, f32 s) { func_800180f0(m, s, s, s); }
void ovl0_func_800a261c(CraftObj *arg0, f32 arg1) {
    Quat q;
    GroundInfo ground;
    Mat3x4 scale;
    OrientSlot *orient = &D_80128bdc[arg0->player];

    arg0->timer -= arg1;
    if (arg0->timer <= 0.0f) {
        arg0->status_flags |= 0x100;
        if ((*(u16 *)((u8 *)&D_80128bdc[arg0->player] - 0xD0) & 0x20) == 0) {
            arg0->status_flags = (arg0->status_flags & 0xFFE6) | 0x20;
            arg0->speed = 0.0f;
            arg0->timer = 20.0f;
            func_80051770(&arg0->pos);
            func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, &ground);
            if (ground.y <= arg0->pos.y) {
                arg0->pos.y = ground.y - 0.125f;
            }
            if (ovl0_D_800fe610 == 0) {
                ovl0_D_800fe608 = arg0->player;
                ovl0_D_800fe5d0 |= 2;
            }
        }
    } else {
        OrientSlot *o2;
        CamState *cam;
        if (arg0->vel.x > 0.0f || arg0->vel.z > 0.0f) {
            arg0->pos.x += arg0->vel.x * arg1;
            arg0->pos.z += arg0->vel.z * arg1;
            ovl0_func_8009b690(&arg0->vel, 0.75f, &arg0->vel);
            if (func_800188a4(&arg0->vel) < 0.025f) {
                arg0->vel.x = 0.0f;
                arg0->vel.y = 0.0f;
                arg0->vel.z = 0.0f;
                arg0->unkE8 = 0.0f;
            }
        }
        func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, &ground);
        if (ground.y <= arg0->pos.y) {
            arg0->pos.y = ground.y - 0.125f;
        }
        ovl0_func_8009b62c(&arg0->fwd);
        func_800183d4(&q, &arg0->fwd, 0.0f);
        func_8001721c(&q, &arg0->up, &arg0->up);
        ovl0_func_8009b62c(&arg0->up);
        func_80051770(&arg0->pos);
        func_800513b0(orient, &arg0->pos, 1.0f);
        o2 = &D_80128bdc[arg0->player];
        o2->pos.x = arg0->pos.x;
        o2->pos.y = arg0->pos.y;
        o2->pos.z = arg0->pos.z;
        if (arg0->craft_type == 5) { set_sc(&scale, 0.021875f); } else { set_sc(&scale, 0.0125f); }
        func_80013c14(o2, &scale, arg0->model + 0x28);
        D_80128c0c[arg0->player].unk0 = arg0->unkCC;
        cam = D_801298e8[arg0->player].cam;
        if (cam->mode == 4) {
            if (cam->unkD8 < 0.0f) {
                cam->unkD8 += 0.5f;
                if (cam->unkD8 > 0.0f) {
                    D_801298e8[arg0->player].cam->unkD8 = 0.0f;
                }
            } else {
                cam->unkD8 -= 0.5f;
                if (cam->unkD8 < 0.0f) {
                    D_801298e8[arg0->player].cam->unkD8 = 0.0f;
                }
            }
        }
    }
}
